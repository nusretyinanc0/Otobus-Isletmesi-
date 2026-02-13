#include "otobus.h"
#include "isletme.h"

Otobus::Otobus(QString p, QString m, QString mo, int k, Tur t, Isletme* isletme)
    : plaka(p), marka(m), model(mo), kapasite(k), tur(t), durum(GARAJDA), isletme(isletme)
{
}

Isletme* Otobus::getIsletme() const {
    return isletme;
}

void Otobus::setIsletme(Isletme* yeniIsletme) {
    isletme = yeniIsletme;
}
