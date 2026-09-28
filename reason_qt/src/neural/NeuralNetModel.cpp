#include "NeuralNetModel.h"
#include <cmath>
#include <random>
#include <algorithm>
#include <iostream>

NeuralNetModel::NeuralNetModel() {
}

void NeuralNetModel::build(int numInputs,
                           const std::vector<int> &hiddenSizes,
                           int numOutputs,
                           ActivationType hiddenAct,
                           ActivationType outputAct)
{
    m_numInputs = numInputs;
    m_numOutputs = numOutputs;
    m_layers.clear();

    int prevSize = numInputs;
    for (int hSize : hiddenSizes) {
        Layer layer;
        layer.inSize = prevSize;
        layer.outSize = hSize;
        layer.activation = hiddenAct;
        layer.weights.assign(hSize, std::vector<double>(prevSize, 0.0));
        layer.biases.assign(hSize, 0.0);
        m_layers.push_back(layer);
        prevSize = hSize;
    }

    // Output Layer
    Layer outLayer;
    outLayer.inSize = prevSize;
    outLayer.outSize = numOutputs;
    outLayer.activation = outputAct;
    outLayer.weights.assign(numOutputs, std::vector<double>(prevSize, 0.0));
    outLayer.biases.assign(numOutputs, 0.0);
    m_layers.push_back(outLayer);

    initWeightsXavier();
    m_trained = false;
}

void NeuralNetModel::initWeightsXavier()
{
    std::mt19937_64 rng(42);

    for (auto &layer : m_layers) {
        double limit = std::sqrt(6.0 / (layer.inSize + layer.outSize));
        std::uniform_real_distribution<double> dist(-limit, limit);

        for (int i = 0; i < layer.outSize; ++i) {
            for (int j = 0; j < layer.inSize; ++j) {
                layer.weights[i][j] = dist(rng);
            }
            layer.biases[i] = 0.01; // small positive initial bias
        }
    }
}

double NeuralNetModel::applyActivation(double x, ActivationType type)
{
    switch (type) {
    case ActivationType::ReLU:
        return (x > 0.0) ? x : 0.0;
    case ActivationType::Tanh:
        return std::tanh(x);
    case ActivationType::Sigmoid:
        return 1.0 / (1.0 + std::exp(-std::clamp(x, -50.0, 50.0)));
    case ActivationType::LeakyReLU:
        return (x > 0.0) ? x : 0.01 * x;
    case ActivationType::Linear:
    default:
        return x;
    }
}

double NeuralNetModel::applyActivationDerivative(double actVal, ActivationType type)
{
    switch (type) {
    case ActivationType::ReLU:
        return (actVal > 0.0) ? 1.0 : 0.0;
    case ActivationType::Tanh:
        return 1.0 - actVal * actVal;
    case ActivationType::Sigmoid:
        return actVal * (1.0 - actVal);
    case ActivationType::LeakyReLU:
        return (actVal > 0.0) ? 1.0 : 0.01;
    case ActivationType::Linear:
    default:
        return 1.0;
    }
}

std::vector<double> NeuralNetModel::normalizeInput(const std::vector<double> &raw) const
{
    std::vector<double> norm(m_numInputs, 0.5);
    for (int i = 0; i < m_numInputs && i < static_cast<int>(raw.size()); ++i) {
        double span = (i < static_cast<int>(m_inputMax.size()) && i < static_cast<int>(m_inputMin.size()))
                          ? (m_inputMax[i] - m_inputMin[i]) : 1.0;
        if (span < 1e-12) span = 1.0;
        double minV = (i < static_cast<int>(m_inputMin.size())) ? m_inputMin[i] : 0.0;
        norm[i] = (raw[i] - minV) / span;
    }
    return norm;
}

