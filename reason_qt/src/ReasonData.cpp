#include "ReasonData.h"
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QLocale>

bool ReasonDataLoader::loadRsnFile(const QString &filePath, TDimPara &para, QString &errorMsg) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        errorMsg = QString("Could not open file: %1").arg(file.errorString());
        return false;
    }

    QTextStream in(&file);
    QString line;

    // 1. Read header line
    if (in.atEnd()) {
        errorMsg = "File is empty";
        return false;
    }

    line = in.readLine().trimmed();
    QStringList headerTokens = line.split(QRegularExpression("[\\t]+"), Qt::SkipEmptyParts);
    if (headerTokens.size() < 2) {
        // Fallback: try splitting by spaces
        headerTokens = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
    }

    if (headerTokens.size() < 2) {
        errorMsg = "Invalid header line in .rsn file.";
        return false;
    }

    // Number of parameters (excluding the first 'Name' / index column)
    int numParams = headerTokens.size() - 1;

    // 2. Read Flag line
    if (in.atEnd()) {
        errorMsg = "Missing flag line in .rsn file.";
        return false;
    }

    line = in.readLine().trimmed();
    QStringList flagTokens = line.split(QRegularExpression("[\\t]+"), Qt::SkipEmptyParts);
    if (flagTokens.size() < 2) {
        flagTokens = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
    }

    // 3. Collect all data lines
    struct TempRow {
        int id;
        std::vector<double> vals;
    };
    std::vector<TempRow> rows;
    QLocale german(QLocale::German);
    QLocale cLocale(QLocale::C);

    int lineCount = 2;
    while (!in.atEnd()) {
        line = in.readLine().trimmed();
        lineCount++;
        if (line.isEmpty()) continue;

        QStringList tokens = line.split(QRegularExpression("[\\t]+"), Qt::SkipEmptyParts);
        if (tokens.size() < 2) {
            tokens = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
        }

        if (tokens.size() < numParams + 1) {
            // Fewer columns than header, skip or pad
            continue;
        }

        TempRow row;
        row.id = tokens[0].toInt();
        row.vals.resize(numParams + 1);

        for (int p = 1; p <= numParams; ++p) {
            QString strVal = tokens[p].trimmed();
            // Replace comma with dot if present
            strVal.replace(',', '.');
            bool ok = false;
            double val = strVal.toDouble(&ok);
            if (!ok) {
                val = 0.0;
            }
            row.vals[p] = val;
        }
        rows.push_back(row);
    }

    int numValues = static_cast<int>(rows.size());
    if (numValues == 0) {
        errorMsg = "No valid data rows found in file.";
        return false;
    }

    para.initialize(numParams, numValues);

    // Set parameter names
    for (int p = 1; p <= numParams; ++p) {
        para.Names[p] = headerTokens[p].trimmed();
    }

    // Set flags
    for (int p = 1; p <= numParams; ++p) {
        if (p < flagTokens.size()) {
            QString flag = flagTokens[p].trimmed().toLower();
            para.OutFlag[p] = (flag == "o" || flag == "out" || flag == "output");
        } else {
            para.OutFlag[p] = false;
        }
    }

    // Populate data values
    for (int v = 0; v < numValues; ++v) {
        para.DNummer[v] = rows[v].id;
        for (int p = 1; p <= numParams; ++p) {
            para.Value[p][v] = rows[v].vals[p];
        }
    }

    para.calculateStatistics();
    return true;
}

bool ReasonDataLoader::saveRsnFile(const QString &filePath, const TDimPara &para, QString &errorMsg) {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        errorMsg = QString("Could not write to file: %1").arg(file.errorString());
        return false;
    }

    QTextStream out(&file);

    // Header line
    out << "Name";
    for (int p = 1; p <= para.NumberofParameters; ++p) {
        out << "\t" << para.Names[p];
    }
    out << "\n";

    // Flag line
    out << "Flag";
    for (int p = 1; p <= para.NumberofParameters; ++p) {
        out << "\t" << (para.OutFlag[p] ? "o" : "i");
    }
    out << "\n";

    // Data rows
    for (int v = 0; v < para.NumberofValues; ++v) {
        out << (v + 1);
        for (int p = 1; p <= para.NumberofParameters; ++p) {
            out << "\t" << QString::number(para.Value[p][v], 'g', 10);
        }
        out << "\n";
    }

    return true;
}
