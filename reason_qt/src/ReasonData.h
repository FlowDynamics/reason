#ifndef REASONDATA_H
#define REASONDATA_H

#include <QString>
#include <QStringList>
#include <vector>
#include <cmath>
#include <algorithm>

constexpr int MAX_PARAMETERS = 100;
constexpr int MAX_VALUES = 64000;

struct TDimPara {
    int NumberofParameters = 0;
    int NumberofValues = 0;

    std::vector<QString> Names;
    std::vector<bool> OutFlag;         // true = Output (o), false = Input (i)
    std::vector<bool> DataThereFlag;

    std::vector<int> DNummer;          // Row index or ID
    std::vector<std::vector<double>> Value; // Value[parameterIndex 1..N][valueIndex 0..M-1]

    std::vector<double> mean;
    std::vector<double> EquiValue;
    std::vector<double> deviation;
    std::vector<double> min;
    std::vector<double> max;
    std::vector<bool> EquiFlag;
    std::vector<double> sigma;

    void initialize(int numParams, int numValues) {
        NumberofParameters = numParams;
        NumberofValues = numValues;

        Names.assign(numParams + 1, QString());
        OutFlag.assign(numParams + 1, false);
        DataThereFlag.assign(numParams + 1, true);

        DNummer.assign(numValues, 0);
        Value.assign(numParams + 1, std::vector<double>(numValues, 0.0));

        mean.assign(numParams + 1, 0.0);
        EquiValue.assign(numParams + 1, 0.0);
        deviation.assign(numParams + 1, 0.0);
        min.assign(numParams + 1, 0.0);
        max.assign(numParams + 1, 0.0);
        EquiFlag.assign(numParams + 1, false);
        sigma.assign(numParams + 1, 0.0);
    }

    void calculateStatistics() {
        if (NumberofValues <= 0) return;

        for (int p = 1; p <= NumberofParameters; ++p) {
            double sum = 0.0;
            double pMin = 1e30;
            double pMax = -1e30;

            for (int v = 0; v < NumberofValues; ++v) {
                double val = Value[p][v];
                sum += val;
                if (val < pMin) pMin = val;
                if (val > pMax) pMax = val;
            }

            min[p] = pMin;
            max[p] = pMax;
            mean[p] = sum / NumberofValues;
            EquiValue[p] = mean[p];

            // Standard deviation
            double varianceSum = 0.0;
            for (int v = 0; v < NumberofValues; ++v) {
                double diff = Value[p][v] - mean[p];
                varianceSum += diff * diff;
            }

            if (NumberofValues > 1) {
                deviation[p] = std::sqrt(varianceSum / (NumberofValues - 1));
            } else {
                deviation[p] = 0.0;
            }
            sigma[p] = deviation[p];
        }
    }
};

class ReasonDataLoader {
public:
    static bool loadRsnFile(const QString &filePath, TDimPara &para, QString &errorMsg);
    static bool saveRsnFile(const QString &filePath, const TDimPara &para, QString &errorMsg);
};

#endif // REASONDATA_H
