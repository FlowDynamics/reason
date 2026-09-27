#include "AboutDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

AboutDialog::AboutDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("About Reason");
    setFixedSize(380, 260);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setSpacing(10);

    QLabel *titleLabel = new QLabel("<b><font size='+2'>reason</font></b><br>Version 0.82 (Qt 6 Edition)", this);
    titleLabel->setAlignment(Qt::AlignCenter);

    QLabel *taglineLabel = new QLabel("<i>\"No reason, no rhyme.\"</i>", this);
    taglineLabel->setAlignment(Qt::AlignCenter);

    QLabel *descLabel = new QLabel(
        "A multidimensional parameter analysis, surrogate modeling,\n"
        "and optimization software for injector and hydraulic systems.\n\n"
        "Ported to modern Qt 6 (64-Bit) & Qt Creator.\n\n"
        "Copyright bei frank.rueckert@htwsaar.de", this);
    descLabel->setAlignment(Qt::AlignCenter);

    QPushButton *okBtn = new QPushButton("OK", this);
    connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
    okBtn->setDefault(true);

    layout->addWidget(titleLabel);
    layout->addWidget(taglineLabel);
    layout->addWidget(descLabel);
    layout->addStretch();

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    btnLayout->addWidget(okBtn);
    btnLayout->addStretch();
    layout->addLayout(btnLayout);
}
