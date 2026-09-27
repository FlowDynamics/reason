#ifndef CORRELATIONDIALOG_H
#define CORRELATIONDIALOG_H

#include <QDialog>
#include "../ReasonData.h"
#include "../ReasonSolver.h"

class QComboBox;
class QTableWidget;
class QLabel;

class CorrelationDialog : public QDialog {
    Q_OBJECT
public:
    explicit CorrelationDialog(const TDimPara &para, int defaultOutputIdx = 1, QWidget *parent = nullptr);

private slots:
    void onCalculate();

private:
    const TDimPara &m_para;
    QComboBox *m_comboOutputs;
    QLabel *m_labelFormula;
    QLabel *m_labelStats;
    QTableWidget *m_table;
};

#endif // CORRELATIONDIALOG_H
