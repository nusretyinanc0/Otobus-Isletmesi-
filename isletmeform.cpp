#include "isletmeform.h"
#include "ui_isletmeform.h"
#include <QMessageBox>
#include "veritabani.h"  // Veritabanı bağlantısı için eklendi

isletmeform::isletmeform(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::isletmeform)
{
    ui->setupUi(this);
}

isletmeform::~isletmeform()
{
    delete ui;
}

void isletmeform::on_buttonBox_accepted()
{
    // Form verilerini al
    QString ad = ui->lineEditAd->text().trimmed();
    QString adres = ui->lineEditAdres->text().trimmed();
    QString vergino = ui->lineEditVergi->text().trimmed();
    QString telefon = ui->lineEditTel->text().trimmed();
    QString email = ui->lineEditEmail->text().trimmed();

    // Zorunlu alanları kontrol et
    if (ad.isEmpty()) {
        QMessageBox::warning(this, "Uyarı", "İşletme adı boş bırakılamaz!");
        ui->lineEditAd->setFocus();
        return;
    }

    if (adres.isEmpty()) {
        QMessageBox::warning(this, "Uyarı", "Adres boş bırakılamaz!");
        ui->lineEditAdres->setFocus();
        return;
    }

    // İşletme nesnesini oluştur (mevcut kodunuz korundu)
    Isletme yeniIsletme(ad, adres, vergino, telefon, email);

    // Veritabanına kaydet
    Veritabani& db = Veritabani::getInstance();
    if (db.isletmeEkle(ad, adres, vergino, telefon, email)) {
        // Başarılı kayıt
        QString bilgi = "İşletme başarıyla kaydedildi!\n\n"
                        "İşletme Adı: " + yeniIsletme.getAd() + "\n"
                        + "Adres: " + yeniIsletme.getAdres() + "\n"
                        + "Vergi No: " + yeniIsletme.getVergino() + "\n"
                        + "Telefon: " + yeniIsletme.getTelefon() + "\n"
                        + "E-posta: " + yeniIsletme.getEmail();

        QMessageBox::information(this, "Başarılı", bilgi);

        // Formu temizle
        ui->lineEditAd->clear();
        ui->lineEditAdres->clear();
        ui->lineEditVergi->clear();
        ui->lineEditTel->clear();
        ui->lineEditEmail->clear();

        // Formu kapat
        this->accept();
    } else {
        // Hata durumu
        QMessageBox::critical(this, "Hata",
                              "İşletme kaydedilirken bir hata oluştu!\n"
                              "Bu işletme adı zaten mevcut olabilir.");
    }
}

void isletmeform::on_buttonBox_rejected()
{
    this->close();  // Cancel'a basıldığında form kapanır
}
