#ifndef ISLETME_H
#define ISLETME_H

#include <QString>
#include <QVector>

class Otobus;  // İleri bildirim
class Sefer;

class Isletme
{
public:
    // Constructor
    Isletme(const QString& ad, const QString& adres, const QString& vergino,
            const QString& telefon, const QString& email);

    // Getter fonksiyonlar
    QString getAd() const;
    QString getAdres() const;
    QString getVergino() const;
    QString getTelefon() const;
    QString getEmail() const;

    // ✅ ID getter/setter
    QString getId() const;
    void setId(const QString& yeniId);

    // Listeye erişim
    QVector<Otobus*> getOtobusler() const;
    QVector<Sefer*> getSeferler() const;

    // Ekleme fonksiyonları
    void otobusEkle(Otobus* otobus);
    void seferEkle(Sefer* sefer);

private:
    QString id;              // ✅ Yeni: işletme ID'si
    QString ad;
    QString adres;
    QString vergino;
    QString telefon;
    QString email;

    QVector<Otobus*> otobusler;
    QVector<Sefer*> seferler;
};

#endif // ISLETME_H
