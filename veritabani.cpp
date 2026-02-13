#include "veritabani.h"

// Singleton instance
Veritabani& Veritabani::getInstance() {
    static Veritabani instance;
    return instance;
}

// Constructor
Veritabani::Veritabani() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("veritabani.db");  // DB dosyası proje dizininde oluşur
}

// Veritabanı bağlantısını aç
bool Veritabani::baglantiAc() {
    if (!db.isOpen()) {
        if (!db.open()) {
            qDebug() << "Veritabanı açma hatası:" << db.lastError().text();
            return false;
        } else {
            qDebug() << "Veritabanı bağlantısı açıldı.";
        }
    } else {
        qDebug() << "Veritabanı zaten açık.";
    }
    return true;
}

// Veritabanı bağlantısını kapat
void Veritabani::baglantiKapat() {
    if (db.isOpen()) {
        db.close();
        qDebug() << "Veritabanı bağlantısı kapatıldı.";
    } else {
        qDebug() << "Veritabanı zaten kapalı.";
    }
}

// Yolcu tablosunu oluştur
bool Veritabani::yolcuTablosuOlustur() {
    QSqlQuery query;
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS Yolcu (
            id TEXT PRIMARY KEY,
            ad TEXT,
            soyad TEXT,
            tc TEXT,
            telefon TEXT,
            email TEXT,
            cinsiyet TEXT
        )
    )";
    if (!query.exec(sql)) {
        qDebug() << "Yolcu tablosu oluşturulamadı:" << query.lastError().text();
        return false;
    }
    qDebug() << "Yolcu tablosu başarıyla oluşturuldu (veya zaten vardı).";
    return true;
}

// Yolcu ekleme fonksiyonu
bool Veritabani::yolcuEkle(const QString& id, const QString& ad, const QString& soyad,
                           const QString& tc, const QString& telefon, const QString& email,
                           CinsiyetEnum cinsiyet) {
    if (!db.isOpen()) {
        qDebug() << "Veritabanı açık değil. Eklenemedi.";
        return false;
    }
    QSqlQuery query;
    query.prepare(R"(
        INSERT INTO Yolcu (id, ad, soyad, tc, telefon, email, cinsiyet)
        VALUES (?, ?, ?, ?, ?, ?, ?)
    )");
    query.addBindValue(id);
    query.addBindValue(ad);
    query.addBindValue(soyad);
    query.addBindValue(tc);
    query.addBindValue(telefon);
    query.addBindValue(email);
    QString cinsiyetStr;
    switch (cinsiyet) {
    case CinsiyetEnum::ERKEK: cinsiyetStr = "ERKEK"; break;
    case CinsiyetEnum::KADIN: cinsiyetStr = "KADIN"; break;
    default: cinsiyetStr = "BELİRTİLMEMİŞ"; break;
    }
    query.addBindValue(cinsiyetStr);
    if (!query.exec()) {
        qDebug() << "Yolcu eklenemedi:" << query.lastError().text();
        return false;
    }
    qDebug() << "Yolcu başarıyla eklendi:" << id;
    return true;
}

// ======= YENİ EKLENEN FONKSİYONLAR =======

// Tüm tabloları oluştur
bool Veritabani::tumTablolariOlustur() {
    return isletmeTablosuOlustur() &&
           otobusTablosuOlustur() &&
           seferTablosuOlustur() &&
           yolcuTablosuOlustur() &&
           biletTablosuOlustur();  // Bilet tablosu eklendi
}

// İşletme tablosunu oluştur
bool Veritabani::isletmeTablosuOlustur() {
    QSqlQuery query;
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS Isletme (
            ad TEXT PRIMARY KEY,
            adres TEXT,
            veriNo TEXT,
            telefon TEXT,
            email TEXT
        )
    )";
    if (!query.exec(sql)) {
        qDebug() << "İşletme tablosu oluşturulamadı:" << query.lastError().text();
        return false;
    }
    qDebug() << "İşletme tablosu başarıyla oluşturuldu (veya zaten vardı).";
    return true;
}

// Otobüs tablosunu oluştur
bool Veritabani::otobusTablosuOlustur() {
    QSqlQuery query;
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS Otobus (
            plaka TEXT PRIMARY KEY,
            marka TEXT,
            model TEXT,
            kapasite INTEGER,
            durum TEXT
        )
    )";
    if (!query.exec(sql)) {
        qDebug() << "Otobüs tablosu oluşturulamadı:" << query.lastError().text();
        return false;
    }
    qDebug() << "Otobüs tablosu başarıyla oluşturuldu (veya zaten vardı).";
    return true;
}

