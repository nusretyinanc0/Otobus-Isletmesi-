#include "biletdialog.h"

BiletDialog::BiletDialog(QWidget *parent)
    : QDialog(parent),
    ui(new Ui::bilet)
{
    ui->setupUi(this);

    // Örnek: sefer listesi dolduruluyor
    ui->comboSefer->addItem("Sefer 1");
    ui->comboSefer->addItem("Sefer 2");
}

BiletDialog::~BiletDialog() {
    delete ui;
}

QString BiletDialog::getSefer() const {
    return ui->comboSefer->currentText();
}

int BiletDialog::getKoltukNo() const {
    return ui->spinKoltukNo->value();
}

double BiletDialog::getUcret() const {
    return ui->spinUcret->value();
}

QString BiletDialog::getPNR() const {
    return ui->linePNR->text();
}