std::vector<double> NeuralNetModel::denormalizeOutput(const std::vector<double> &norm) const
{
    std::vector<double> raw(m_numOutputs, 0.0);
    for (int i = 0; i < m_numOutputs && i < static_cast<int>(norm.size()); ++i) {
        double span = (i < static_cast<int>(m_outputMax.size()) && i < static_cast<int>(m_outputMin.size()))
                          ? (m_outputMax[i] - m_outputMin[i]) : 1.0;
        if (span < 1e-12) span = 1.0;
        double minV = (i < static_cast<int>(m_outputMin.size())) ? m_outputMin[i] : 0.0;
        raw[i] = norm[i] * span + minV;
    }
    return raw;
}

std::vector<double> NeuralNetModel::predictNormalized(const std::vector<double> &normInputs) const
{
    std::vector<double> current = normInputs;
    if (current.size() < static_cast<size_t>(m_numInputs)) {
        current.resize(m_numInputs, 0.5);
    }

    for (const auto &layer : m_layers) {
        std::vector<double> next(layer.outSize, 0.0);
        for (int i = 0; i < layer.outSize; ++i) {
            double sum = layer.biases[i];
            for (int j = 0; j < layer.inSize; ++j) {
                sum += layer.weights[i][j] * current[j];
            }
            next[i] = applyActivation(sum, layer.activation);
        }
        current = std::move(next);
    }

    return current;
}

std::vector<double> NeuralNetModel::predict(const std::vector<double> &inputs) const
{
    if (m_layers.empty()) return std::vector<double>(m_numOutputs, 0.0);

    // If input normalization bounds are set, use them
    if (!m_inputMin.empty() && !m_outputMin.empty()) {
        std::vector<double> normIn = normalizeInput(inputs);
        std::vector<double> normOut = predictNormalized(normIn);
        return denormalizeOutput(normOut);
    }

    // Direct prediction without bounds
    return predictNormalized(inputs);
}

void NeuralNetModel::forwardWithActivations(const std::vector<double> &inputs,
                                            std::vector<std::vector<double>> &allActivations) const
{
    allActivations.clear();
    std::vector<double> current;
    if (!m_inputMin.empty()) {
        current = normalizeInput(inputs);
    } else {
        current = inputs;
    }
    if (current.size() < static_cast<size_t>(m_numInputs)) {
        current.resize(m_numInputs, 0.5);
    }

    allActivations.push_back(current);

    for (const auto &layer : m_layers) {
        std::vector<double> next(layer.outSize, 0.0);
        for (int i = 0; i < layer.outSize; ++i) {
            double sum = layer.biases[i];
            for (int j = 0; j < layer.inSize; ++j) {
                sum += layer.weights[i][j] * current[j];
            }
            next[i] = applyActivation(sum, layer.activation);
        }
        allActivations.push_back(next);
        current = next;
    }
}

