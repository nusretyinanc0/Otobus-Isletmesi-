#ifndef YOLCU_H
#define YOLCU_H

#include <QDialog>
#include <QString>
#include <QVector>
#include "cinsiyetenum.h"


QT_BEGIN_NAMESPACE
namespace Ui { class yolcu; }
QT_END_NAMESPACE

class bilet;



class yolcu : public QDialog {
    Q_OBJECT

public:
    // Mevcut yapıcı
    yolcu(const QString& yolcuID, const QString& ad, const QString& soyad,
          const QString& tcKimlikNo, const QString& telefon, const QString& email,
          CinsiyetEnum cinsiyet);

    // Formdan gelen yapıcı
    explicit yolcu(QWidget *parent = nullptr);
    ~yolcu();

    void biletEkle(bilet* b);
    QVector<bilet*> getBiletler() const;

private slots:
    void veriKaydet();

private:
    Ui::yolcu *ui;

    QString yolcuID;
    QString ad;
    QString soyad;
    QString tcKimlikNo;
    QString telefon;
    QString email;
    CinsiyetEnum cinsiyet;
    QVector<bilet*> biletler;
};

#endif // YOLCU_H
