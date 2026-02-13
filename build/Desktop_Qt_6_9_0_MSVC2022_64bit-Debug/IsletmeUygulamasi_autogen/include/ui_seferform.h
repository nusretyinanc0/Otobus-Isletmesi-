/********************************************************************************
** Form generated from reading UI file 'seferform.ui'
**
** Created by: Qt User Interface Compiler version 6.9.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SEFERFORM_H
#define UI_SEFERFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateTimeEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_seferform
{
public:
    QDialogButtonBox *buttonBox;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *label;
    QLineEdit *lineEditSeferKodu;
    QLabel *label_2;
    QLineEdit *lineEditKalkisNoktasi;
    QLabel *label_3;
    QLineEdit *lineEditVarisNoktasi;
    QLabel *label_4;
    QDateTimeEdit *dateTimeEditKalkisZamani;
    QLabel *label_5;
    QDateTimeEdit *dateTimeEditVarisZamani;
    QLabel *label_7;
    QLineEdit *lineEditGuzergah;
    QLabel *label_9;
    QComboBox *comboBoxDurum;
    QPushButton *pushButtonEkle;

    void setupUi(QDialog *seferform)
    {
        if (seferform->objectName().isEmpty())
            seferform->setObjectName("seferform");
        seferform->resize(744, 532);
        buttonBox = new QDialogButtonBox(seferform);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setGeometry(QRect(400, 480, 341, 32));
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        groupBox = new QGroupBox(seferform);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(130, 60, 481, 371));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(groupBox);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        lineEditSeferKodu = new QLineEdit(groupBox);
        lineEditSeferKodu->setObjectName("lineEditSeferKodu");

        gridLayout->addWidget(lineEditSeferKodu, 0, 1, 1, 1);

        label_2 = new QLabel(groupBox);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        lineEditKalkisNoktasi = new QLineEdit(groupBox);
        lineEditKalkisNoktasi->setObjectName("lineEditKalkisNoktasi");

        gridLayout->addWidget(lineEditKalkisNoktasi, 1, 1, 1, 1);

        label_3 = new QLabel(groupBox);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 2, 0, 1, 1);

        lineEditVarisNoktasi = new QLineEdit(groupBox);
        lineEditVarisNoktasi->setObjectName("lineEditVarisNoktasi");

        gridLayout->addWidget(lineEditVarisNoktasi, 2, 1, 1, 1);

        label_4 = new QLabel(groupBox);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 3, 0, 1, 1);

        dateTimeEditKalkisZamani = new QDateTimeEdit(groupBox);
        dateTimeEditKalkisZamani->setObjectName("dateTimeEditKalkisZamani");

        gridLayout->addWidget(dateTimeEditKalkisZamani, 3, 1, 1, 1);

        label_5 = new QLabel(groupBox);
        label_5->setObjectName("label_5");

        gridLayout->addWidget(label_5, 4, 0, 1, 1);

        dateTimeEditVarisZamani = new QDateTimeEdit(groupBox);
        dateTimeEditVarisZamani->setObjectName("dateTimeEditVarisZamani");

        gridLayout->addWidget(dateTimeEditVarisZamani, 4, 1, 1, 1);

        label_7 = new QLabel(groupBox);
        label_7->setObjectName("label_7");

        gridLayout->addWidget(label_7, 5, 0, 1, 1);

        lineEditGuzergah = new QLineEdit(groupBox);
        lineEditGuzergah->setObjectName("lineEditGuzergah");

        gridLayout->addWidget(lineEditGuzergah, 5, 1, 1, 1);

        label_9 = new QLabel(groupBox);
        label_9->setObjectName("label_9");

        gridLayout->addWidget(label_9, 6, 0, 1, 1);

        comboBoxDurum = new QComboBox(groupBox);
        comboBoxDurum->addItem(QString());
        comboBoxDurum->addItem(QString());
        comboBoxDurum->addItem(QString());
        comboBoxDurum->setObjectName("comboBoxDurum");

        gridLayout->addWidget(comboBoxDurum, 6, 1, 1, 1);

        pushButtonEkle = new QPushButton(groupBox);
        pushButtonEkle->setObjectName("pushButtonEkle");

        gridLayout->addWidget(pushButtonEkle, 7, 0, 1, 1);


        retranslateUi(seferform);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, seferform, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, seferform, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(seferform);
    } // setupUi

    void retranslateUi(QDialog *seferform)
    {
        seferform->setWindowTitle(QCoreApplication::translate("seferform", "Dialog", nullptr));
        groupBox->setTitle(QCoreApplication::translate("seferform", "Sefer Ekran\304\261", nullptr));
        label->setText(QCoreApplication::translate("seferform", "Sefer Kodu", nullptr));
        label_2->setText(QCoreApplication::translate("seferform", "Kalk\304\261\305\237 Noktas\304\261", nullptr));
        label_3->setText(QCoreApplication::translate("seferform", "Var\304\261\305\237 Noktas\304\261", nullptr));
        label_4->setText(QCoreApplication::translate("seferform", "Kalk\304\261\305\237 Zaman\304\261", nullptr));
        label_5->setText(QCoreApplication::translate("seferform", "Var\304\261\305\237 Zaman\304\261", nullptr));
        label_7->setText(QCoreApplication::translate("seferform", "G\303\274zergah ", nullptr));
        label_9->setText(QCoreApplication::translate("seferform", "Durum", nullptr));
        comboBoxDurum->setItemText(0, QCoreApplication::translate("seferform", "Aktif", nullptr));
        comboBoxDurum->setItemText(1, QCoreApplication::translate("seferform", "\304\260ptal", nullptr));
        comboBoxDurum->setItemText(2, QCoreApplication::translate("seferform", "Tamamland\304\261", nullptr));

        pushButtonEkle->setText(QCoreApplication::translate("seferform", "Ekle", nullptr));
    } // retranslateUi

};

namespace Ui {
    class seferform: public Ui_seferform {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SEFERFORM_H