TrainMetrics NeuralNetModel::train(const std::vector<std::vector<double>> &X,
                                   const std::vector<std::vector<double>> &Y,
                                   int epochs,
                                   double learningRate,
                                   double l2Reg,
                                   std::function<void(int epoch, double loss, double r2)> progressCallback,
                                   std::atomic<bool> *stopFlag)
{
    TrainMetrics metrics;
    int numSamples = static_cast<int>(X.size());
    if (numSamples <= 0 || Y.empty() || m_layers.empty()) {
        return metrics;
    }

    // 1. Calculate normalization statistics
    m_inputMin.assign(m_numInputs, 1e18);
    m_inputMax.assign(m_numInputs, -1e18);
    m_outputMin.assign(m_numOutputs, 1e18);
    m_outputMax.assign(m_numOutputs, -1e18);

    for (int s = 0; s < numSamples; ++s) {
        for (int i = 0; i < m_numInputs; ++i) {
            double v = X[s][i];
            if (v < m_inputMin[i]) m_inputMin[i] = v;
            if (v > m_inputMax[i]) m_inputMax[i] = v;
        }
        for (int o = 0; o < m_numOutputs; ++o) {
            double v = Y[s][o];
            if (v < m_outputMin[o]) m_outputMin[o] = v;
            if (v > m_outputMax[o]) m_outputMax[o] = v;
        }
    }

    // Normalize training set to [0.0, 1.0]
    std::vector<std::vector<double>> normX(numSamples), normY(numSamples);
    for (int s = 0; s < numSamples; ++s) {
        normX[s] = normalizeInput(X[s]);
        normY[s].resize(m_numOutputs);
        for (int o = 0; o < m_numOutputs; ++o) {
            double span = m_outputMax[o] - m_outputMin[o];
            if (span < 1e-12) span = 1.0;
            normY[s][o] = (Y[s][o] - m_outputMin[o]) / span;
        }
    }

    // 2. Setup Adam Optimizer state
    struct AdamLayerState {
        std::vector<std::vector<double>> mW, vW;
        std::vector<double> mB, vB;
    };
    std::vector<AdamLayerState> adam(m_layers.size());
    for (size_t l = 0; l < m_layers.size(); ++l) {
        int outS = m_layers[l].outSize;
        int inS = m_layers[l].inSize;
        adam[l].mW.assign(outS, std::vector<double>(inS, 0.0));
        adam[l].vW.assign(outS, std::vector<double>(inS, 0.0));
        adam[l].mB.assign(outS, 0.0);
        adam[l].vB.assign(outS, 0.0);
    }

    const double beta1 = 0.9;
    const double beta2 = 0.999;
    const double eps = 1e-8;
    int t = 0;

    int numLayers = static_cast<int>(m_layers.size());

    // 3. Training Loop
    for (int epoch = 1; epoch <= epochs; ++epoch) {
        if (stopFlag && stopFlag->load()) {
            break;
        }

        t++;
        double epochLoss = 0.0;

        // Accumulated gradients over mini-batch / full-batch
        std::vector<std::vector<std::vector<double>>> gradW(numLayers);
        std::vector<std::vector<double>> gradB(numLayers);
        for (int l = 0; l < numLayers; ++l) {
            gradW[l].assign(m_layers[l].outSize, std::vector<double>(m_layers[l].inSize, 0.0));
            gradB[l].assign(m_layers[l].outSize, 0.0);
        }

        // Forward & Backward pass for all samples
        for (int s = 0; s < numSamples; ++s) {
            // Forward pass storing layer activations
            std::vector<std::vector<double>> acts;
            acts.reserve(numLayers + 1);
            acts.push_back(normX[s]);

            for (int l = 0; l < numLayers; ++l) {
                const auto &layer = m_layers[l];
                std::vector<double> next(layer.outSize, 0.0);
                for (int i = 0; i < layer.outSize; ++i) {
                    double sum = layer.biases[i];
                    for (int j = 0; j < layer.inSize; ++j) {
                        sum += layer.weights[i][j] * acts.back()[j];
                    }
                    next[i] = applyActivation(sum, layer.activation);
                }
                acts.push_back(next);
            }

            // Calculate sample loss (MSE)
            const auto &yPred = acts.back();
            for (int o = 0; o < m_numOutputs; ++o) {
                double diff = yPred[o] - normY[s][o];
                epochLoss += diff * diff;
            }

            // Backpropagation: Deltas for each layer
            std::vector<std::vector<double>> deltas(numLayers);

            // Output layer delta
            deltas[numLayers - 1].resize(m_numOutputs);
            for (int o = 0; o < m_numOutputs; ++o) {
                double diff = yPred[o] - normY[s][o];
                double dAct = applyActivationDerivative(yPred[o], m_layers[numLayers - 1].activation);
                deltas[numLayers - 1][o] = diff * dAct;
            }

            // Hidden layers delta
            for (int l = numLayers - 2; l >= 0; --l) {
                deltas[l].resize(m_layers[l].outSize, 0.0);
                for (int i = 0; i < m_layers[l].outSize; ++i) {
                    double errSum = 0.0;
                    for (int k = 0; k < m_layers[l + 1].outSize; ++k) {
                        errSum += m_layers[l + 1].weights[k][i] * deltas[l + 1][k];
                    }
                    double dAct = applyActivationDerivative(acts[l + 1][i], m_layers[l].activation);
                    deltas[l][i] = errSum * dAct;
                }
            }

            // Accumulate weight & bias gradients
            for (int l = 0; l < numLayers; ++l) {
                for (int i = 0; i < m_layers[l].outSize; ++i) {
                    gradB[l][i] += deltas[l][i];
                    for (int j = 0; j < m_layers[l].inSize; ++j) {
                        gradW[l][i][j] += deltas[l][i] * acts[l][j];
                    }
                }
            }
        }

        epochLoss /= (numSamples * m_numOutputs);
        metrics.lossHistory.push_back(epochLoss);

        // Adam parameter update
        double beta1_t = std::pow(beta1, t);
        double beta2_t = std::pow(beta2, t);
        double alpha_t = learningRate * std::sqrt(1.0 - beta2_t) / (1.0 - beta1_t);

        for (int l = 0; l < numLayers; ++l) {
            for (int i = 0; i < m_layers[l].outSize; ++i) {
                // Bias update
                double gB = gradB[l][i] / numSamples;
                adam[l].mB[i] = beta1 * adam[l].mB[i] + (1.0 - beta1) * gB;
                adam[l].vB[i] = beta2 * adam[l].vB[i] + (1.0 - beta2) * gB * gB;
                m_layers[l].biases[i] -= alpha_t * adam[l].mB[i] / (std::sqrt(adam[l].vB[i]) + eps);

                // Weight update with L2 regularization
                for (int j = 0; j < m_layers[l].inSize; ++j) {
                    double gW = gradW[l][i][j] / numSamples + l2Reg * m_layers[l].weights[i][j];
                    adam[l].mW[i][j] = beta1 * adam[l].mW[i][j] + (1.0 - beta1) * gW;
                    adam[l].vW[i][j] = beta2 * adam[l].vW[i][j] + (1.0 - beta2) * gW * gW;
                    m_layers[l].weights[i][j] -= alpha_t * adam[l].mW[i][j] / (std::sqrt(adam[l].vW[i][j]) + eps);
                }
            }
        }

        metrics.epochsCompleted = epoch;
        metrics.finalLoss = epochLoss;

        if (progressCallback && (epoch % 10 == 0 || epoch == epochs)) {
            double currentR2 = 0.0, currentRMSE = 0.0, currentMaxErr = 0.0;
            evaluate(X, Y, currentR2, currentRMSE, currentMaxErr);
            progressCallback(epoch, epochLoss, currentR2);
        }
    }

    m_trained = true;

    // Final evaluation
    evaluate(X, Y, metrics.r2, metrics.rmse, metrics.maxError);
    return metrics;
}

