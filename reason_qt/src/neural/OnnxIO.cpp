#include "OnnxIO.h"
#include <QFile>
#include <QFileInfo>
#include <cstring>
#include <vector>
#include <string>
#include <iostream>

namespace {

// ============================================================================
// Low-level Protobuf Wire Helpers
// ============================================================================

inline void writeVarint(std::vector<uint8_t> &buf, uint64_t val) {
    while (val >= 0x80) {
        buf.push_back(static_cast<uint8_t>((val & 0x7F) | 0x80));
        val >>= 7;
    }
    buf.push_back(static_cast<uint8_t>(val & 0x7F));
}

inline void writeTag(std::vector<uint8_t> &buf, int fieldNum, int wireType) {
    writeVarint(buf, (static_cast<uint64_t>(fieldNum) << 3) | static_cast<uint64_t>(wireType));
}

inline void writeInt64Field(std::vector<uint8_t> &buf, int fieldNum, int64_t val) {
    writeTag(buf, fieldNum, 0);
    writeVarint(buf, static_cast<uint64_t>(val));
}

inline void writeStringField(std::vector<uint8_t> &buf, int fieldNum, const std::string &str) {
    writeTag(buf, fieldNum, 2);
    writeVarint(buf, str.size());
    buf.insert(buf.end(), str.begin(), str.end());
}

inline void writeFloatField(std::vector<uint8_t> &buf, int fieldNum, float val) {
    writeTag(buf, fieldNum, 5);
    uint32_t bits;
    std::memcpy(&bits, &val, 4);
    for (int i = 0; i < 4; ++i) {
        buf.push_back(static_cast<uint8_t>((bits >> (8 * i)) & 0xFF));
    }
}

inline void writeMessageField(std::vector<uint8_t> &buf, int fieldNum, const std::vector<uint8_t> &msg) {
    writeTag(buf, fieldNum, 2);
    writeVarint(buf, msg.size());
    buf.insert(buf.end(), msg.begin(), msg.end());
}

// ============================================================================
// ONNX Protobuf Message Builders
// ============================================================================

// TensorShapeProto.Dimension: field 1 dim_value (int64)
std::vector<uint8_t> buildDimension(int64_t dimVal) {
    std::vector<uint8_t> buf;
    writeInt64Field(buf, 1, dimVal);
    return buf;
}

// TensorShapeProto: field 1 repeated dim
std::vector<uint8_t> buildShape(const std::vector<int64_t> &dims) {
    std::vector<uint8_t> buf;
    for (int64_t d : dims) {
        writeMessageField(buf, 1, buildDimension(d));
    }
    return buf;
}

// TypeProto.Tensor: field 1 elem_type (int32), field 2 shape (TensorShapeProto)
std::vector<uint8_t> buildTensorType(int elemType, const std::vector<int64_t> &dims) {
    std::vector<uint8_t> buf;
    writeInt64Field(buf, 1, elemType); // 1 = FLOAT
    writeMessageField(buf, 2, buildShape(dims));
    return buf;
}

// TypeProto: field 1 tensor_type
std::vector<uint8_t> buildTypeProto(int elemType, const std::vector<int64_t> &dims) {
    std::vector<uint8_t> buf;
    writeMessageField(buf, 1, buildTensorType(elemType, dims));
    return buf;
}

// ValueInfoProto: field 1 name, field 2 type
std::vector<uint8_t> buildValueInfo(const std::string &name, int elemType, const std::vector<int64_t> &dims) {
    std::vector<uint8_t> buf;
    writeStringField(buf, 1, name);
    writeMessageField(buf, 2, buildTypeProto(elemType, dims));
    return buf;
}

// TensorProto (Initializer):
// field 1 repeated int64 dims
// field 2 int32 data_type = 1 (FLOAT)
// field 4 repeated float float_data
// field 8 string name
std::vector<uint8_t> buildTensorProto(const std::string &name,
                                      const std::vector<int64_t> &dims,
                                      const std::vector<float> &data) {
    std::vector<uint8_t> buf;
    for (int64_t d : dims) {
        writeInt64Field(buf, 1, d);
    }
    writeInt64Field(buf, 2, 1); // 1 = FLOAT
    for (float f : data) {
        writeFloatField(buf, 4, f);
    }
    writeStringField(buf, 8, name);
    return buf;
}

// AttributeProto:
// field 1 string name
// field 2 float f
// field 3 int64 i
// field 20 AttributeType type (FLOAT = 1, INT = 2, STRING = 3)
std::vector<uint8_t> buildFloatAttribute(const std::string &name, float val) {
    std::vector<uint8_t> buf;
    writeStringField(buf, 1, name);
    writeFloatField(buf, 2, val);
    writeInt64Field(buf, 20, 1); // AttributeType::FLOAT = 1
    return buf;
}

std::vector<uint8_t> buildIntAttribute(const std::string &name, int64_t val) {
    std::vector<uint8_t> buf;
    writeStringField(buf, 1, name);
    writeInt64Field(buf, 3, val);
    writeInt64Field(buf, 20, 2); // AttributeType::INT = 2
    return buf;
}

// NodeProto:
// field 1 repeated string input
// field 2 repeated string output
// field 3 string name
// field 4 string op_type
// field 5 repeated AttributeProto attribute
std::vector<uint8_t> buildNodeProto(const std::string &name,
                                    const std::string &opType,
                                    const std::vector<std::string> &inputs,
                                    const std::vector<std::string> &outputs,
                                    const std::vector<std::vector<uint8_t>> &attributes = {}) {
    std::vector<uint8_t> buf;
    for (const auto &inp : inputs) {
        writeStringField(buf, 1, inp);
    }
    for (const auto &outp : outputs) {
        writeStringField(buf, 2, outp);
    }
    writeStringField(buf, 3, name);
    writeStringField(buf, 4, opType);
    for (const auto &attr : attributes) {
        writeMessageField(buf, 5, attr);
    }
    return buf;
}

// OperatorSetIdProto: field 1 domain, field 2 version
std::vector<uint8_t> buildOpsetId(const std::string &domain, int64_t version) {
    std::vector<uint8_t> buf;
    writeStringField(buf, 1, domain);
    writeInt64Field(buf, 2, version);
    return buf;
}

// ============================================================================
// Simple Protobuf Stream Reader
// ============================================================================

class ProtoReader {
public:
    ProtoReader(const uint8_t *data, size_t size) : m_data(data), m_size(size), m_pos(0) {}

