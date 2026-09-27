#ifndef EQUALIZERDIALOG_H
#define EQUALIZERDIALOG_H

#include <QDialog>
#include "../ReasonData.h"

class QDoubleSpinBox;
class QSlider;

class EqualizerDialog : public QDialog {
    Q_OBJECT
public:
    explicit EqualizerDialog(TDimPara &para, QWidget *parent = nullptr);

private slots:
    void onResetToMean();
    void onApply();

private:
    TDimPara &m_para;
    struct ParamControls {
        int paramIndex;
        QDoubleSpinBox *spin;
        QSlider *slider;
    };
    std::vector<ParamControls> m_controls;
};

#endif // EQUALIZERDIALOG_H