// Sefer tablosunu oluştur
bool Veritabani::seferTablosuOlustur() {
    QSqlQuery query;
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS Sefer (
            seferKodu TEXT PRIMARY KEY,
            kalkisNoktasi TEXT,
            varisNoktasi TEXT,
            kalkisZamani TEXT,
            varisZamani TEXT,
            guzergah TEXT,
            durum TEXT,
            otobusPlaka TEXT,
            FOREIGN KEY (otobusPlaka) REFERENCES Otobus(plaka)
        )
    )";
    if (!query.exec(sql)) {
        qDebug() << "Sefer tablosu oluşturulamadı:" << query.lastError().text();
        return false;
    }
    qDebug() << "Sefer tablosu başarıyla oluşturuldu (veya zaten vardı).";
    return true;
}

// Bilet tablosunu oluştur (YENİ EKLENEN)
bool Veritabani::biletTablosuOlustur() {
    QSqlQuery query;
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS biletler (
            biletNo TEXT PRIMARY KEY,
            pnrKodu TEXT UNIQUE NOT NULL,
            koltukNo INTEGER NOT NULL,
            ucret REAL NOT NULL,
            durum TEXT NOT NULL,
            yolcuId TEXT,
            seferKodu TEXT,
            FOREIGN KEY (yolcuId) REFERENCES Yolcu(id),
            FOREIGN KEY (seferKodu) REFERENCES Sefer(seferKodu)
        )
    )";
    if (!query.exec(sql)) {
        qDebug() << "Bilet tablosu oluşturulamadı:" << query.lastError().text();
        return false;
    }
    qDebug() << "Bilet tablosu başarıyla oluşturuldu (veya zaten vardı).";
    return true;
}

// İşletme ekleme fonksiyonu
bool Veritabani::isletmeEkle(const QString& ad, const QString& adres, const QString& veriNo,
                             const QString& telefon, const QString& email) {
    if (!db.isOpen()) {
        qDebug() << "Veritabanı açık değil. İşletme eklenemedi.";
        return false;
    }
    QSqlQuery query;
    query.prepare(R"(
        INSERT INTO Isletme (ad, adres, veriNo, telefon, email)
        VALUES (?, ?, ?, ?, ?)
    )");
    query.addBindValue(ad);
    query.addBindValue(adres);
    query.addBindValue(veriNo);
    query.addBindValue(telefon);
    query.addBindValue(email);

    if (!query.exec()) {
        qDebug() << "İşletme eklenemedi:" << query.lastError().text();
        return false;
    }
    qDebug() << "İşletme başarıyla eklendi:" << ad;
    return true;
}

// Otobüs ekleme fonksiyonu
bool Veritabani::otobusEkle(const QString& plaka, const QString& marka, const QString& model,
                            int kapasite, const QString& durum) {
    if (!db.isOpen()) {
        qDebug() << "Veritabanı açık değil. Otobüs eklenemedi.";
        return false;
    }
    QSqlQuery query;
    query.prepare(R"(
        INSERT INTO Otobus (plaka, marka, model, kapasite, durum)
        VALUES (?, ?, ?, ?, ?)
    )");
    query.addBindValue(plaka);
    query.addBindValue(marka);
    query.addBindValue(model);
    query.addBindValue(kapasite);
    query.addBindValue(durum);

    if (!query.exec()) {
        qDebug() << "Otobüs eklenemedi:" << query.lastError().text();
        return false;
    }
    qDebug() << "Otobüs başarıyla eklendi:" << plaka;
    return true;
}

// Sefer ekleme fonksiyonu
bool Veritabani::seferEkle(const QString& seferKodu, const QString& kalkisNoktasi,
                           const QString& varisNoktasi, const QString& kalkisZamani,
                           const QString& varisZamani, const QString& guzergah,
                           const QString& durum, const QString& otobusPlaka) {
    if (!db.isOpen()) {
        qDebug() << "Veritabanı açık değil. Sefer eklenemedi.";
        return false;
    }
    QSqlQuery query;
    query.prepare(R"(
        INSERT INTO Sefer (seferKodu, kalkisNoktasi, varisNoktasi, kalkisZamani,
                          varisZamani, guzergah, durum, otobusPlaka)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?)
    )");
    query.addBindValue(seferKodu);
    query.addBindValue(kalkisNoktasi);
    query.addBindValue(varisNoktasi);
    query.addBindValue(kalkisZamani);
    query.addBindValue(varisZamani);
    query.addBindValue(guzergah);
    query.addBindValue(durum);
    query.addBindValue(otobusPlaka);

    if (!query.exec()) {
        qDebug() << "Sefer eklenemedi:" << query.lastError().text();
        return false;
    }
    qDebug() << "Sefer başarıyla eklendi:" << seferKodu;
    return true;
}
