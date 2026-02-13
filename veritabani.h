#ifndef VERITABANI_H
#define VERITABANI_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QString>
#include "cinsiyetenum.h"

class Veritabani {
public:
    static Veritabani& getInstance();  // Singleton erişim
    bool baglantiAc();                 // Veritabanı bağlantısını açar
    void baglantiKapat();             // Veritabanı bağlantısını kapatır

    // Tablo oluşturma fonksiyonları
    bool tumTablolariOlustur();       // Tüm tabloları tek seferde oluşturur
    bool yolcuTablosuOlustur();       // Yolcu tablosunu oluşturur
    bool isletmeTablosuOlustur();     // İşletme tablosu
    bool otobusTablosuOlustur();      // Otobüs tablosu
    bool seferTablosuOlustur();       // Sefer tablosu
    bool biletTablosuOlustur();       // Bilet tablosu (YENİ)

    // Veri ekleme fonksiyonları
    bool yolcuEkle(const QString& id,   // Yeni yolcu ekler
                   const QString& ad,
                   const QString& soyad,
                   const QString& tc,
                   const QString& telefon,
                   const QString& email,
                   CinsiyetEnum cinsiyet);

    bool isletmeEkle(const QString& ad,
                     const QString& adres,
                     const QString& veriNo,
                     const QString& telefon,
                     const QString& email);

    bool otobusEkle(const QString& plaka,
                    const QString& marka,
                    const QString& model,
                    int kapasite,
                    const QString& durum);

    bool seferEkle(const QString& seferKodu,
                   const QString& kalkisNoktasi,
                   const QString& varisNoktasi,
                   const QString& kalkisZamani,
                   const QString& varisZamani,
                   const QString& guzergah,
                   const QString& durum,
                   const QString& otobusPlaka);

private:
    Veritabani();                     // Singleton: dışarıdan oluşturulamaz
    QSqlDatabase db;

    // Kopyalama ve atama işlemleri engelleniyor
    Veritabani(const Veritabani&) = delete;
    Veritabani& operator=(const Veritabani&) = delete;
};

#endif // VERITABANI_H
