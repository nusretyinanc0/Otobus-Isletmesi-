#include "seferform.h"
#include "ui_seferform.h"
#include <QString>
#include <QStringList>
#include <QDateTime>
#include <QMessageBox> // ✅ Validation için eklendi
#include "sefer.h"
#include "seferdurumu.h"

// ✅ Kurucu
seferform::seferform(QWidget *parent)
    : QDialog(parent),
    ui(new Ui::seferform)
{
    ui->setupUi(this);

    // SQLite veritabanını ayarla
    setupDatabase();

    // ✅ ComboBox'a durum seçeneklerini ekle
    ui->comboBoxDurum->addItem("Aktif");
    ui->comboBoxDurum->addItem("İptal");
    ui->comboBoxDurum->addItem("Tamamlandı");
    // ✅ Varsayılan olarak "Aktif" seçili olsun
    ui->comboBoxDurum->setCurrentText("Aktif");
    // ✅ DateTime widget'lara varsayılan tarih/saat ayarla
    QDateTime simdi = QDateTime::currentDateTime();
    ui->dateTimeEditKalkisZamani->setDateTime(simdi);
    ui->dateTimeEditVarisZamani->setDateTime(simdi.addSecs(2 * 3600)); // 2 saat sonra
}

// ✅ Yıkıcı
seferform::~seferform()
{
    delete ui;
}

// SQLite veritabanı kurulumu
void seferform::setupDatabase()
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qDebug() << "Veritabanı bağlantısı yok! Ana uygulamada veritabanı bağlantısını kontrol edin.";
        return;
    }

    // Sefer tablosunu oluştur (eğer yoksa)
    QSqlQuery query;
    QString createTable =
        "CREATE TABLE IF NOT EXISTS seferler ("
        "seferKodu TEXT PRIMARY KEY, "
        "kalkisNoktasi TEXT NOT NULL, "
        "varisNoktasi TEXT NOT NULL, "
        "kalkisZamani TEXT NOT NULL, "
        "varisZamani TEXT NOT NULL, "
        "guzergah TEXT, "
        "durum TEXT NOT NULL, "
        "olusturulmaTarihi DATETIME DEFAULT CURRENT_TIMESTAMP"
        ")";

    if (!query.exec(createTable)) {
        qDebug() << "Sefer tablosu oluşturulamadı:" << query.lastError().text();
    } else {
        qDebug() << "Sefer tablosu hazır.";
    }
}

// Sefer kodunun var olup olmadığını kontrol et
bool seferform::seferVarMi(const QString &seferKodu)
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM seferler WHERE seferKodu = ?");
    query.addBindValue(seferKodu);

    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    return false;
}

// Seferi veritabanına kaydet
bool seferform::seferKaydet(const Sefer &sefer)
{
    QSqlQuery query;
    query.prepare("INSERT INTO seferler (seferKodu, kalkisNoktasi, varisNoktasi, "
                  "kalkisZamani, varisZamani, guzergah, durum) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?)");

    query.addBindValue(sefer.seferKodu);
    query.addBindValue(sefer.kalkisNoktasi);
    query.addBindValue(sefer.varisNoktasi);
    query.addBindValue(sefer.kalkisZamani.toString("yyyy-MM-dd hh:mm:ss"));
    query.addBindValue(sefer.varisZamani.toString("yyyy-MM-dd hh:mm:ss"));
    query.addBindValue(sefer.guzergah.join(", ")); // QStringList'i string'e çevir

    // Enum'u string'e çevir
    QString durumText;
    switch(sefer.durum) {
    case SeferDurumu::Aktif: durumText = "Aktif"; break;
    case SeferDurumu::Iptal: durumText = "İptal"; break;
    case SeferDurumu::Tamamlandi: durumText = "Tamamlandı"; break;
    default: durumText = "Aktif"; break;
    }
    query.addBindValue(durumText);

    if (!query.exec()) {
        qDebug() << "Sefer kaydedilemedi:" << query.lastError().text();
        return false;
    }

    qDebug() << "Sefer başarıyla kaydedildi:" << sefer.seferKodu;
    return true;
}

