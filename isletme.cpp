#include "isletme.h"
#include "otobus.h"
#include "sefer.h"

Isletme::Isletme(const QString& ad, const QString& adres, const QString& vergino,
                 const QString& telefon, const QString& email)
    : ad(ad), adres(adres), vergino(vergino), telefon(telefon), email(email) {}

QString Isletme::getAd() const {
    return ad;
}

QString Isletme::getAdres() const {
    return adres;
}

QString Isletme::getVergino() const {
    return vergino;
}

QString Isletme::getTelefon() const {
    return telefon;
}

QString Isletme::getEmail() const {
    return email;
}

QVector<Otobus*> Isletme::getOtobusler() const {
    return otobusler;
}

QVector<Sefer*> Isletme::getSeferler() const {
    return seferler;
}

void Isletme::otobusEkle(Otobus* otobus) {
    otobusler.append(otobus);
}

void Isletme::seferEkle(Sefer* sefer) {
    seferler.append(sefer);
}

// ✅ Yeni eklenen getId fonksiyonu
QString Isletme::getId() const {
    return id;
}

// ✅ Yeni eklenen setId fonksiyonu
void Isletme::setId(const QString& yeniId) {
    id = yeniId;
}
