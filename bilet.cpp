#include "bilet.h"
#include "sefer.h"

bilet::bilet(const QString& biletNo, const QString& pnrKodu, int koltukNo,
             double ucret, BiletDurumuEnum durum, yolcu* yolcuPtr, Sefer* seferPtr)
    : biletNo(biletNo),
    pnrKodu(pnrKodu),
    koltukNo(koltukNo),
    ucret(ucret),
    durum(durum),
    yolcuPtr(yolcuPtr),
    seferPtr(seferPtr) {}

bilet::~bilet() {
    // yolcuPtr ve seferPtr burada silinmez, dışarıdan yönetilir.
}

// Bilet tablosunu oluştur
bool bilet::createBiletTable()
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qDebug() << "Veritabanı bağlantısı yok!";
        return false;
    }

    QSqlQuery query;
    QString createTableQuery = R"(
        CREATE TABLE IF NOT EXISTS biletler (
            biletNo TEXT PRIMARY KEY,
            pnrKodu TEXT UNIQUE NOT NULL,
            koltukNo INTEGER NOT NULL,
            ucret REAL NOT NULL,
            durum TEXT NOT NULL,
            yolcuId TEXT,
            seferKodu TEXT,
            FOREIGN KEY (yolcuId) REFERENCES yolcular(yolcuId),
            FOREIGN KEY (seferKodu) REFERENCES seferler(seferKodu)
        )
    )";

    if (!query.exec(createTableQuery)) {
        qDebug() << "Bilet tablosu oluşturulamadı:" << query.lastError().text();
        return false;
    }

    return true;
}

// Bileti veritabanına kaydet
bool bilet::saveToDatabase()
{
    if (biletExists(biletNo)) {
        qDebug() << "Bu bilet numarası zaten mevcut:" << biletNo;
        return false;
    }

    if (pnrExists(pnrKodu)) {
        qDebug() << "Bu PNR kodu zaten mevcut:" << pnrKodu;
        return false;
    }

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qDebug() << "Veritabanı bağlantısı yok!";
        return false;
    }

    QSqlQuery query;
    query.prepare("INSERT INTO biletler (biletNo, pnrKodu, koltukNo, ucret, durum, yolcuId, seferKodu) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?)");

    query.addBindValue(biletNo);
    query.addBindValue(pnrKodu);
    query.addBindValue(koltukNo);
    query.addBindValue(ucret);
    query.addBindValue(durumToString(durum));
    query.addBindValue(getYolcuId());
    query.addBindValue(getSeferKodu());

    if (!query.exec()) {
        qDebug() << "Bilet kaydedilemedi:" << query.lastError().text();
        return false;
    }

    return true;
}

// Bileti veritabanında güncelle
bool bilet::updateInDatabase()
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qDebug() << "Veritabanı bağlantısı yok!";
        return false;
    }

    QSqlQuery query;
    query.prepare("UPDATE biletler SET pnrKodu = ?, koltukNo = ?, ucret = ?, "
                  "durum = ?, yolcuId = ?, seferKodu = ? WHERE biletNo = ?");

    query.addBindValue(pnrKodu);
    query.addBindValue(koltukNo);
    query.addBindValue(ucret);
    query.addBindValue(durumToString(durum));
    query.addBindValue(getYolcuId());
    query.addBindValue(getSeferKodu());
    query.addBindValue(biletNo);

    if (!query.exec()) {
        qDebug() << "Bilet güncellenemedi:" << query.lastError().text();
        return false;
    }

    return true;
}

// Bileti veritabanından sil
bool bilet::deleteFromDatabase()
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qDebug() << "Veritabanı bağlantısı yok!";
        return false;
    }

    QSqlQuery query;
    query.prepare("DELETE FROM biletler WHERE biletNo = ?");
    query.addBindValue(biletNo);

    if (!query.exec()) {
        qDebug() << "Bilet silinemedi:" << query.lastError().text();
        return false;
    }

    return true;
}

// Bilet numarasına göre bilet getir
bilet* bilet::getBiletByNo(const QString &biletNo)
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qDebug() << "Veritabanı bağlantısı yok!";
        return nullptr;
    }

    QSqlQuery query;
    query.prepare("SELECT * FROM biletler WHERE biletNo = ?");
    query.addBindValue(biletNo);

    if (query.exec() && query.next()) {
        // Not: yolcu ve sefer pointer'larını burada null bırakıyoruz
        // Gerekirse ayrı fonksiyonlarla yüklenebilir
        bilet* yeniBilet = new bilet(
            query.value("biletNo").toString(),
            query.value("pnrKodu").toString(),
            query.value("koltukNo").toInt(),
            query.value("ucret").toDouble(),
            stringToDurum(query.value("durum").toString()),
            nullptr, // yolcu pointer'ı
            nullptr  // sefer pointer'ı
            );

        return yeniBilet;
    }

    return nullptr;
}

// PNR koduna göre bilet getir
bilet* bilet::getBiletByPNR(const QString &pnrKodu)
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qDebug() << "Veritabanı bağlantısı yok!";
        return nullptr;
    }

    QSqlQuery query;
    query.prepare("SELECT * FROM biletler WHERE pnrKodu = ?");
    query.addBindValue(pnrKodu);

    if (query.exec() && query.next()) {
        bilet* yeniBilet = new bilet(
            query.value("biletNo").toString(),
            query.value("pnrKodu").toString(),
            query.value("koltukNo").toInt(),
            query.value("ucret").toDouble(),
            stringToDurum(query.value("durum").toString()),
            nullptr, // yolcu pointer'ı
            nullptr  // sefer pointer'ı
            );

        return yeniBilet;
    }

    return nullptr;
}