void NeuralNetModel::evaluate(const std::vector<std::vector<double>> &X,
                              const std::vector<std::vector<double>> &Y,
                              double &r2, double &rmse, double &maxErr) const
{
    int numSamples = static_cast<int>(X.size());
    if (numSamples <= 0 || Y.empty() || m_layers.empty()) {
        r2 = 0.0; rmse = 0.0; maxErr = 0.0;
        return;
    }

    double sumSqErr = 0.0;
    maxErr = 0.0;

    // Calculate mean of Y
    std::vector<double> meanY(m_numOutputs, 0.0);
    for (int s = 0; s < numSamples; ++s) {
        for (int o = 0; o < m_numOutputs; ++o) {
            meanY[o] += Y[s][o];
        }
    }
    for (int o = 0; o < m_numOutputs; ++o) {
        meanY[o] /= numSamples;
    }

    double sumSqTot = 0.0;

    for (int s = 0; s < numSamples; ++s) {
        std::vector<double> yPred = predict(X[s]);
        for (int o = 0; o < m_numOutputs; ++o) {
            double diff = yPred[o] - Y[s][o];
            double absDiff = std::abs(diff);
            sumSqErr += diff * diff;
            if (absDiff > maxErr) maxErr = absDiff;

            double diffMean = Y[s][o] - meanY[o];
            sumSqTot += diffMean * diffMean;
        }
    }

    rmse = std::sqrt(sumSqErr / (numSamples * m_numOutputs));
    if (sumSqTot > 1e-12) {
        r2 = 1.0 - (sumSqErr / sumSqTot);
    } else {
        r2 = 1.0;
    }
}
