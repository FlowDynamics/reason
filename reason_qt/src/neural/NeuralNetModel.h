#ifndef NEURALNETMODEL_H
#define NEURALNETMODEL_H

#include <vector>
#include <string>
#include <functional>
#include <atomic>
#include <QString>
#include <QStringList>

enum class ActivationType {
    ReLU = 0,
    Tanh = 1,
    Sigmoid = 2,
    LeakyReLU = 3,
    Linear = 4
};

struct Layer {
    int inSize = 0;
    int outSize = 0;
    // weights[outIdx][inIdx]
    std::vector<std::vector<double>> weights;
    // biases[outIdx]
    std::vector<double> biases;
    ActivationType activation = ActivationType::ReLU;
};

struct TrainMetrics {
    double finalLoss = 0.0;
    double r2 = 0.0;
    double rmse = 0.0;
    double maxError = 0.0;
    int epochsCompleted = 0;
    std::vector<double> lossHistory;
};

class NeuralNetModel {
public:
    NeuralNetModel();

    void build(int numInputs,
               const std::vector<int> &hiddenSizes,
               int numOutputs,
               ActivationType hiddenAct = ActivationType::ReLU,
               ActivationType outputAct = ActivationType::Linear);

    // Forward pass with physical / engineering values
    std::vector<double> predict(const std::vector<double> &inputs) const;

    // Forward pass with normalized inputs [0, 1] returning normalized outputs [0, 1]
    std::vector<double> predictNormalized(const std::vector<double> &normInputs) const;

    // Forward pass collecting all layer activations (for 3D visualization)
    void forwardWithActivations(const std::vector<double> &inputs,
                                std::vector<std::vector<double>> &allActivations) const;

    // Train on raw measurement data with automatic scaling
    TrainMetrics train(const std::vector<std::vector<double>> &X,
                       const std::vector<std::vector<double>> &Y,
                       int epochs = 500,
                       double learningRate = 0.01,
                       double l2Reg = 1e-5,
                       std::function<void(int epoch, double loss, double r2)> progressCallback = nullptr,
                       std::atomic<bool> *stopFlag = nullptr);

    // Evaluate metrics on a dataset
    void evaluate(const std::vector<std::vector<double>> &X,
                  const std::vector<std::vector<double>> &Y,
                  double &r2, double &rmse, double &maxErr) const;

    // Model inspection & properties
    bool isTrained() const { return m_trained && !m_layers.empty(); }
    int numInputs() const { return m_numInputs; }
    int numOutputs() const { return m_numOutputs; }
    int numLayers() const { return static_cast<int>(m_layers.size()); }
    const std::vector<Layer> &layers() const { return m_layers; }
    std::vector<Layer> &layers() { return m_layers; }

    const std::vector<QString> &inputNames() const { return m_inputNames; }
    void setInputNames(const std::vector<QString> &names) { m_inputNames = names; }

    const std::vector<QString> &outputNames() const { return m_outputNames; }
    void setOutputNames(const std::vector<QString> &names) { m_outputNames = names; }

    // Normalization statistics
    const std::vector<double> &inputMin() const { return m_inputMin; }
    const std::vector<double> &inputMax() const { return m_inputMax; }
    const std::vector<double> &outputMin() const { return m_outputMin; }
    const std::vector<double> &outputMax() const { return m_outputMax; }

    void setInputBounds(const std::vector<double> &minVals, const std::vector<double> &maxVals) {
        m_inputMin = minVals;
        m_inputMax = maxVals;
    }
    void setOutputBounds(const std::vector<double> &minVals, const std::vector<double> &maxVals) {
        m_outputMin = minVals;
        m_outputMax = maxVals;
    }

    void setTrained(bool t) { m_trained = t; }

    // Normalization helpers
    std::vector<double> normalizeInput(const std::vector<double> &raw) const;
    std::vector<double> denormalizeOutput(const std::vector<double> &norm) const;

    static double applyActivation(double x, ActivationType type);
    static double applyActivationDerivative(double actVal, ActivationType type);

private:
    void initWeightsXavier();

    int m_numInputs = 0;
    int m_numOutputs = 0;
    bool m_trained = false;

    std::vector<Layer> m_layers;

    std::vector<QString> m_inputNames;
    std::vector<QString> m_outputNames;

    std::vector<double> m_inputMin;
    std::vector<double> m_inputMax;
    std::vector<double> m_outputMin;
    std::vector<double> m_outputMax;
};

#endif // NEURALNETMODEL_H
