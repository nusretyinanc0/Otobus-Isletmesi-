#include "yolcu.h"
#include "bilet.h"
#include "veritabani.h"
#include "ui_yolcu.h"

yolcu::yolcu(const QString& yolcuID, const QString& ad, const QString& soyad,
             const QString& tcKimlikNo, const QString& telefon, const QString& email,
             CinsiyetEnum cinsiyet)
    : yolcuID(yolcuID),
    ad(ad),
    soyad(soyad),
    tcKimlikNo(tcKimlikNo),
    telefon(telefon),
    email(email),
    cinsiyet(cinsiyet) {}

void yolcu::biletEkle(bilet* b) {
    biletler.append(b);
}

QVector<bilet*> yolcu::getBiletler() const {
    return biletler;
}

// Form tabanlı constructor
yolcu::yolcu(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::yolcu)
{
    ui->setupUi(this);

    // Singleton nesnesi ile çağır
    if (Veritabani::getInstance().baglantiAc()) {
        Veritabani::getInstance().yolcuTablosuOlustur();
    }

    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &yolcu::veriKaydet);
}

yolcu::~yolcu() {
    delete ui;
}

void yolcu::veriKaydet() {
    QString ad = ui->lineAd->text();
    QString soyad = ui->lineSoyad->text();
    QString tc = ui->lineTC->text();
    QString telefon = ui->lineTelefon->text();
    QString email = ui->lineEmail->text();
    QString cinsiyet = ui->comboCinsiyet->currentText();

    QSqlQuery query;
    query.prepare("INSERT INTO Yolcu (ad, soyad, tc, telefon, email, cinsiyet) "
                  "VALUES (?, ?, ?, ?, ?, ?)");
    query.addBindValue(ad);
    query.addBindValue(soyad);
    query.addBindValue(tc);
    query.addBindValue(telefon);
    query.addBindValue(email);
    query.addBindValue(cinsiyet);  // Enum yerine QString alıyor

    if (!query.exec()) {
        qDebug() << "Yolcu eklenemedi:" << query.lastError().text();
    } else {
        qDebug() << "Yolcu başarıyla eklendi.";
    }
}
