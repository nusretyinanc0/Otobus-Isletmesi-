#include "sefer.h"
#include "otobus.h"
#include "isletme.h"
#include "bilet.h"

Sefer::Sefer(QString seferKodu,
             QString kalkisNoktasi,
             QString varisNoktasi,
             QDateTime kalkisZamani,
             QDateTime varisZamani,
             QStringList guzergah,
             SeferDurumu durum,
             Otobus* otobus,
             Isletme* isletme)
    : seferKodu(seferKodu),
    kalkisNoktasi(kalkisNoktasi),
    varisNoktasi(varisNoktasi),
    kalkisZamani(kalkisZamani),
    varisZamani(varisZamani),
    guzergah(guzergah),
    durum(durum),
    otobus(otobus),
    isletme(isletme) {}

// Varsayılan constructor
Sefer::Sefer()
    : seferKodu(""),
    kalkisNoktasi(""),
    varisNoktasi(""),
    kalkisZamani(QDateTime()),
    varisZamani(QDateTime()),
    guzergah(QStringList()),
    durum(SeferDurumu::Aktif),
    otobus(nullptr),
    isletme(nullptr) {}

void Sefer::biletEkle(Bilet* bilet) {
    biletler.append(bilet);
}

QVector<Bilet*> Sefer::getBiletler() const {
    return biletler;
}

// Tüm seferleri veritabanından getir
QVector<Sefer> Sefer::tumSeferleriGetir()
{
    QVector<Sefer> seferler;
    QSqlDatabase db = QSqlDatabase::database();

    if (!db.isOpen()) {
        qDebug() << "Veritabanı bağlantısı yok!";
        return seferler;
    }

    QSqlQuery query("SELECT * FROM seferler ORDER BY kalkisZamani");

    while (query.next()) {
        Sefer sefer;
        sefer.seferKodu = query.value("seferKodu").toString();
        sefer.kalkisNoktasi = query.value("kalkisNoktasi").toString();
        sefer.varisNoktasi = query.value("varisNoktasi").toString();
        sefer.kalkisZamani = QDateTime::fromString(query.value("kalkisZamani").toString(), "yyyy-MM-dd hh:mm:ss");
        sefer.varisZamani = QDateTime::fromString(query.value("varisZamani").toString(), "yyyy-MM-dd hh:mm:ss");

        // Güzergahı string'den QStringList'e çevir
        QString guzergahStr = query.value("guzergah").toString();
        if (!guzergahStr.isEmpty()) {
            sefer.guzergah = guzergahStr.split(", ", Qt::SkipEmptyParts);
        }

        // Durumu string'den enum'a çevir
        sefer.durum = stringToDurum(query.value("durum").toString());

        seferler.append(sefer);
    }

    return seferler;
}

// Belirli bir seferi getir
Sefer Sefer::seferGetir(const QString &seferKodu)
{
    Sefer sefer;
    QSqlDatabase db = QSqlDatabase::database();

    if (!db.isOpen()) {
        qDebug() << "Veritabanı bağlantısı yok!";
        return sefer;
    }

    QSqlQuery query;
    query.prepare("SELECT * FROM seferler WHERE seferKodu = ?");
    query.addBindValue(seferKodu);

    if (query.exec() && query.next()) {
        sefer.seferKodu = query.value("seferKodu").toString();
        sefer.kalkisNoktasi = query.value("kalkisNoktasi").toString();
        sefer.varisNoktasi = query.value("varisNoktasi").toString();
        sefer.kalkisZamani = QDateTime::fromString(query.value("kalkisZamani").toString(), "yyyy-MM-dd hh:mm:ss");
        sefer.varisZamani = QDateTime::fromString(query.value("varisZamani").toString(), "yyyy-MM-dd hh:mm:ss");

        // Güzergahı string'den QStringList'e çevir
        QString guzergahStr = query.value("guzergah").toString();
        if (!guzergahStr.isEmpty()) {
            sefer.guzergah = guzergahStr.split(", ", Qt::SkipEmptyParts);
        }

        // Durumu string'den enum'a çevir
        sefer.durum = stringToDurum(query.value("durum").toString());
    }

    return sefer;
}

// Sefer sil
bool Sefer::seferSil(const QString &seferKodu)
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }

    QSqlQuery query;
    query.prepare("DELETE FROM seferler WHERE seferKodu = ?");
    query.addBindValue(seferKodu);

    if (!query.exec()) {
        qDebug() << "Sefer silinemedi:" << query.lastError().text();
        return false;
    }

    return true;
}

// Sefer güncelle
bool Sefer::guncelle()
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }

    QSqlQuery query;
    query.prepare("UPDATE seferler SET kalkisNoktasi = ?, varisNoktasi = ?, "
                  "kalkisZamani = ?, varisZamani = ?, guzergah = ?, durum = ? "
                  "WHERE seferKodu = ?");

    query.addBindValue(kalkisNoktasi);
    query.addBindValue(varisNoktasi);
    query.addBindValue(kalkisZamani.toString("yyyy-MM-dd hh:mm:ss"));
    query.addBindValue(varisZamani.toString("yyyy-MM-dd hh:mm:ss"));
    query.addBindValue(guzergah.join(", "));
    query.addBindValue(durumToString(durum));
    query.addBindValue(seferKodu);

    if (!query.exec()) {
        qDebug() << "Sefer güncellenemedi:" << query.lastError().text();
        return false;
    }

    return true;
}

// Enum'u string'e çevir
QString Sefer::durumToString(SeferDurumu durum)
{
    switch(durum) {
    case SeferDurumu::Aktif: return "Aktif";
    case SeferDurumu::Iptal: return "İptal";
    case SeferDurumu::Tamamlandi: return "Tamamlandı";
    default: return "Aktif";
    }
}

// String'i enum'a çevir
SeferDurumu Sefer::stringToDurum(const QString &durumStr)
{
    if (durumStr == "Aktif") return SeferDurumu::Aktif;
    if (durumStr == "İptal") return SeferDurumu::Iptal;
    if (durumStr == "Tamamlandı") return SeferDurumu::Tamamlandi;
    return SeferDurumu::Aktif; // Varsayılan
}
