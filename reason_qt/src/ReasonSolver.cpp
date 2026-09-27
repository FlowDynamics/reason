#include "ReasonSolver.h"
#include "numerics/linpack.h"
#include <cmath>
#include <algorithm>
#include <numeric>

double ReasonSolver::evaluateDistanceMethod(
    int outputParamIndex,
    const TDimPara &para,
    const std::vector<double> &targetInputs,
    const SolverConfig &config,
    double *outMeanDistance,
    int leaveOutRowIndex,
    const std::vector<int> &forcedInputs
) {
    if (para.NumberofValues <= 0 || outputParamIndex <= 0 || outputParamIndex > para.NumberofParameters) {
        if (outMeanDistance) *outMeanDistance = 0.0;
        return 0.0;
    }

    const double TINY_EPS = 1e-8;
    int numValues = para.NumberofValues;
    int k = std::min(config.supportingPoints, numValues);
    if (leaveOutRowIndex >= 0 && k > numValues - 1) {
        k = std::max(1, numValues - 1);
    }
    if (k < 1) k = 1;

    // 1. Calculate normalized Euclidean distances
    struct DistPair {
        int index;
        double dist;
    };
    std::vector<DistPair> distances;
    distances.reserve(numValues);

    for (int v = 0; v < numValues; ++v) {
        if (v == leaveOutRowIndex) continue;

        double sumSq = 0.0;
        for (int p = 1; p <= para.NumberofParameters; ++p) {
            if (p == outputParamIndex) continue;
            bool isInput = !para.OutFlag[p];
            for (int f : forcedInputs) {
                if (f == p) { isInput = true; break; }
            }
            if (!isInput) continue;

            double range = para.max[p] - para.min[p];
            if (range < TINY_EPS) range = 1.0;

            double targetVal = (p < targetInputs.size()) ? targetInputs[p] : para.mean[p];
            double normActual = (para.Value[p][v] - para.min[p]) / range;
            double normTarget = (targetVal - para.min[p]) / range;

            double diff = normActual - normTarget;
            sumSq += diff * diff;
        }

        distances.push_back({v, std::sqrt(sumSq)});
    }

    if (distances.empty()) {
        if (outMeanDistance) *outMeanDistance = 0.0;
        return para.mean[outputParamIndex];
    }

    // 2. Sort by distance to find k nearest neighbors
    int actualK = std::min(k, static_cast<int>(distances.size()));
    std::partial_sort(
        distances.begin(),
        distances.begin() + actualK,
        distances.end(),
        [](const DistPair &a, const DistPair &b) { return a.dist < b.dist; }
    );

    // 3. Compute mean distance of the k nearest points
    double meanDist = 0.0;
    for (int i = 0; i < actualK; ++i) {
        meanDist += distances[i].dist;
    }
    meanDist /= actualK;
    if (outMeanDistance) *outMeanDistance = meanDist;

    // 4. Weighting
    double sumWeights = 0.0;
    double weightedValSum = 0.0;

    if (config.kernelFunction == 0) {
        // Inverse distance weighting
        for (int i = 0; i < actualK; ++i) {
            double d = std::max(distances[i].dist, TINY_EPS);
            double w = 1.0 / d;
            sumWeights += w;
            weightedValSum += w * para.Value[outputParamIndex][distances[i].index];
        }
    } else {
        // Gaussian RBF
        double sigma = config.sigmaFactor * meanDist;
        if (sigma < TINY_EPS) sigma = 1.0;
        double twoSigmaSq = 2.0 * sigma * sigma;

        for (int i = 0; i < actualK; ++i) {
            double d = distances[i].dist;
            double w = std::exp(-(d * d) / twoSigmaSq);
            if (w < TINY_EPS) w = TINY_EPS;
            sumWeights += w;
            weightedValSum += w * para.Value[outputParamIndex][distances[i].index];
        }
    }

    if (sumWeights < TINY_EPS) {
        return para.mean[outputParamIndex];
    }

    return weightedValSum / sumWeights;
}

