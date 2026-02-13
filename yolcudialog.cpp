#include "yolcudialog.h"
#include "veritabani.h"
#include "cinsiyetenum.h"
#include <QMessageBox>
#include <QUuid>

YolcuDialog::YolcuDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::yolcu)
{
    ui->setupUi(this);

    // Cinsiyet ComboBox’a seçenek ekleme
    ui->comboCinsiyet->addItem("ERKEK");
    ui->comboCinsiyet->addItem("KADIN");
    ui->comboCinsiyet->addItem("BELİRTİLMEMİŞ");

    // Buton bağlantısı (onay ve iptal)
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &YolcuDialog::onayla);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &YolcuDialog::reject);
}

YolcuDialog::~YolcuDialog()
{
    delete ui;
}

// Getter’lar
QString YolcuDialog::getAd() const { return ui->lineAd->text(); }
QString YolcuDialog::getSoyad() const { return ui->lineSoyad->text(); }
QString YolcuDialog::getTC() const { return ui->lineTC->text(); }
QString YolcuDialog::getTelefon() const { return ui->lineTelefon->text(); }
QString YolcuDialog::getEmail() const { return ui->lineEmail->text(); }
QString YolcuDialog::getCinsiyet() const { return ui->comboCinsiyet->currentText(); }

// onayla slot'u - veritabanına kayıt
void YolcuDialog::onayla()
{
    QString id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    QString ad = getAd();
    QString soyad = getSoyad();
    QString tc = getTC();
    QString telefon = getTelefon();
    QString email = getEmail();

    QString cinsiyetStr = getCinsiyet();
    CinsiyetEnum cinsiyet;

    if (cinsiyetStr == "ERKEK")
        cinsiyet = CinsiyetEnum::ERKEK;
    else if (cinsiyetStr == "KADIN")
        cinsiyet = CinsiyetEnum::KADIN;
    else
        cinsiyet = CinsiyetEnum::BELIRTILMEMIS;

    // Singleton üzerinden çağırma
    bool basarili = Veritabani::getInstance().yolcuEkle(id, ad, soyad, tc, telefon, email, cinsiyet);

    if (basarili) {
        QMessageBox::information(this, "Başarılı", "Yolcu başarıyla eklendi.");
        accept();  // Pencereyi kapat
    } else {
        QMessageBox::critical(this, "Hata", "Yolcu veritabanına eklenemedi.");
    }
}
