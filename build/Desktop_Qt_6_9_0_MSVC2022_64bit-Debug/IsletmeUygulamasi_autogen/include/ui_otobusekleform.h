/********************************************************************************
** Form generated from reading UI file 'otobusekleform.ui'
**
** Created by: Qt User Interface Compiler version 6.9.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_OTOBUSEKLEFORM_H
#define UI_OTOBUSEKLEFORM_H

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
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>

QT_BEGIN_NAMESPACE

class Ui_OtobusEkleForm
{
public:
    QDialogButtonBox *buttonBox;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *label;
    QLineEdit *lineEditPlaka;
    QLabel *label_2;
    QLineEdit *lineEditMarka;
    QLabel *label_3;
    QLineEdit *lineEditModel;
    QLabel *label_4;
    QSpinBox *spinBoxKoltuk;
    QLabel *label_5;
    QComboBox *comboBoxTur;
    QLabel *label_isletme;
    QComboBox *comboBox_isletme;
    QPushButton *pushButtonEkle;

    void setupUi(QDialog *OtobusEkleForm)
    {
        if (OtobusEkleForm->objectName().isEmpty())
            OtobusEkleForm->setObjectName("OtobusEkleForm");
        OtobusEkleForm->resize(1072, 626);
        OtobusEkleForm->setStyleSheet(QString::fromUtf8("dialog->setStyleSheet(\"QDialog { background: #f0f0f0; }\");"));
        buttonBox = new QDialogButtonBox(OtobusEkleForm);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setGeometry(QRect(900, 580, 156, 24));
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        groupBox = new QGroupBox(OtobusEkleForm);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(110, 80, 751, 441));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(groupBox);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        lineEditPlaka = new QLineEdit(groupBox);
        lineEditPlaka->setObjectName("lineEditPlaka");

        gridLayout->addWidget(lineEditPlaka, 0, 1, 1, 1);

        label_2 = new QLabel(groupBox);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        lineEditMarka = new QLineEdit(groupBox);
        lineEditMarka->setObjectName("lineEditMarka");

        gridLayout->addWidget(lineEditMarka, 1, 1, 1, 1);

        label_3 = new QLabel(groupBox);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 2, 0, 1, 1);

        lineEditModel = new QLineEdit(groupBox);
        lineEditModel->setObjectName("lineEditModel");

        gridLayout->addWidget(lineEditModel, 2, 1, 1, 1);

        label_4 = new QLabel(groupBox);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 3, 0, 1, 1);

        spinBoxKoltuk = new QSpinBox(groupBox);
        spinBoxKoltuk->setObjectName("spinBoxKoltuk");

        gridLayout->addWidget(spinBoxKoltuk, 3, 1, 1, 1);

        label_5 = new QLabel(groupBox);
        label_5->setObjectName("label_5");

        gridLayout->addWidget(label_5, 4, 0, 1, 1);

        comboBoxTur = new QComboBox(groupBox);
        comboBoxTur->addItem(QString());
        comboBoxTur->addItem(QString());
        comboBoxTur->addItem(QString());
        comboBoxTur->addItem(QString());
        comboBoxTur->setObjectName("comboBoxTur");

        gridLayout->addWidget(comboBoxTur, 4, 1, 1, 1);

        label_isletme = new QLabel(groupBox);
        label_isletme->setObjectName("label_isletme");

        gridLayout->addWidget(label_isletme, 5, 0, 1, 1);

        comboBox_isletme = new QComboBox(groupBox);
        comboBox_isletme->setObjectName("comboBox_isletme");

        gridLayout->addWidget(comboBox_isletme, 5, 1, 1, 1);

        pushButtonEkle = new QPushButton(groupBox);
        pushButtonEkle->setObjectName("pushButtonEkle");

        gridLayout->addWidget(pushButtonEkle, 6, 2, 1, 1);


        retranslateUi(OtobusEkleForm);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, OtobusEkleForm, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, OtobusEkleForm, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(OtobusEkleForm);
    } // setupUi

    void retranslateUi(QDialog *OtobusEkleForm)
    {
        OtobusEkleForm->setWindowTitle(QCoreApplication::translate("OtobusEkleForm", "Dialog", nullptr));
        groupBox->setTitle(QCoreApplication::translate("OtobusEkleForm", "Firmaya Otob\303\274s Ekleme", nullptr));
        label->setText(QCoreApplication::translate("OtobusEkleForm", "Plaka", nullptr));
        label_2->setText(QCoreApplication::translate("OtobusEkleForm", "Marka", nullptr));
        label_3->setText(QCoreApplication::translate("OtobusEkleForm", "Model", nullptr));
        label_4->setText(QCoreApplication::translate("OtobusEkleForm", "Koltuk Say\304\261s\304\261", nullptr));
        label_5->setText(QCoreApplication::translate("OtobusEkleForm", "Otob\303\274s T\303\274r\303\274", nullptr));
        comboBoxTur->setItemText(0, QCoreApplication::translate("OtobusEkleForm", "\305\236ehirleraras\304\261", nullptr));
        comboBoxTur->setItemText(1, QCoreApplication::translate("OtobusEkleForm", "\305\236ehir \304\260\303\247i", nullptr));
        comboBoxTur->setItemText(2, QCoreApplication::translate("OtobusEkleForm", "Turizm", nullptr));
        comboBoxTur->setItemText(3, QCoreApplication::translate("OtobusEkleForm", "Personel Servisi", nullptr));

        label_isletme->setText(QCoreApplication::translate("OtobusEkleForm", "\304\260\305\237letme Se\303\247", nullptr));
        pushButtonEkle->setText(QCoreApplication::translate("OtobusEkleForm", "Ekle", nullptr));
    } // retranslateUi

};

namespace Ui {
    class OtobusEkleForm: public Ui_OtobusEkleForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_OTOBUSEKLEFORM_H