RegressionResult ReasonSolver::calculateLinearRegression(
    const std::vector<double> &x,
    const std::vector<double> &y
) {
    RegressionResult res;
    size_t n = std::min(x.size(), y.size());
    if (n < 2) return res;

    double sumX = 0.0, sumY = 0.0;
    for (size_t i = 0; i < n; ++i) {
        sumX += x[i];
        sumY += y[i];
    }
    double meanX = sumX / n;
    double meanY = sumY / n;

    double sxx = 0.0, syy = 0.0, sxy = 0.0;
    for (size_t i = 0; i < n; ++i) {
        double dx = x[i] - meanX;
        double dy = y[i] - meanY;
        sxx += dx * dx;
        syy += dy * dy;
        sxy += dx * dy;
    }

    if (std::abs(sxx) < 1e-12) {
        res.slope = 0.0;
        res.intercept = meanY;
        res.r = 0.0;
        res.rSquared = 0.0;
        res.stdError = 0.0;
        return res;
    }

    res.slope = sxy / sxx;
    res.intercept = meanY - res.slope * meanX;

    if (sxx > 0.0 && syy > 0.0) {
        res.r = sxy / std::sqrt(sxx * syy);
        res.rSquared = res.r * res.r;
    } else {
        res.r = 0.0;
        res.rSquared = 0.0;
    }

    double residualSum = 0.0;
    for (size_t i = 0; i < n; ++i) {
        double yFit = res.slope * x[i] + res.intercept;
        double diff = y[i] - yFit;
        residualSum += diff * diff;
    }

    if (n > 2) {
        res.stdError = std::sqrt(residualSum / (n - 2));
    } else {
        res.stdError = 0.0;
    }

    return res;
}

MultiRegressionResult ReasonSolver::calculateMultiRegression(
    const TDimPara &para,
    int outputParamIndex
) {
    MultiRegressionResult res;
    if (para.NumberofValues < 3 || outputParamIndex <= 0 || outputParamIndex > para.NumberofParameters) {
        return res;
    }

    // Identify input parameters
    std::vector<int> inputs;
    for (int p = 1; p <= para.NumberofParameters; ++p) {
        if (p != outputParamIndex && !para.OutFlag[p]) {
            inputs.push_back(p);
        }
    }

    if (inputs.empty()) return res;

    int n = para.NumberofValues;
    int m = static_cast<int>(inputs.size()) + 1; // +1 for intercept

    if (n < m) return res; // Underdetermined system

    // Form normal equations (X^T * X) * beta = X^T * y
    // Matrix A of size m x m, vector B of size m
    std::vector<double> A(m * m, 0.0);
    std::vector<double> B(m, 0.0);

    for (int row = 0; row < n; ++row) {
        std::vector<double> xRow(m);
        for (size_t j = 0; j < inputs.size(); ++j) {
            xRow[j] = para.Value[inputs[j]][row];
        }
        xRow[m - 1] = 1.0; // intercept term

        double yVal = para.Value[outputParamIndex][row];

        for (int i = 0; i < m; ++i) {
            B[i] += xRow[i] * yVal;
            for (int j = 0; j < m; ++j) {
                // Col-major indexing for linpack: A[i + j*m]
                A[i + j * m] += xRow[i] * xRow[j];
            }
        }
    }

    // Solve using LINPACK dgefa and dgesl
    std::vector<int> ipvt(m);
    int info = dgefa(A.data(), m, m, ipvt.data());
    if (info != 0) {
        res.success = false;
        return res;
    }

    dgesl(A.data(), m, m, ipvt.data(), B.data(), 0);

    res.success = true;
    res.inputIndices = inputs;
    res.coefficients.assign(B.begin(), B.begin() + inputs.size());
    res.intercept = B[m - 1];

    // Compute predicted values, residuals, and R^2
    res.predicted.resize(n);
    res.residuals.resize(n);

    double ssTot = 0.0;
    double ssRes = 0.0;
    double yMean = para.mean[outputParamIndex];

    for (int row = 0; row < n; ++row) {
        double yPred = res.intercept;
        for (size_t j = 0; j < inputs.size(); ++j) {
            yPred += res.coefficients[j] * para.Value[inputs[j]][row];
        }
        double yActual = para.Value[outputParamIndex][row];
        double diff = yActual - yPred;

        res.predicted[row] = yPred;
        res.residuals[row] = diff;

        ssRes += diff * diff;
        double meanDiff = yActual - yMean;
        ssTot += meanDiff * meanDiff;
    }

    if (ssTot > 1e-12) {
        res.rSquared = std::max(0.0, 1.0 - (ssRes / ssTot));
    } else {
        res.rSquared = 1.0;
    }

    return res;
}

