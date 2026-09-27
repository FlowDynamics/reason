#include "CorrelationDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>

CorrelationDialog::CorrelationDialog(const TDimPara &para, int defaultOutputIdx, QWidget *parent)
    : QDialog(parent), m_para(para) {
    setWindowTitle("Correlation & Multi-Linear Regression Analysis");
    resize(650, 420);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Top control: Output parameter selector
    QHBoxLayout *topLayout = new QHBoxLayout();
    topLayout->addWidget(new QLabel("Target Output Parameter:", this));
    m_comboOutputs = new QComboBox(this);

    for (int p = 1; p <= m_para.NumberofParameters; ++p) {
        m_comboOutputs->addItem(QString("%1: %2").arg(p).arg(m_para.Names[p]), p);
    }

    if (defaultOutputIdx >= 1 && defaultOutputIdx <= m_para.NumberofParameters) {
        m_comboOutputs->setCurrentIndex(defaultOutputIdx - 1);
    }

    QPushButton *calcBtn = new QPushButton("Calculate", this);
    connect(calcBtn, &QPushButton::clicked, this, &CorrelationDialog::onCalculate);
    connect(m_comboOutputs, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &CorrelationDialog::onCalculate);

    topLayout->addWidget(m_comboOutputs, 1);
    topLayout->addWidget(calcBtn);
    mainLayout->addLayout(topLayout);

    // Formula & Stats labels
    m_labelStats = new QLabel("<b>R² = --</b>", this);
    m_labelFormula = new QLabel("Linear Regression Model", this);
    m_labelFormula->setWordWrap(true);
    m_labelFormula->setStyleSheet("background-color: #f0f0f0; padding: 6px; border: 1px solid #ccc; font-family: monospace;");

    mainLayout->addWidget(m_labelStats);
    mainLayout->addWidget(m_labelFormula);

    // Table of coefficients
    m_table = new QTableWidget(this);
    m_table->setColumnCount(6);
    m_table->setHorizontalHeaderLabels({"Idx", "Parameter", "Coefficient", "Mean", "StdDev", "Range [Min, Max]"});
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    mainLayout->addWidget(m_table, 1);

    // Bottom buttons
    QHBoxLayout *bottomLayout = new QHBoxLayout();
    QPushButton *closeBtn = new QPushButton("Close", this);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
    bottomLayout->addStretch();
    bottomLayout->addWidget(closeBtn);
    mainLayout->addLayout(bottomLayout);

    onCalculate();
}

void CorrelationDialog::onCalculate() {
    int outIdx = m_comboOutputs->currentData().toInt();
    if (outIdx <= 0 || m_para.NumberofValues < 2) return;

    MultiRegressionResult res = ReasonSolver::calculateMultiRegression(m_para, outIdx);
    if (!res.success) {
        m_labelStats->setText("<font color='red'><b>Could not solve linear system (singular matrix or too few data points).</b></font>");
        m_labelFormula->setText("");
        m_table->setRowCount(0);
        return;
    }

    m_labelStats->setText(QString("<b>R² = %1</b> (Explained Variance: %2%)")
        .arg(res.rSquared, 0, 'f', 4)
        .arg(res.rSquared * 100.0, 0, 'f', 2));

    QString formula = QString("%1 = %2").arg(m_para.Names[outIdx]).arg(res.intercept, 0, 'g', 4);
    for (size_t i = 0; i < res.inputIndices.size(); ++i) {
        int inIdx = res.inputIndices[i];
        double coef = res.coefficients[i];
        if (coef >= 0) {
            formula += QString(" + %1 · %2").arg(coef, 0, 'g', 4).arg(m_para.Names[inIdx]);
        } else {
            formula += QString(" - %1 · %2").arg(std::abs(coef), 0, 'g', 4).arg(m_para.Names[inIdx]);
        }
    }
    m_labelFormula->setText(formula);

    m_table->setRowCount(static_cast<int>(res.inputIndices.size()) + 1);

    // Intercept row
    m_table->setItem(0, 0, new QTableWidgetItem("0"));
    m_table->setItem(0, 1, new QTableWidgetItem("Intercept (Const)"));
    m_table->setItem(0, 2, new QTableWidgetItem(QString::number(res.intercept, 'g', 6)));
    m_table->setItem(0, 3, new QTableWidgetItem("-"));
    m_table->setItem(0, 4, new QTableWidgetItem("-"));
    m_table->setItem(0, 5, new QTableWidgetItem("-"));

    for (size_t i = 0; i < res.inputIndices.size(); ++i) {
        int inIdx = res.inputIndices[i];
        int row = static_cast<int>(i) + 1;
        m_table->setItem(row, 0, new QTableWidgetItem(QString::number(inIdx)));
        m_table->setItem(row, 1, new QTableWidgetItem(m_para.Names[inIdx]));
        m_table->setItem(row, 2, new QTableWidgetItem(QString::number(res.coefficients[i], 'g', 6)));
        m_table->setItem(row, 3, new QTableWidgetItem(QString::number(m_para.mean[inIdx], 'g', 6)));
        m_table->setItem(row, 4, new QTableWidgetItem(QString::number(m_para.deviation[inIdx], 'g', 6)));
        m_table->setItem(row, 5, new QTableWidgetItem(QString("[%1, %2]")
            .arg(m_para.min[inIdx], 0, 'g', 4)
            .arg(m_para.max[inIdx], 0, 'g', 4)));
    }
}
