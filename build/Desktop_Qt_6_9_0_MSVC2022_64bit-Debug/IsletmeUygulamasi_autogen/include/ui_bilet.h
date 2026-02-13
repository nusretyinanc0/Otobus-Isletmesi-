/********************************************************************************
** Form generated from reading UI file 'bilet.ui'
**
** Created by: Qt User Interface Compiler version 6.9.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BILET_H
#define UI_BILET_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QSpinBox>

QT_BEGIN_NAMESPACE

class Ui_bilet
{
public:
    QDialogButtonBox *buttonBox;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *label;
    QComboBox *comboSefer;
    QLabel *label_2;
    QSpinBox *spinKoltukNo;
    QLabel *label_3;
    QDoubleSpinBox *spinUcret;
    QLabel *label_4;
    QLineEdit *linePNR;
    QLabel *label_5;
    QComboBox *comboDurum;

    void setupUi(QDialog *bilet)
    {
        if (bilet->objectName().isEmpty())
            bilet->setObjectName("bilet");
        bilet->resize(987, 586);
        buttonBox = new QDialogButtonBox(bilet);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setGeometry(QRect(820, 540, 156, 24));
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        groupBox = new QGroupBox(bilet);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(200, 70, 521, 391));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(groupBox);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        comboSefer = new QComboBox(groupBox);
        comboSefer->setObjectName("comboSefer");

        gridLayout->addWidget(comboSefer, 0, 1, 1, 1);

        label_2 = new QLabel(groupBox);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        spinKoltukNo = new QSpinBox(groupBox);
        spinKoltukNo->setObjectName("spinKoltukNo");

        gridLayout->addWidget(spinKoltukNo, 1, 1, 1, 1);

        label_3 = new QLabel(groupBox);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 2, 0, 1, 1);

        spinUcret = new QDoubleSpinBox(groupBox);
        spinUcret->setObjectName("spinUcret");

        gridLayout->addWidget(spinUcret, 2, 1, 1, 1);

        label_4 = new QLabel(groupBox);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 3, 0, 1, 1);

        linePNR = new QLineEdit(groupBox);
        linePNR->setObjectName("linePNR");

        gridLayout->addWidget(linePNR, 3, 1, 1, 1);

        label_5 = new QLabel(groupBox);
        label_5->setObjectName("label_5");

        gridLayout->addWidget(label_5, 4, 0, 1, 1);

        comboDurum = new QComboBox(groupBox);
        comboDurum->setObjectName("comboDurum");

        gridLayout->addWidget(comboDurum, 4, 1, 1, 1);


        retranslateUi(bilet);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, bilet, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, bilet, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(bilet);
    } // setupUi

    void retranslateUi(QDialog *bilet)
    {
        bilet->setWindowTitle(QCoreApplication::translate("bilet", "Dialog", nullptr));
        groupBox->setTitle(QCoreApplication::translate("bilet", "Bilet Alma", nullptr));
        label->setText(QCoreApplication::translate("bilet", "Sefer Se\303\247", nullptr));
        label_2->setText(QCoreApplication::translate("bilet", "Koltuk No", nullptr));
        label_3->setText(QCoreApplication::translate("bilet", "\303\234cret", nullptr));
        label_4->setText(QCoreApplication::translate("bilet", "PNR kodu", nullptr));
        label_5->setText(QCoreApplication::translate("bilet", "Bilet Durumu", nullptr));
    } // retranslateUi

};

namespace Ui {
    class bilet: public Ui_bilet {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BILET_H
