#ifndef REASONSOLVER_H
#define REASONSOLVER_H

#include "ReasonData.h"
#include <vector>

struct SolverConfig {
    int kernelFunction = 0;    // 0 = Inverse Distance, 1 = Gaussian RBF
    double sigmaFactor = 4.0;  // Multiplier for Gaussian sigma
    int supportingPoints = 20; // Number of nearest neighbors
    int resolution = 2;        // Solution resolution
};

struct RegressionResult {
    double slope = 0.0;
    double intercept = 0.0;
    double r = 0.0;
    double rSquared = 0.0;
    double stdError = 0.0;
};

struct MultiRegressionResult {
    bool success = false;
    std::vector<int> inputIndices;
    std::vector<double> coefficients;
    double intercept = 0.0;
    double rSquared = 0.0;
    std::vector<double> predicted;
    std::vector<double> residuals;
};

struct ValidationResult {
    double rmse = 0.0;
    double mae = 0.0;
    double rSquared = 0.0;
    std::vector<double> measured;
    std::vector<double> predicted;
    std::vector<double> differences;
};

struct HistogramResult {
    std::vector<double> binCenters;
    std::vector<int> counts;
    double minVal = 0.0;
    double maxVal = 0.0;
    double binWidth = 0.0;
};

class ReasonSolver {
public:
    // Distance-based surrogate model (Abstandsmethode)
    static double evaluateDistanceMethod(
        int outputParamIndex,
        const TDimPara &para,
        const std::vector<double> &targetInputs, // target values indexed by parameter [1..N]
        const SolverConfig &config,
        double *outMeanDistance = nullptr,
        int leaveOutRowIndex = -1
    );

    // 2D Linear Regression
    static RegressionResult calculateLinearRegression(
        const std::vector<double> &x,
        const std::vector<double> &y
    );

    // Multi-linear regression using linpack
    static MultiRegressionResult calculateMultiRegression(
        const TDimPara &para,
        int outputParamIndex
    );

    // Calculate histogram
    static HistogramResult calculateHistogram(
        const std::vector<double> &values,
        int numBins = 20
    );

    // Calculate parameter sensitivities
    static std::vector<double> calculateSensitivities(
        const TDimPara &para,
        int outputParamIndex,
        const std::vector<double> &baselineInputs,
        const SolverConfig &config
    );

    // Leave-One-Out (LoO) Cross Validation
    static ValidationResult runLeaveOneOutValidation(
        const TDimPara &para,
        int outputParamIndex,
        const SolverConfig &config
    );
};

#endif // REASONSOLVER_H
