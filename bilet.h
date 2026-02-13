#ifndef BILET_H
#define BILET_H

#include <QString>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QList>
#include "yolcu.h"

class Sefer; // İleri bildirim

enum class BiletDurumuEnum {
    REZERVE,
    SATILDI,
    IPTAL,
    KULLANILDI,
    KULLANILMADI
};

class bilet {
public:
    QString biletNo;
    QString pnrKodu;
    int koltukNo;
    double ucret;
    BiletDurumuEnum durum;
    yolcu* yolcuPtr;
    Sefer* seferPtr;  // 💥 Sefer bağlantısı eklendi

    // Constructors
    bilet(const QString& biletNo, const QString& pnrKodu, int koltukNo,
          double ucret, BiletDurumuEnum durum, yolcu* yolcuPtr, Sefer* seferPtr);
    ~bilet();

    // Database operations - static methods
    static bool createBiletTable();
    bool saveToDatabase();
    bool updateInDatabase();
    bool deleteFromDatabase();
    static bilet* getBiletByNo(const QString &biletNo);
    static bilet* getBiletByPNR(const QString &pnrKodu);
    static QList<bilet*> getAllBiletler();
    static QList<bilet*> getBiletlerByYolcu(const QString &yolcuId);
    static QList<bilet*> getBiletlerBySefer(const QString &seferKodu);
    static bool biletExists(const QString &biletNo);
    static bool pnrExists(const QString &pnrKodu);

    // Utility methods
    QString toString() const;
    bool isValid() const;
    static QString durumToString(BiletDurumuEnum durum);
    static BiletDurumuEnum stringToDurum(const QString &durumStr);

private:
    // Helper methods for database operations
    QString getYolcuId() const;
    QString getSeferKodu() const;
};

#endif // BILET_H