// Tüm biletleri getir
QList<bilet*> bilet::getAllBiletler()
{
    QList<bilet*> biletler;
    QSqlDatabase db = QSqlDatabase::database();

    if (!db.isOpen()) {
        qDebug() << "Veritabanı bağlantısı yok!";
        return biletler;
    }

    QSqlQuery query("SELECT * FROM biletler ORDER BY biletNo");

    while (query.next()) {
        bilet* yeniBilet = new bilet(
            query.value("biletNo").toString(),
            query.value("pnrKodu").toString(),
            query.value("koltukNo").toInt(),
            query.value("ucret").toDouble(),
            stringToDurum(query.value("durum").toString()),
            nullptr, // yolcu pointer'ı
            nullptr  // sefer pointer'ı
            );

        biletler.append(yeniBilet);
    }

    return biletler;
}

// Belirli bir yolcunun biletlerini getir
QList<bilet*> bilet::getBiletlerByYolcu(const QString &yolcuId)
{
    QList<bilet*> biletler;
    QSqlDatabase db = QSqlDatabase::database();

    if (!db.isOpen()) {
        qDebug() << "Veritabanı bağlantısı yok!";
        return biletler;
    }

    QSqlQuery query;
    query.prepare("SELECT * FROM biletler WHERE yolcuId = ? ORDER BY biletNo");
    query.addBindValue(yolcuId);

    if (query.exec()) {
        while (query.next()) {
            bilet* yeniBilet = new bilet(
                query.value("biletNo").toString(),
                query.value("pnrKodu").toString(),
                query.value("koltukNo").toInt(),
                query.value("ucret").toDouble(),
                stringToDurum(query.value("durum").toString()),
                nullptr, // yolcu pointer'ı
                nullptr  // sefer pointer'ı
                );

            biletler.append(yeniBilet);
        }
    }

    return biletler;
}

// Belirli bir seferin biletlerini getir
QList<bilet*> bilet::getBiletlerBySefer(const QString &seferKodu)
{
    QList<bilet*> biletler;
    QSqlDatabase db = QSqlDatabase::database();

    if (!db.isOpen()) {
        qDebug() << "Veritabanı bağlantısı yok!";
        return biletler;
    }

    QSqlQuery query;
    query.prepare("SELECT * FROM biletler WHERE seferKodu = ? ORDER BY koltukNo");
    query.addBindValue(seferKodu);

    if (query.exec()) {
        while (query.next()) {
            bilet* yeniBilet = new bilet(
                query.value("biletNo").toString(),
                query.value("pnrKodu").toString(),
                query.value("koltukNo").toInt(),
                query.value("ucret").toDouble(),
                stringToDurum(query.value("durum").toString()),
                nullptr, // yolcu pointer'ı
                nullptr  // sefer pointer'ı
                );

            biletler.append(yeniBilet);
        }
    }

    return biletler;
}

// Bilet numarası var mı kontrol et
bool bilet::biletExists(const QString &biletNo)
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }

    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM biletler WHERE biletNo = ?");
    query.addBindValue(biletNo);

    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }

    return false;
}

// PNR kodu var mı kontrol et
bool bilet::pnrExists(const QString &pnrKodu)
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }

    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM biletler WHERE pnrKodu = ?");
    query.addBindValue(pnrKodu);

    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }

    return false;
}

// Bileti string olarak döndür
QString bilet::toString() const
{
    return QString("Bilet No: %1, PNR: %2, Koltuk: %3, Ücret: %4, Durum: %5")
        .arg(biletNo)
        .arg(pnrKodu)
        .arg(koltukNo)
        .arg(ucret)
        .arg(durumToString(durum));
}

// Bilet geçerli mi kontrol et
bool bilet::isValid() const
{
    return !biletNo.isEmpty() && !pnrKodu.isEmpty() && koltukNo > 0 && ucret >= 0;
}

// Enum'u string'e çevir
QString bilet::durumToString(BiletDurumuEnum durum)
{
    switch(durum) {
    case BiletDurumuEnum::REZERVE: return "Rezerve";
    case BiletDurumuEnum::SATILDI: return "Satıldı";
    case BiletDurumuEnum::IPTAL: return "İptal";
    case BiletDurumuEnum::KULLANILDI: return "Kullanıldı";
    case BiletDurumuEnum::KULLANILMADI: return "Kullanılmadı";
    default: return "Rezerve";
    }
}

// String'i enum'a çevir
BiletDurumuEnum bilet::stringToDurum(const QString &durumStr)
{
    if (durumStr == "Rezerve") return BiletDurumuEnum::REZERVE;
    if (durumStr == "Satıldı") return BiletDurumuEnum::SATILDI;
    if (durumStr == "İptal") return BiletDurumuEnum::IPTAL;
    if (durumStr == "Kullanıldı") return BiletDurumuEnum::KULLANILDI;
    if (durumStr == "Kullanılmadı") return BiletDurumuEnum::KULLANILMADI;
    return BiletDurumuEnum::REZERVE; // Varsayılan
}

// Yolcu ID'sini getir (helper method)
QString bilet::getYolcuId() const
{
    if (yolcuPtr != nullptr) {
        // yolcu sınıfınızda ID field'ı varsa onu döndürün
        // Örnek: return yolcuPtr->yolcuId;
        return ""; // Şimdilik boş döndürüyorum
    }
    return "";
}

// Sefer kodunu getir (helper method)
QString bilet::getSeferKodu() const
{
    if (seferPtr != nullptr) {
        return seferPtr->seferKodu;
    }
    return "";
}