    bool hasMore() const { return m_pos < m_size; }

    bool readTag(int &fieldNum, int &wireType) {
        if (!hasMore()) return false;
        uint64_t tag = readVarint();
        fieldNum = static_cast<int>(tag >> 3);
        wireType = static_cast<int>(tag & 0x07);
        return true;
    }

    uint64_t readVarint() {
        uint64_t result = 0;
        int shift = 0;
        while (m_pos < m_size) {
            uint8_t byte = m_data[m_pos++];
            result |= static_cast<uint64_t>(byte & 0x7F) << shift;
            if ((byte & 0x80) == 0) break;
            shift += 7;
        }
        return result;
    }

    float readFloat() {
        if (m_pos + 4 > m_size) return 0.0f;
        uint32_t bits = 0;
        for (int i = 0; i < 4; ++i) {
            bits |= static_cast<uint32_t>(m_data[m_pos++]) << (8 * i);
        }
        float val;
        std::memcpy(&val, &bits, 4);
        return val;
    }

    std::string readString() {
        uint64_t len = readVarint();
        if (m_pos + len > m_size) len = m_size - m_pos;
        std::string s(reinterpret_cast<const char*>(m_data + m_pos), len);
        m_pos += len;
        return s;
    }

    ProtoReader readSubMessage() {
        uint64_t len = readVarint();
        if (m_pos + len > m_size) len = m_size - m_pos;
        ProtoReader sub(m_data + m_pos, len);
        m_pos += len;
        return sub;
    }

    void skipField(int wireType) {
        switch (wireType) {
        case 0: readVarint(); break;
        case 1: m_pos = std::min(m_pos + 8, m_size); break;
        case 2: { uint64_t len = readVarint(); m_pos = std::min(m_pos + len, m_size); break; }
        case 5: m_pos = std::min(m_pos + 4, m_size); break;
        default: break;
        }
    }

