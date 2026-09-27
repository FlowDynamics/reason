#include "EqualizerDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QLabel>
#include <QSlider>
#include <QDoubleSpinBox>
#include <QPushButton>

EqualizerDialog::EqualizerDialog(TDimPara &para, QWidget *parent)
    : QDialog(parent), m_para(para) {
    setWindowTitle("Input Equalizer");
    resize(550, 480);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QLabel *infoLabel = new QLabel("Adjust baseline/operating point values for input parameters:", this);
    mainLayout->addWidget(infoLabel);

    // Scrollable area for parameters
    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    QWidget *container = new QWidget(scrollArea);
    QGridLayout *grid = new QGridLayout(container);
    grid->setColumnStretch(1, 1);

    int row = 0;
    for (int p = 1; p <= m_para.NumberofParameters; ++p) {
        if (m_para.OutFlag[p]) continue; // only inputs

        double pMin = m_para.min[p];
        double pMax = m_para.max[p];
        double currentVal = m_para.EquiValue[p];
        if (currentVal < pMin || currentVal > pMax) currentVal = m_para.mean[p];

        QLabel *label = new QLabel(QString("<b>%1</b>:").arg(m_para.Names[p]), container);

        QSlider *slider = new QSlider(Qt::Horizontal, container);
        slider->setRange(0, 1000);

        QDoubleSpinBox *spin = new QDoubleSpinBox(container);
        spin->setRange(pMin - std::abs(pMin), pMax + std::abs(pMax));
        spin->setDecimals(4);
        spin->setSingleStep((pMax - pMin) / 100.0);
        spin->setValue(currentVal);

        double range = pMax - pMin;
        if (range > 1e-12) {
            int sliderPos = static_cast<int>(((currentVal - pMin) / range) * 1000.0);
            slider->setValue(sliderPos);
        } else {
            slider->setValue(500);
        }

        // Connect slider and spinbox
        connect(slider, &QSlider::valueChanged, [spin, pMin, range](int val) {
            double v = pMin + (val / 1000.0) * range;
            spin->blockSignals(true);
            spin->setValue(v);
            spin->blockSignals(false);
        });

        connect(spin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), [slider, pMin, range](double v) {
            if (range > 1e-12) {
                int sVal = static_cast<int>(((v - pMin) / range) * 1000.0);
                slider->blockSignals(true);
                slider->setValue(std::clamp(sVal, 0, 1000));
                slider->blockSignals(false);
            }
        });

        grid->addWidget(label, row, 0);
        grid->addWidget(slider, row, 1);
        grid->addWidget(spin, row, 2);

        m_controls.push_back({p, spin, slider});
        row++;
    }

    container->setLayout(grid);
    scrollArea->setWidget(container);
    mainLayout->addWidget(scrollArea, 1);

    // Bottom buttons
    QHBoxLayout *btnLayout = new QHBoxLayout();
    QPushButton *resetBtn = new QPushButton("Reset to Mean", this);
    QPushButton *okBtn = new QPushButton("OK", this);
    QPushButton *cancelBtn = new QPushButton("Cancel", this);

    connect(resetBtn, &QPushButton::clicked, this, &EqualizerDialog::onResetToMean);
    connect(okBtn, &QPushButton::clicked, this, &EqualizerDialog::onApply);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    btnLayout->addWidget(resetBtn);
    btnLayout->addStretch();
    btnLayout->addWidget(okBtn);
    btnLayout->addWidget(cancelBtn);
    mainLayout->addLayout(btnLayout);
}

void EqualizerDialog::onResetToMean() {
    for (const auto &ctrl : m_controls) {
        int p = ctrl.paramIndex;
        double meanVal = m_para.mean[p];
        ctrl.spin->setValue(meanVal);
    }
}

void EqualizerDialog::onApply() {
    for (const auto &ctrl : m_controls) {
        m_para.EquiValue[ctrl.paramIndex] = ctrl.spin->value();
    }
    accept();
}
