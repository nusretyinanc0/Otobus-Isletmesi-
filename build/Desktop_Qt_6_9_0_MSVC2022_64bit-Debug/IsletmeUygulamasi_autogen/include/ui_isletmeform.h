/********************************************************************************
** Form generated from reading UI file 'isletmeform.ui'
**
** Created by: Qt User Interface Compiler version 6.9.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ISLETMEFORM_H
#define UI_ISLETMEFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>

QT_BEGIN_NAMESPACE

class Ui_isletmeform
{
public:
    QDialogButtonBox *buttonBox;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *label;
    QLineEdit *lineEditAd;
    QLabel *label_3;
    QLineEdit *lineEditVergi;
    QLabel *label_4;
    QLineEdit *lineEditTel;
    QLabel *label_5;
    QLineEdit *lineEditEmail;
    QLabel *label_2;
    QLineEdit *lineEditAdres;

    void setupUi(QDialog *isletmeform)
    {
        if (isletmeform->objectName().isEmpty())
            isletmeform->setObjectName("isletmeform");
        isletmeform->resize(809, 527);
        buttonBox = new QDialogButtonBox(isletmeform);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setGeometry(QRect(640, 480, 156, 24));
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        groupBox = new QGroupBox(isletmeform);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(120, 60, 531, 351));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(groupBox);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        lineEditAd = new QLineEdit(groupBox);
        lineEditAd->setObjectName("lineEditAd");

        gridLayout->addWidget(lineEditAd, 0, 1, 1, 1);

        label_3 = new QLabel(groupBox);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 1, 0, 1, 1);

        lineEditVergi = new QLineEdit(groupBox);
        lineEditVergi->setObjectName("lineEditVergi");

        gridLayout->addWidget(lineEditVergi, 1, 1, 1, 1);

        label_4 = new QLabel(groupBox);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 2, 0, 1, 1);

        lineEditTel = new QLineEdit(groupBox);
        lineEditTel->setObjectName("lineEditTel");

        gridLayout->addWidget(lineEditTel, 2, 1, 1, 1);

        label_5 = new QLabel(groupBox);
        label_5->setObjectName("label_5");

        gridLayout->addWidget(label_5, 3, 0, 1, 1);

        lineEditEmail = new QLineEdit(groupBox);
        lineEditEmail->setObjectName("lineEditEmail");

        gridLayout->addWidget(lineEditEmail, 3, 1, 1, 1);

        label_2 = new QLabel(groupBox);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 4, 0, 1, 1);

        lineEditAdres = new QLineEdit(groupBox);
        lineEditAdres->setObjectName("lineEditAdres");

        gridLayout->addWidget(lineEditAdres, 4, 1, 1, 1);


        retranslateUi(isletmeform);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, isletmeform, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, isletmeform, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(isletmeform);
    } // setupUi

    void retranslateUi(QDialog *isletmeform)
    {
        isletmeform->setWindowTitle(QCoreApplication::translate("isletmeform", "Dialog", nullptr));
        groupBox->setTitle(QCoreApplication::translate("isletmeform", "\304\260\305\237letme Girme", nullptr));
        label->setText(QCoreApplication::translate("isletmeform", "Firma \304\260smi ", nullptr));
        label_3->setText(QCoreApplication::translate("isletmeform", "Vergi No", nullptr));
        label_4->setText(QCoreApplication::translate("isletmeform", "Telefon", nullptr));
        lineEditTel->setInputMask(QCoreApplication::translate("isletmeform", "(999) 999 99 99;_", nullptr));
        label_5->setText(QCoreApplication::translate("isletmeform", "E-Posta", nullptr));
        label_2->setText(QCoreApplication::translate("isletmeform", "Adres", nullptr));
    } // retranslateUi

};

namespace Ui {
    class isletmeform: public Ui_isletmeform {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ISLETMEFORM_H
