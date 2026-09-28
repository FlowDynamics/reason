#ifndef ONNXIO_H
#define ONNXIO_H

#include <QString>
#include "NeuralNetModel.h"

class OnnxIO {
public:
    // Export NeuralNetModel to standard binary ONNX format (opset 13)
    // If embedPhysicalScaling is true, linear input/output normalization is folded directly
    // into the first and last Gemm layers so that Simcenter Amesim can import the model
    // and work directly with physical engineering units!
    static bool save(const QString &filePath,
                     const NeuralNetModel &model,
                     bool embedPhysicalScaling = true,
                     QString *errorMsg = nullptr);

    // Import and parse a binary ONNX model into NeuralNetModel
    static bool load(const QString &filePath,
                     NeuralNetModel &model,
                     QString *errorMsg = nullptr);
};

#endif // ONNXIO_H
