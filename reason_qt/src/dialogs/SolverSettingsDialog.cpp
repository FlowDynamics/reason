#include "SolverSettingsDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QRadioButton>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QPushButton>

SolverSettingsDialog::SolverSettingsDialog(SolverConfig &config, QWidget *parent)
    : QDialog(parent), m_config(config) {
    setWindowTitle("Solver Settings");
    setFixedSize(320, 260);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // 1. Kernel function group
    QGroupBox *kernelGroup = new QGroupBox("Kernel Function", this);
    QVBoxLayout *kernelLayout = new QVBoxLayout(kernelGroup);
    m_radioInvDist = new QRadioButton("Inverse Distance (1/d)", kernelGroup);
    m_radioGauss = new QRadioButton("Gaussian RBF (exp(-0.5*(d/sigma)^2))", kernelGroup);

    if (config.kernelFunction == 1) {
        m_radioGauss->setChecked(true);
    } else {
        m_radioInvDist->setChecked(true);
    }

    kernelLayout->addWidget(m_radioInvDist);
    kernelLayout->addWidget(m_radioGauss);
    mainLayout->addWidget(kernelGroup);

    // 2. Parameters group
    QGroupBox *paramGroup = new QGroupBox("Parameters", this);
    QFormLayout *formLayout = new QFormLayout(paramGroup);

    m_spinSigma = new QDoubleSpinBox(paramGroup);
    m_spinSigma->setRange(0.01, 100.0);
    m_spinSigma->setSingleStep(0.5);
    m_spinSigma->setValue(config.sigmaFactor);

    m_spinPoints = new QSpinBox(paramGroup);
    m_spinPoints->setRange(1, 1000);
    m_spinPoints->setValue(config.supportingPoints);

    formLayout->addRow("Sigma-Factor:", m_spinSigma);
    formLayout->addRow("Supporting Points:", m_spinPoints);
    mainLayout->addWidget(paramGroup);

    // 3. Buttons
    QHBoxLayout *btnLayout = new QHBoxLayout();
    QPushButton *okBtn = new QPushButton("OK", this);
    QPushButton *cancelBtn = new QPushButton("Cancel", this);

    connect(okBtn, &QPushButton::clicked, this, &SolverSettingsDialog::onApply);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    btnLayout->addStretch();
    btnLayout->addWidget(okBtn);
    btnLayout->addWidget(cancelBtn);
    mainLayout->addLayout(btnLayout);
}

void SolverSettingsDialog::onApply() {
    m_config.kernelFunction = m_radioGauss->isChecked() ? 1 : 0;
    m_config.sigmaFactor = m_spinSigma->value();
    m_config.supportingPoints = m_spinPoints->value();
    accept();
}
