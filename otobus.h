#ifndef OTOBUS_H
#define OTOBUS_H

#include <QString>

class Isletme;  // İleri bildirim

class Otobus {
public:
    // Enumlar
    enum Durum {
        GARAJDA,
        SEFERDE,
        BAKIMDA,
        ARIZALI
    };

    enum Tur {
        SEHIRLERARASI,
        SEHIRICI,
        TURIZM,
        PERSONEL
    };

    // Özellikler
    QString plaka;
    QString marka;
    QString model;
    int kapasite;
    Durum durum;
    Tur tur;

    // Yapıcı fonksiyon
    Otobus(QString p, QString m, QString mo, int k, Tur t, Isletme* isletme = nullptr);

    // Getter ve Setter
    Isletme* getIsletme() const;
    void setIsletme(Isletme* yeniIsletme);

private:
    Isletme* isletme;  // Otobüs'ün bağlı olduğu işletme
};

#endif // OTOBUS_H
