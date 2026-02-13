#ifndef YOLCUDIALOG_H
#define YOLCUDIALOG_H

#include <QDialog>
#include "ui_yolcu.h"

class YolcuDialog : public QDialog
{
    Q_OBJECT

public:
    explicit YolcuDialog(QWidget *parent = nullptr);
    ~YolcuDialog();

    // Getter fonksiyonlar
    QString getAd() const;
    QString getSoyad() const;
    QString getTC() const;
    QString getTelefon() const;
    QString getEmail() const;
    QString getCinsiyet() const;

private slots:
    void onayla();  // Ekleme butonuna basılınca veritabanına kayıt

private:
    Ui::yolcu *ui;
};

#endif // YOLCUDIALOG_H