HistogramResult ReasonSolver::calculateHistogram(
    const std::vector<double> &values,
    int numBins
) {
    HistogramResult res;
    if (values.empty() || numBins < 1) return res;

    double pMin = 1e30, pMax = -1e30;
    for (double v : values) {
        if (v < pMin) pMin = v;
        if (v > pMax) pMax = v;
    }

    if (std::abs(pMax - pMin) < 1e-12) {
        pMax += 1.0;
        pMin -= 1.0;
    }

    double binWidth = (pMax - pMin) / numBins;
    res.minVal = pMin;
    res.maxVal = pMax;
    res.binWidth = binWidth;
    res.counts.assign(numBins, 0);
    res.binCenters.resize(numBins);

    for (int b = 0; b < numBins; ++b) {
        res.binCenters[b] = pMin + (b + 0.5) * binWidth;
    }

    for (double v : values) {
        int b = static_cast<int>((v - pMin) / binWidth);
        if (b < 0) b = 0;
        if (b >= numBins) b = numBins - 1;
        res.counts[b]++;
    }

    return res;
}

std::vector<double> ReasonSolver::calculateSensitivities(
    const TDimPara &para,
    int outputParamIndex,
    const std::vector<double> &baselineInputs,
    const SolverConfig &config
) {
    std::vector<double> sensitivities(para.NumberofParameters + 1, 0.0);
    if (para.NumberofValues <= 0 || outputParamIndex <= 0 || outputParamIndex > para.NumberofParameters) {
        return sensitivities;
    }

    double outRange = para.max[outputParamIndex] - para.min[outputParamIndex];
    if (outRange < 1e-8) outRange = 1.0;

    for (int p = 1; p <= para.NumberofParameters; ++p) {
        if (p == outputParamIndex || para.OutFlag[p]) continue;

        double inRange = para.max[p] - para.min[p];
        if (inRange < 1e-8) inRange = 1.0;

        double delta = 0.01 * inRange; // 1% perturbation
        std::vector<double> inputsPlus = baselineInputs;
        std::vector<double> inputsMinus = baselineInputs;

        inputsPlus[p] += delta;
        inputsMinus[p] -= delta;

        double yPlus = evaluateDistanceMethod(outputParamIndex, para, inputsPlus, config);
        double yMinus = evaluateDistanceMethod(outputParamIndex, para, inputsMinus, config);

        double dydx = (yPlus - yMinus) / (2.0 * delta);
        // Normalized relative sensitivity: |dy/dx| * (delta_x / delta_y)
        double normSensi = std::abs(dydx) * (inRange / outRange);
        sensitivities[p] = normSensi;
    }

    return sensitivities;
}

ValidationResult ReasonSolver::runLeaveOneOutValidation(
    const TDimPara &para,
    int outputParamIndex,
    const SolverConfig &config
) {
    ValidationResult res;
    int n = para.NumberofValues;
    if (n <= 0 || outputParamIndex <= 0 || outputParamIndex > para.NumberofParameters) {
        return res;
    }

    res.measured.resize(n);
    res.predicted.resize(n);
    res.differences.resize(n);

    double sumSqDiff = 0.0;
    double sumAbsDiff = 0.0;
    double ssTot = 0.0;
    double yMean = para.mean[outputParamIndex];

    std::vector<double> pointInputs(para.NumberofParameters + 1);

    for (int v = 0; v < n; ++v) {
        for (int p = 1; p <= para.NumberofParameters; ++p) {
            pointInputs[p] = para.Value[p][v];
        }

        double yPred = evaluateDistanceMethod(outputParamIndex, para, pointInputs, config, nullptr, v);
        double yActual = para.Value[outputParamIndex][v];
        double diff = yPred - yActual;

        res.measured[v] = yActual;
        res.predicted[v] = yPred;
        res.differences[v] = std::abs(diff);

        sumSqDiff += diff * diff;
        sumAbsDiff += std::abs(diff);

        double meanDiff = yActual - yMean;
        ssTot += meanDiff * meanDiff;
    }

    res.rmse = std::sqrt(sumSqDiff / n);
    res.mae = sumAbsDiff / n;

    if (ssTot > 1e-12) {
        res.rSquared = std::max(0.0, 1.0 - (sumSqDiff / ssTot));
    } else {
        res.rSquared = 1.0;
    }

    return res;
}

