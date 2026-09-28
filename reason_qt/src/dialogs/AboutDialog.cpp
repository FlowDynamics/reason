#include "AboutDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>

AboutDialog::AboutDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Info");
    setFixedSize(420, 230);
    setStyleSheet("QDialog { background-color: #f0f0f0; }");

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(15, 15, 15, 12);
    mainLayout->setSpacing(10);

    QHBoxLayout *contentLayout = new QHBoxLayout();
    contentLayout->setSpacing(16);

    // Left Icon Panel (BevelInner bvLowered, Color clWhite in InfoUnit.dfm)
    QFrame *iconFrame = new QFrame(this);
    iconFrame->setFrameShape(QFrame::Panel);
    iconFrame->setFrameShadow(QFrame::Sunken);
    iconFrame->setLineWidth(2);
    iconFrame->setFixedSize(70, 70);
    iconFrame->setStyleSheet("background-color: #ffffff; border: 2px inset #a0a0a0;");

    QVBoxLayout *iconLay = new QVBoxLayout(iconFrame);
    iconLay->setContentsMargins(4, 4, 4, 4);
    QLabel *iconLabel = new QLabel(iconFrame);
    iconLabel->setPixmap(QIcon(":/icons/reason.ico").pixmap(48, 48));
    iconLabel->setAlignment(Qt::AlignCenter);
    iconLay->addWidget(iconLabel);

    contentLayout->addWidget(iconFrame, 0, Qt::AlignTop);

    // Right Details Column
    QVBoxLayout *detailsLay = new QVBoxLayout();
    detailsLay->setSpacing(4);

    QLabel *productLabel = new QLabel("Reason", this);
    productLabel->setFont(QFont("Arial Black", 16, QFont::Bold));

    QLabel *versionLabel = new QLabel("V 0.82 (Qt 6 Edition)", this);
    versionLabel->setFont(QFont("Arial", 10));

    QLabel *copyrightLabel = new QLabel("Copyright by Frank R\xC3\xBC" "ckert (frank.rueckert@htwsaar.de)", this);
    copyrightLabel->setFont(QFont("MS Sans Serif", 9));

    QLabel *commentsLabel = new QLabel("\"No reason, no rhyme.\"", this);
    QFont commentFont("Chiller", 15, QFont::Bold);
    if (!commentFont.exactMatch()) {
        commentFont = QFont("Comic Sans MS", 12, QFont::Normal, true);
    }
    commentsLabel->setFont(commentFont);
    commentsLabel->setStyleSheet("color: #cc0000;");

    detailsLay->addWidget(productLabel);
    detailsLay->addWidget(versionLabel);
    detailsLay->addWidget(copyrightLabel);
    detailsLay->addSpacing(6);
    detailsLay->addWidget(commentsLabel);

    contentLayout->addLayout(detailsLay, 1);
    mainLayout->addLayout(contentLayout);
    mainLayout->addStretch(1);

    // OK Button at bottom right
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch(1);
    QPushButton *okBtn = new QPushButton("OK", this);
    okBtn->setFixedSize(75, 26);
    okBtn->setDefault(true);
    connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
    btnLayout->addWidget(okBtn);
    mainLayout->addLayout(btnLayout);
}