// ✅ Buton tıklama slotu - Validation eklendi + SQLite desteği
void seferform::on_pushButtonEkle_clicked()
{
    // LineEdit'lerden kullanıcı girdilerini al
    QString seferKodu = ui->lineEditSeferKodu->text().trimmed();
    QString kalkisNoktasi = ui->lineEditKalkisNoktasi->text().trimmed();
    QString varisNoktasi = ui->lineEditVarisNoktasi->text().trimmed();
    QDateTime kalkisZamani = ui->dateTimeEditKalkisZamani->dateTime();
    QDateTime varisZamani = ui->dateTimeEditVarisZamani->dateTime();

    // ✅ Zorunlu alan kontrolü
    if (seferKodu.isEmpty()) {
        QMessageBox::warning(this, "Uyarı", "Sefer kodu boş bırakılamaz!");
        ui->lineEditSeferKodu->setFocus();
        return;
    }
    if (kalkisNoktasi.isEmpty()) {
        QMessageBox::warning(this, "Uyarı", "Kalkış noktası boş bırakılamaz!");
        ui->lineEditKalkisNoktasi->setFocus();
        return;
    }
    if (varisNoktasi.isEmpty()) {
        QMessageBox::warning(this, "Uyarı", "Varış noktası boş bırakılamaz!");
        ui->lineEditVarisNoktasi->setFocus();
        return;
    }

    // ✅ Sefer kodu benzersizlik kontrolü
    if (seferVarMi(seferKodu)) {
        QMessageBox::warning(this, "Uyarı", "Bu sefer kodu zaten kullanılıyor! Lütfen farklı bir kod giriniz.");
        ui->lineEditSeferKodu->setFocus();
        return;
    }

    // ✅ Tarih kontrolü - Varış kalkıştan önce olamaz
    if (varisZamani <= kalkisZamani) {
        QMessageBox::warning(this, "Uyarı", "Varış zamanı kalkış zamanından sonra olmalıdır!");
        ui->dateTimeEditVarisZamani->setFocus();
        return;
    }

    // ✅ Kalkış zamanı geçmişte olamaz (opsiyonel)
    QDateTime simdi = QDateTime::currentDateTime();
    if (kalkisZamani < simdi) {
        int ret = QMessageBox::question(this, "Uyarı",
                                        "Kalkış zamanı geçmişte! Devam etmek istiyor musunuz?",
                                        QMessageBox::Yes | QMessageBox::No);
        if (ret == QMessageBox::No) {
            ui->dateTimeEditKalkisZamani->setFocus();
            return;
        }
    }

    // Güzergah bilgisini al ve virgülle ayır
    QString guzergahText = ui->lineEditGuzergah->text().trimmed();
    QStringList guzergahList;
    if (!guzergahText.isEmpty()) {
        guzergahList = guzergahText.split(",", Qt::SkipEmptyParts);
        // Boşlukları temizle
        for (int i = 0; i < guzergahList.size(); ++i) {
            guzergahList[i] = guzergahList[i].trimmed();
        }
    }

    // Durumu enum'a çevir
    QString durumText = ui->comboBoxDurum->currentText();
    SeferDurumu durum = SeferDurumu::Aktif; // Varsayılan
    if (durumText == "Aktif") {
        durum = SeferDurumu::Aktif;
    } else if (durumText == "İptal") {
        durum = SeferDurumu::Iptal;
    } else if (durumText == "Tamamlandı") {
        durum = SeferDurumu::Tamamlandi;
    }

    // Yeni sefer nesnesi oluştur
    Sefer yeniSefer(seferKodu, kalkisNoktasi, varisNoktasi, kalkisZamani, varisZamani, guzergahList, durum);

    // ✅ Veritabanına kaydet
    if (!seferKaydet(yeniSefer)) {
        QMessageBox::critical(this, "Hata", "Sefer veritabanına kaydedilemedi!");
        return;
    }

    // ✅ Başarı mesajı
    QMessageBox::information(this, "Başarılı", "Sefer başarıyla eklendi ve veritabanına kaydedildi!");

    // ✅ Sefer eklendi sinyalini yay
    emit seferEklendi(yeniSefer);

    // ✅ Formu kabul et ve kapat
    this->accept();
}