void ReasonSolver::evaluateDistanceGrid2D(
    int outputParamIndex,
    int xParamIndex,
    int yParamIndex,
    const TDimPara &para,
    const std::vector<double> &baselineInputs,
    const SolverConfig &config,
    int gridNx,
    int gridNy,
    double minX, double maxX,
    double minY, double maxY,
    std::vector<std::vector<double>> &outZ,
    std::vector<std::vector<double>> &outError,
    double &meanDistTotal
) {
    if (gridNx < 2) gridNx = 2;
    if (gridNy < 2) gridNy = 2;

    outZ.assign(gridNx, std::vector<double>(gridNy, 0.0));
    outError.assign(gridNx, std::vector<double>(gridNy, 0.0));

    std::vector<double> query = baselineInputs;
    if (query.size() <= static_cast<size_t>(para.NumberofParameters)) {
        query.resize(para.NumberofParameters + 1, 0.0);
        for (int p = 1; p <= para.NumberofParameters; ++p) {
            query[p] = (para.EquiValue[p] != 0.0) ? para.EquiValue[p] : para.mean[p];
        }
    }

    double sumDist = 0.0;
    int count = 0;
    std::vector<int> forced = {xParamIndex, yParamIndex};

    for (int i = 0; i < gridNx; ++i) {
        double xVal = minX + (maxX - minX) * i / (gridNx - 1);
        query[xParamIndex] = xVal;

        for (int j = 0; j < gridNy; ++j) {
            double yVal = minY + (maxY - minY) * j / (gridNy - 1);
            query[yParamIndex] = yVal;

            double meanDist = 0.0;
            double zVal = evaluateDistanceMethod(
                outputParamIndex, para, query, config, &meanDist, -1, forced
            );
            outZ[i][j] = zVal;
            outError[i][j] = meanDist;
            sumDist += meanDist;
            count++;
        }
    }

    meanDistTotal = (count > 0) ? (sumDist / count) : 0.0;
}

ReasonSolver::VariationCurve ReasonSolver::evaluate1ParameterCurve(
    int outputParamIndex,
    int varyParamIndex,
    const TDimPara &para,
    const std::vector<double> &baselineInputs,
    const SolverConfig &config,
    int numPoints
) {
    VariationCurve curve;
    if (numPoints < 2) numPoints = 2;
    curve.xVals.reserve(numPoints);
    curve.zVals.reserve(numPoints);
    curve.upperBand.reserve(numPoints);
    curve.lowerBand.reserve(numPoints);

    double xMin = para.min[varyParamIndex];
    double xMax = para.max[varyParamIndex];
    if (std::abs(xMax - xMin) < 1e-8) {
        xMin -= 0.5;
        xMax += 0.5;
    }

    std::vector<double> query = baselineInputs;
    if (query.size() <= static_cast<size_t>(para.NumberofParameters)) {
        query.resize(para.NumberofParameters + 1, 0.0);
        for (int p = 1; p <= para.NumberofParameters; ++p) {
            query[p] = (para.EquiValue[p] != 0.0) ? para.EquiValue[p] : para.mean[p];
        }
    }

    std::vector<int> forced = {varyParamIndex};

    for (int k = 0; k < numPoints; ++k) {
        double x = xMin + (xMax - xMin) * k / (numPoints - 1);
        query[varyParamIndex] = x;

        double meanDist = 0.0;
        double z = evaluateDistanceMethod(
            outputParamIndex, para, query, config, &meanDist, -1, forced
        );

        curve.xVals.push_back(x);
        curve.zVals.push_back(z);
        double delta = meanDist * 0.15 * std::abs(z);
        if (delta < 0.005 * std::abs(z)) delta = 0.005 * std::abs(z);
        curve.upperBand.push_back(z + delta);
        curve.lowerBand.push_back(z - delta);
    }

    return curve;
}

