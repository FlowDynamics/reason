#ifndef SOLVERSETTINGSDIALOG_H
#define SOLVERSETTINGSDIALOG_H

#include <QDialog>
#include "../ReasonSolver.h"

class QRadioButton;
class QDoubleSpinBox;
class QSpinBox;

class SolverSettingsDialog : public QDialog {
    Q_OBJECT
public:
    explicit SolverSettingsDialog(SolverConfig &config, QWidget *parent = nullptr);

private slots:
    void onApply();

private:
    SolverConfig &m_config;
    QRadioButton *m_radioInvDist;
    QRadioButton *m_radioGauss;
    QDoubleSpinBox *m_spinSigma;
    QSpinBox *m_spinPoints;
};

#endif // SOLVERSETTINGSDIALOG_H
