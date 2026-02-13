#ifndef SEFER_H
#define SEFER_H

#include <QString>
#include <QDateTime>
#include <QStringList>
#include <QVector>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include "seferdurumu.h"

class Otobus;
class Isletme;
class Bilet;

class Sefer {
public:
    QString seferKodu;
    QString kalkisNoktasi;
    QString varisNoktasi;
    QDateTime kalkisZamani;
    QDateTime varisZamani;
    QStringList guzergah;
    SeferDurumu durum;

    // Yeni ilişkili sınıflar
    Otobus* otobus;
    Isletme* isletme;
    QVector<Bilet*> biletler;

    // Yapıcı fonksiyon
    Sefer(QString seferKodu,
          QString kalkisNoktasi,
          QString varisNoktasi,
          QDateTime kalkisZamani,
          QDateTime varisZamani,
          QStringList guzergah,
          SeferDurumu durum,
          Otobus* otobus = nullptr,
          Isletme* isletme = nullptr);

    // Varsayılan constructor (SQLite için gerekli)
    Sefer();

    // Fonksiyonlar
    void biletEkle(Bilet* bilet);
    QVector<Bilet*> getBiletler() const;

    // SQLite veritabanı fonksiyonları
    static QVector<Sefer> tumSeferleriGetir();
    static Sefer seferGetir(const QString &seferKodu);
    static bool seferSil(const QString &seferKodu);
    bool guncelle();

    // Enum'u string'e çevirme yardımcı fonksiyonu
    static QString durumToString(SeferDurumu durum);
    static SeferDurumu stringToDurum(const QString &durumStr);
};

#endif // SEFER_H