    const uint8_t *currentPtr() const { return m_data + m_pos; }
    size_t remaining() const { return (m_pos < m_size) ? (m_size - m_pos) : 0; }

private:
    const uint8_t *m_data;
    size_t m_size;
    size_t m_pos;
};

} // namespace

bool OnnxIO::save(const QString &filePath,
                  const NeuralNetModel &model,
                  bool embedPhysicalScaling,
                  QString *errorMsg)
{
    if (!model.isTrained() || model.layers().empty()) {
        if (errorMsg) *errorMsg = "Model has no layers or is not trained.";
        return false;
    }

    // 1. Prepare effective weights and biases (with or without folded scaling)
    std::vector<Layer> exportLayers = model.layers();

    if (embedPhysicalScaling && !model.inputMin().empty() && !model.outputMin().empty()) {
        int numL = static_cast<int>(exportLayers.size());

        // Fold input normalization into layer 0:
        // x_norm_j = (x_j - min_j) / span_j = s_j * x_j - s_j * min_j
        // z_0_i = sum_j (W_ij * x_norm_j) + b_i
        //       = sum_j (W_ij * s_j * x_j) + [ b_i - sum_j (W_ij * s_j * min_j) ]
        auto &l0 = exportLayers[0];
        std::vector<double> s(l0.inSize, 1.0);
        for (int j = 0; j < l0.inSize; ++j) {
            double span = (j < static_cast<int>(model.inputMax().size()) && j < static_cast<int>(model.inputMin().size()))
                              ? (model.inputMax()[j] - model.inputMin()[j]) : 1.0;
            if (span < 1e-12) span = 1.0;
            s[j] = 1.0 / span;
        }

        for (int i = 0; i < l0.outSize; ++i) {
            double biasOffset = 0.0;
            for (int j = 0; j < l0.inSize; ++j) {
                double minV = (j < static_cast<int>(model.inputMin().size())) ? model.inputMin()[j] : 0.0;
                biasOffset += l0.weights[i][j] * s[j] * minV;
                l0.weights[i][j] *= s[j];
            }
            l0.biases[i] -= biasOffset;
        }

        // Fold output denormalization into last layer:
        // y_k = y_norm_k * span_out_k + min_out_k
        // z_last_k = (W_last * a + b_last) * span_out + min_out
        //          = (span_out * W_last) * a + (span_out * b_last + min_out)
        auto &lL = exportLayers[numL - 1];
        for (int k = 0; k < lL.outSize; ++k) {
            double spanOut = (k < static_cast<int>(model.outputMax().size()) && k < static_cast<int>(model.outputMin().size()))
                                 ? (model.outputMax()[k] - model.outputMin()[k]) : 1.0;
            double minOut = (k < static_cast<int>(model.outputMin().size())) ? model.outputMin()[k] : 0.0;
            if (spanOut < 1e-12) spanOut = 1.0;

            for (int j = 0; j < lL.inSize; ++j) {
                lL.weights[k][j] *= spanOut;
            }
            lL.biases[k] = lL.biases[k] * spanOut + minOut;
        }
    }

    // 2. Build Graph Initializers and Nodes
    std::vector<std::vector<uint8_t>> initializers;
    std::vector<std::vector<uint8_t>> nodes;

    std::string currentTensor = "input";
    int numLayers = static_cast<int>(exportLayers.size());

    for (int l = 0; l < numLayers; ++l) {
        const auto &layer = exportLayers[l];
        std::string wName = "W" + std::to_string(l);
        std::string bName = "B" + std::to_string(l);

        // Flatten weight matrix [outSize, inSize]
        std::vector<float> wFlat;
        wFlat.reserve(layer.outSize * layer.inSize);
        for (int i = 0; i < layer.outSize; ++i) {
            for (int j = 0; j < layer.inSize; ++j) {
                wFlat.push_back(static_cast<float>(layer.weights[i][j]));
            }
        }
        std::vector<float> bFlat;
        bFlat.reserve(layer.outSize);
        for (int i = 0; i < layer.outSize; ++i) {
            bFlat.push_back(static_cast<float>(layer.biases[i]));
        }

        // TensorProto for W and B
        initializers.push_back(buildTensorProto(wName, {layer.outSize, layer.inSize}, wFlat));
        initializers.push_back(buildTensorProto(bName, {layer.outSize}, bFlat));

        // Gemm Node: Y = alpha * X * A^T + beta * B
        std::string gemmOut = (l == numLayers - 1 && layer.activation == ActivationType::Linear)
                                  ? "output" : ("gemm_" + std::to_string(l) + "_out");

        std::vector<std::vector<uint8_t>> gemmAttrs = {
            buildFloatAttribute("alpha", 1.0f),
            buildFloatAttribute("beta", 1.0f),
            buildIntAttribute("transB", 1)
        };

        nodes.push_back(buildNodeProto(
            "Gemm_" + std::to_string(l),
            "Gemm",
            {currentTensor, wName, bName},
            {gemmOut},
            gemmAttrs
        ));

        currentTensor = gemmOut;

        // Activation Node (if not Linear)
        if (layer.activation != ActivationType::Linear) {
            std::string actOut = (l == numLayers - 1) ? "output" : ("act_" + std::to_string(l) + "_out");
            std::string opName = "Relu";
            std::vector<std::vector<uint8_t>> actAttrs;

            switch (layer.activation) {
            case ActivationType::Tanh: opName = "Tanh"; break;
            case ActivationType::Sigmoid: opName = "Sigmoid"; break;
            case ActivationType::LeakyReLU:
                opName = "LeakyRelu";
                actAttrs.push_back(buildFloatAttribute("alpha", 0.01f));
                break;
            case ActivationType::ReLU:
            default:
                opName = "Relu";
                break;
            }

            nodes.push_back(buildNodeProto(
                opName + "_" + std::to_string(l),
                opName,
                {currentTensor},
                {actOut},
                actAttrs
            ));
            currentTensor = actOut;
        }
    }

    // 3. Assemble GraphProto
    // GraphProto:
    // field 1: node (repeated)
    // field 2: name (string)
    // field 5: initializer (repeated)
    // field 11: input (repeated)
    // field 12: output (repeated)
    std::vector<uint8_t> graphBuf;
    for (const auto &node : nodes) {
        writeMessageField(graphBuf, 1, node);
    }
    writeStringField(graphBuf, 2, "Reason_NeuralNetwork");
    for (const auto &init : initializers) {
        writeMessageField(graphBuf, 5, init);
    }

    // Input & Output ValueInfo: shape [1, N_in], [1, N_out]
    writeMessageField(graphBuf, 11, buildValueInfo("input", 1, {1, model.numInputs()}));
    writeMessageField(graphBuf, 12, buildValueInfo("output", 1, {1, model.numOutputs()}));

    // 4. Assemble ModelProto
    // ModelProto:
    // field 1: ir_version = 8 (int64)
    // field 8: opset_import (OperatorSetIdProto)
    // field 2: producer_name = "Reason"
    // field 3: producer_version = "0.82"
    // field 7: graph (GraphProto)
    std::vector<uint8_t> modelBuf;
    writeInt64Field(modelBuf, 1, 8); // ir_version = 8
    writeMessageField(modelBuf, 8, buildOpsetId("", 13)); // opset 13 standard
    writeStringField(modelBuf, 2, "Reason");
    writeStringField(modelBuf, 3, "0.82");
    writeMessageField(modelBuf, 7, graphBuf);

    // 5. Write to File
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        if (errorMsg) *errorMsg = QString("Failed to open file for writing: %1").arg(filePath);
        return false;
    }
    file.write(reinterpret_cast<const char*>(modelBuf.data()), modelBuf.size());
    file.close();

    return true;
}

