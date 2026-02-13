/********************************************************************************
** Form generated from reading UI file 'yolcu.ui'
**
** Created by: Qt User Interface Compiler version 6.9.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_YOLCU_H
#define UI_YOLCU_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>

QT_BEGIN_NAMESPACE

class Ui_yolcu
{
public:
    QDialogButtonBox *buttonBox;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *label_12;
    QLineEdit *lineAd;
    QLabel *label_11;
    QLineEdit *lineSoyad;
    QLabel *label_7;
    QLineEdit *lineTC;
    QLabel *label_9;
    QLineEdit *lineTelefon;
    QLabel *label_8;
    QLineEdit *lineEmail;
    QLabel *label_10;
    QComboBox *comboCinsiyet;

    void setupUi(QDialog *yolcu)
    {
        if (yolcu->objectName().isEmpty())
            yolcu->setObjectName("yolcu");
        yolcu->resize(1062, 495);
        yolcu->setStyleSheet(QString::fromUtf8("QMainWindow {\n"
"    background-image: url(:/images/yolcu.jpg);\n"
"}\n"
""));
        buttonBox = new QDialogButtonBox(yolcu);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setGeometry(QRect(700, 440, 341, 32));
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        groupBox = new QGroupBox(yolcu);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(210, 50, 611, 331));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName("gridLayout");
        label_12 = new QLabel(groupBox);
        label_12->setObjectName("label_12");

        gridLayout->addWidget(label_12, 0, 0, 1, 1);

        lineAd = new QLineEdit(groupBox);
        lineAd->setObjectName("lineAd");

        gridLayout->addWidget(lineAd, 0, 1, 1, 1);

        label_11 = new QLabel(groupBox);
        label_11->setObjectName("label_11");

        gridLayout->addWidget(label_11, 1, 0, 1, 1);

        lineSoyad = new QLineEdit(groupBox);
        lineSoyad->setObjectName("lineSoyad");

        gridLayout->addWidget(lineSoyad, 1, 1, 1, 1);

        label_7 = new QLabel(groupBox);
        label_7->setObjectName("label_7");

        gridLayout->addWidget(label_7, 2, 0, 1, 1);

        lineTC = new QLineEdit(groupBox);
        lineTC->setObjectName("lineTC");

        gridLayout->addWidget(lineTC, 2, 1, 1, 1);

        label_9 = new QLabel(groupBox);
        label_9->setObjectName("label_9");

        gridLayout->addWidget(label_9, 3, 0, 1, 1);

        lineTelefon = new QLineEdit(groupBox);
        lineTelefon->setObjectName("lineTelefon");

        gridLayout->addWidget(lineTelefon, 3, 1, 1, 1);

        label_8 = new QLabel(groupBox);
        label_8->setObjectName("label_8");

        gridLayout->addWidget(label_8, 4, 0, 1, 1);

        lineEmail = new QLineEdit(groupBox);
        lineEmail->setObjectName("lineEmail");

        gridLayout->addWidget(lineEmail, 4, 1, 1, 1);

        label_10 = new QLabel(groupBox);
        label_10->setObjectName("label_10");

        gridLayout->addWidget(label_10, 5, 0, 1, 1);

        comboCinsiyet = new QComboBox(groupBox);
        comboCinsiyet->setObjectName("comboCinsiyet");

        gridLayout->addWidget(comboCinsiyet, 5, 1, 1, 1);


        retranslateUi(yolcu);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, yolcu, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, yolcu, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(yolcu);
    } // setupUi

    void retranslateUi(QDialog *yolcu)
    {
        yolcu->setWindowTitle(QCoreApplication::translate("yolcu", "Dialog", nullptr));
        groupBox->setTitle(QCoreApplication::translate("yolcu", "Yolcu Kay\304\261t", nullptr));
        label_12->setText(QCoreApplication::translate("yolcu", "Ad", nullptr));
        label_11->setText(QCoreApplication::translate("yolcu", "Soyad", nullptr));
        label_7->setText(QCoreApplication::translate("yolcu", "TC Kimlik No", nullptr));
        label_9->setText(QCoreApplication::translate("yolcu", "Telefon", nullptr));
        label_8->setText(QCoreApplication::translate("yolcu", "Email", nullptr));
        label_10->setText(QCoreApplication::translate("yolcu", "Cinsiyet", nullptr));
    } // retranslateUi

};

namespace Ui {
    class yolcu: public Ui_yolcu {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_YOLCU_H
