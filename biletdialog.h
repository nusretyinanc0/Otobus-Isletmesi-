#ifndef BILETDIALOG_H
#define BILETDIALOG_H

#include <QDialog>
#include "ui_bilet.h"  // Designer dosyası

class BiletDialog : public QDialog {
    Q_OBJECT

public:
    explicit BiletDialog(QWidget *parent = nullptr);
    ~BiletDialog();

    // getter fonksiyonlar
    QString getSefer() const;
    int getKoltukNo() const;
    double getUcret() const;
    QString getPNR() const;

private:
    Ui::bilet *ui;


};

#endif // BILETDIALOG_H