bool OnnxIO::load(const QString &filePath,
                  NeuralNetModel &model,
                  QString *errorMsg)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        if (errorMsg) *errorMsg = QString("Failed to open file: %1").arg(filePath);
        return false;
    }
    QByteArray bytes = file.readAll();
    file.close();

    if (bytes.size() < 10) {
        if (errorMsg) *errorMsg = "File is too small to be a valid ONNX model.";
        return false;
    }

    ProtoReader reader(reinterpret_cast<const uint8_t*>(bytes.constData()), bytes.size());

    // Parsed Initializers: map name -> {dims, float_data}
    struct ParsedTensor {
        std::string name;
        std::vector<int64_t> dims;
        std::vector<float> data;
    };
    std::vector<ParsedTensor> initializers;

    struct ParsedNode {
        std::string name;
        std::string opType;
        std::vector<std::string> inputs;
        std::vector<std::string> outputs;
    };
    std::vector<ParsedNode> nodes;

    int inputDim = 0;
    int outputDim = 0;

    // Parse ModelProto
    while (reader.hasMore()) {
        int fieldNum, wireType;
        if (!reader.readTag(fieldNum, wireType)) break;

        if (fieldNum == 7 && wireType == 2) { // GraphProto
            ProtoReader graphReader = reader.readSubMessage();
            while (graphReader.hasMore()) {
                int gField, gWire;
                if (!graphReader.readTag(gField, gWire)) break;

                if (gField == 1 && gWire == 2) { // NodeProto
                    ProtoReader nodeReader = graphReader.readSubMessage();
                    ParsedNode pn;
                    while (nodeReader.hasMore()) {
                        int nField, nWire;
                        if (!nodeReader.readTag(nField, nWire)) break;
                        if (nField == 1 && nWire == 2) pn.inputs.push_back(nodeReader.readString());
                        else if (nField == 2 && nWire == 2) pn.outputs.push_back(nodeReader.readString());
                        else if (nField == 3 && nWire == 2) pn.name = nodeReader.readString();
                        else if (nField == 4 && nWire == 2) pn.opType = nodeReader.readString();
                        else nodeReader.skipField(nWire);
                    }
                    nodes.push_back(pn);
                } else if (gField == 5 && gWire == 2) { // TensorProto (Initializer)
                    ProtoReader tensorReader = graphReader.readSubMessage();
                    ParsedTensor pt;
                    while (tensorReader.hasMore()) {
                        int tField, tWire;
                        if (!tensorReader.readTag(tField, tWire)) break;
                        if (tField == 1 && tWire == 0) {
                            pt.dims.push_back(static_cast<int64_t>(tensorReader.readVarint()));
                        } else if (tField == 4 && tWire == 5) {
                            pt.data.push_back(tensorReader.readFloat());
                        } else if (tField == 4 && tWire == 2) { // Packed float data
                            ProtoReader floatStream = tensorReader.readSubMessage();
                            while (floatStream.remaining() >= 4) {
                                pt.data.push_back(floatStream.readFloat());
                            }
                        } else if (tField == 9 && tWire == 2) { // raw_data
                            ProtoReader rawStream = tensorReader.readSubMessage();
                            while (rawStream.remaining() >= 4) {
                                pt.data.push_back(rawStream.readFloat());
                            }
                        } else if (tField == 8 && tWire == 2) {
                            pt.name = tensorReader.readString();
                        } else {
                            tensorReader.skipField(tWire);
                        }
                    }
                    initializers.push_back(pt);
                } else if (gField == 11 && gWire == 2) { // Input ValueInfoProto
                    ProtoReader viReader = graphReader.readSubMessage();
                    while (viReader.hasMore()) {
                        int vF, vW;
                        if (!viReader.readTag(vF, vW)) break;
                        if (vF == 2 && vW == 2) { // TypeProto
                            ProtoReader tp = viReader.readSubMessage();
                            while (tp.hasMore()) {
                                int tF, tW;
                                if (!tp.readTag(tF, tW)) break;
                                if (tF == 1 && tW == 2) { // TensorType
                                    ProtoReader tt = tp.readSubMessage();
                                    while (tt.hasMore()) {
                                        int ttF, ttW;
                                        if (!tt.readTag(ttF, ttW)) break;
                                        if (ttF == 2 && ttW == 2) { // Shape
                                            ProtoReader sp = tt.readSubMessage();
                                            while (sp.hasMore()) {
                                                int sF, sW;
                                                if (!sp.readTag(sF, sW)) break;
                                                if (sF == 1 && sW == 2) { // Dim
                                                    ProtoReader dp = sp.readSubMessage();
                                                    while (dp.hasMore()) {
                                                        int dF, dW;
                                                        if (!dp.readTag(dF, dW)) break;
                                                        if (dF == 1 && dW == 0) {
                                                            int64_t val = static_cast<int64_t>(dp.readVarint());
                                                            if (val > 1) inputDim = static_cast<int>(val);
                                                        } else dp.skipField(dW);
                                                    }
                                                } else sp.skipField(sW);
                                            }
                                        } else tt.skipField(ttW);
                                    }
                                } else tp.skipField(tW);
                            }
                        } else viReader.skipField(vW);
                    }
                } else {
                    graphReader.skipField(gWire);
                }
            }
        } else {
            reader.skipField(wireType);
        }
    }

    if (nodes.empty()) {
        if (errorMsg) *errorMsg = "No executable nodes found in ONNX graph.";
        return false;
    }

    // Helper lambda to find initializer by name
    auto findTensor = [&](const std::string &name) -> const ParsedTensor* {
        for (const auto &t : initializers) {
            if (t.name == name) return &t;
        }
        return nullptr;
    };

    // Reconstruct Layers from Gemm nodes
    std::vector<Layer> reconstructedLayers;
    for (size_t n = 0; n < nodes.size(); ++n) {
        const auto &node = nodes[n];
        if (node.opType == "Gemm" || node.opType == "MatMul") {
            Layer layer;
            if (node.inputs.size() >= 2) {
                const auto *wTensor = findTensor(node.inputs[1]);
                if (wTensor && wTensor->dims.size() >= 2) {
                    layer.outSize = static_cast<int>(wTensor->dims[0]);
                    layer.inSize = static_cast<int>(wTensor->dims[1]);
                    layer.weights.assign(layer.outSize, std::vector<double>(layer.inSize, 0.0));
                    for (int i = 0; i < layer.outSize; ++i) {
                        for (int j = 0; j < layer.inSize; ++j) {
                            size_t idx = i * layer.inSize + j;
                            if (idx < wTensor->data.size()) {
                                layer.weights[i][j] = wTensor->data[idx];
                            }
                        }
                    }
                }
            }

            layer.biases.assign(layer.outSize, 0.0);
            if (node.inputs.size() >= 3) {
                const auto *bTensor = findTensor(node.inputs[2]);
                if (bTensor && !bTensor->data.empty()) {
                    for (int i = 0; i < layer.outSize && i < static_cast<int>(bTensor->data.size()); ++i) {
                        layer.biases[i] = bTensor->data[i];
                    }
                }
            }

            // Check if followed by activation node
            layer.activation = ActivationType::Linear;
            if (n + 1 < nodes.size()) {
                const auto &nextNode = nodes[n + 1];
                if (!node.outputs.empty() && !nextNode.inputs.empty() && node.outputs[0] == nextNode.inputs[0]) {
                    if (nextNode.opType == "Relu") layer.activation = ActivationType::ReLU;
                    else if (nextNode.opType == "Tanh") layer.activation = ActivationType::Tanh;
                    else if (nextNode.opType == "Sigmoid") layer.activation = ActivationType::Sigmoid;
                    else if (nextNode.opType == "LeakyRelu") layer.activation = ActivationType::LeakyReLU;
                }
            }

            reconstructedLayers.push_back(layer);
        }
    }

    if (reconstructedLayers.empty()) {
        if (errorMsg) *errorMsg = "Failed to reconstruct dense layers from ONNX nodes.";
        return false;
    }

    int inCount = reconstructedLayers.front().inSize;
    int outCount = reconstructedLayers.back().outSize;

    std::vector<int> hiddenSizes;
    for (size_t l = 0; l + 1 < reconstructedLayers.size(); ++l) {
        hiddenSizes.push_back(reconstructedLayers[l].outSize);
    }

    model.build(inCount, hiddenSizes, outCount);
    model.layers() = reconstructedLayers;
    model.setTrained(true);

    return true;
}
