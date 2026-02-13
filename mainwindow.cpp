#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "veritabani.h"
#include <QUuid>
#include "yolcudialog.h"
#include "cinsiyetenum.h"
#include <QMessageBox> // QMessageBox için gerekli
#include "otobusekleform.h" // ✅ Otobüs formu için dahil edildi
#include "isletmeform.h" // ✅ İşletme formu için dahil edildi
#include "seferform.h" // ✅ Sefer formu için dahil edildi
#include "biletdialog.h" // ✅ Bilet dialog için dahil edildi
#include <QDebug> // Debug mesajları için

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnYolcu_clicked()
{
    YolcuDialog yolcuDialog(this);
    if (yolcuDialog.exec() == QDialog::Accepted) {
        // Yolcu bilgilerini al
        QString ad = yolcuDialog.getAd();
        QString soyad = yolcuDialog.getSoyad();
        QString tc = yolcuDialog.getTC();
        QString telefon = yolcuDialog.getTelefon();
        QString email = yolcuDialog.getEmail();
        QString cinsiyetStr = yolcuDialog.getCinsiyet();

        // Cinsiyet string'ini enum'a çevir
        CinsiyetEnum cinsiyet;
        if (cinsiyetStr == "ERKEK") {
            cinsiyet = CinsiyetEnum::ERKEK;
        } else if (cinsiyetStr == "KADIN") {
            cinsiyet = CinsiyetEnum::KADIN;
        } else {
            cinsiyet = CinsiyetEnum::BELIRTILMEMIS;
        }

        // Benzersiz bir ID oluştur (örneğin UUID)
        QString id = QUuid::createUuid().toString(QUuid::WithoutBraces);

        // Veritabanına ekle
        bool basarili = Veritabani::getInstance().yolcuEkle(id, ad, soyad, tc, telefon, email, cinsiyet);

        if (basarili) {
            QMessageBox::information(this, "Yolcu Eklendi", ad + " " + soyad + " başarıyla veritabanına eklendi.");
        } else {
            QMessageBox::critical(this, "Hata", "Yolcu veritabanına eklenemedi!");
        }
    }
}

void MainWindow::on_btnIsletme_clicked()
{
    // ✅ İşletme formu oluştur ve göster
    qDebug() << "İşletme butonu tıklandı"; // Debug mesajı

    isletmeform isletmeDialog(this);

    // Modal olarak göster
    if (isletmeDialog.exec() == QDialog::Accepted) {
        qDebug() << "İşletme formu başarıyla tamamlandı";
    } else {
        qDebug() << "İşletme formu iptal edildi";
    }
}

void MainWindow::on_btnOtobus_clicked()
{
    // ✅ Otobüs Ekleme Formunu aç
    OtobusEkleForm form(this);
    form.exec();  // Modal olarak göster
}

void MainWindow::on_btnSefer_clicked()
{
    // ✅ Sefer formu oluştur ve göster
    qDebug() << "Sefer butonu tıklandı"; // Debug mesajı

    seferform seferDialog(this);

    // Sefer eklendi sinyalini bağla
    connect(&seferDialog, &seferform::seferEklendi,
            this, &MainWindow::seferEklendiSlot);

    // Modal olarak göster
    if (seferDialog.exec() == QDialog::Accepted) {
        qDebug() << "Sefer formu başarıyla tamamlandı";
    } else {
        qDebug() << "Sefer formu iptal edildi";
    }
}

void MainWindow::on_btnBilet_clicked()
{
    // ✅ Bilet dialog formu oluştur ve göster
    qDebug() << "Bilet butonu tıklandı"; // Debug mesajı

    BiletDialog biletDialog(this);

    // Modal olarak göster
    if (biletDialog.exec() == QDialog::Accepted) {
        qDebug() << "Bilet formu başarıyla tamamlandı";
        QMessageBox::information(this, "Bilet İşlemi", "Bilet işlemi başarıyla tamamlandı!");
    } else {
        qDebug() << "Bilet formu iptal edildi";
    }
}

void MainWindow::on_actionSeferEkle_triggered()
{
    // Bu fonksiyon on_btnSefer_clicked() ile aynı işlevi yapabilir
    on_btnSefer_clicked();
}

void MainWindow::seferEklendiSlot(const Sefer &sefer)
{
    // ✅ Sefer eklendi sinyali geldiğinde çalışır
    qDebug() << "Yeni sefer eklendi: " << sefer.seferKodu;

    // Veritabanına sefer kaydet
    Veritabani& db = Veritabani::getInstance();

    // SeferDurumu enum'unu string'e çevir
    QString durumStr;
    switch (sefer.durum) {
    case SeferDurumu::Aktif:
        durumStr = "Aktif";
        break;
    case SeferDurumu::Iptal:
        durumStr = "İptal";
        break;
    case SeferDurumu::Tamamlandi:
        durumStr = "Tamamlandı";
        break;
    default:
        durumStr = "Aktif";
    }

    // Güzergahı string'e çevir (virgülle ayrılmış)
    QString guzergahStr = sefer.guzergah.join(",");

    // Veritabanına sefer ekle - QDateTime'ları QString'e çevir
    bool basarili = db.seferEkle(
        sefer.seferKodu,
        sefer.kalkisNoktasi,
        sefer.varisNoktasi,
        sefer.kalkisZamani.toString("yyyy-MM-dd hh:mm:ss"),  // QDateTime'ı string'e çevir
        sefer.varisZamani.toString("yyyy-MM-dd hh:mm:ss"),   // QDateTime'ı string'e çevir
        guzergahStr,
        durumStr,
        QString("")  // 8. parametre - boş string veya uygun değer
        );

    if (basarili) {
        // Sefer listesine ekle (memory'de tut)
        seferListesi.append(sefer);

        QMessageBox::information(this, "Sefer Eklendi",
                                 "Sefer " + sefer.seferKodu + " başarıyla eklendi!\n\n"
                                     + "Kalkış: " + sefer.kalkisNoktasi + "\n"
                                     + "Varış: " + sefer.varisNoktasi + "\n"
                                     + "Tarih: " + sefer.kalkisZamani.toString("dd.MM.yyyy hh:mm"));
    } else {
        QMessageBox::critical(this, "Hata",
                              "Sefer veritabanına kaydedilemedi!\n"
                              "Sefer kodu zaten mevcut olabilir.");
    }
}
