#include "otobusekleform.h"

OtobusEkleForm::OtobusEkleForm(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::OtobusEkleForm)
{
    ui->setupUi(this);

    setupIsletmeComboBox();
    loadIsletmeler();
}

OtobusEkleForm::~OtobusEkleForm()
{
    delete ui;
}

void OtobusEkleForm::setupIsletmeComboBox()
{
    ui->comboBox_isletme->clear();
    ui->comboBox_isletme->addItem("-- İşletme Seçiniz --", -1);
}

void OtobusEkleForm::loadIsletmeler()
{
    // Örnek işletmeler oluştur
    isletmeListesi.clear();

    isletmeListesi.append(new Isletme("Metro Turizm", "İstanbul", "1234567890", "0212-123-4567", "info@metro.com"));
    isletmeListesi.append(new Isletme("Pamukkale Turizm", "Denizli", "1234567891", "0258-123-4567", "info@pamukkale.com"));
    isletmeListesi.append(new Isletme("Varan Turizm", "Ankara", "1234567892", "0312-123-4567", "info@varan.com"));

    // ComboBox'a ekle
    for(int i = 0; i < isletmeListesi.size(); i++) {
        ui->comboBox_isletme->addItem(isletmeListesi[i]->getAd(), i);
    }
}

void OtobusEkleForm::on_pushButtonEkle_clicked()
{
    // İşletme seçimi kontrolü
    if(ui->comboBox_isletme->currentIndex() <= 0) {
        QMessageBox::warning(this, "Uyarı", "Lütfen bir işletme seçiniz!");
        return;
    }

    // Form verilerini al
    QString plaka = ui->lineEditPlaka->text();
    QString marka = ui->lineEditMarka->text();
    QString model = ui->lineEditModel->text();
    int koltukSayisi = ui->spinBoxKoltuk->value();

    if(plaka.isEmpty() || marka.isEmpty() || model.isEmpty()) {
        QMessageBox::warning(this, "Uyarı", "Lütfen tüm alanları doldurunuz!");
        return;
    }

    // Seçilen işletmeyi al
    int isletmeIndex = ui->comboBox_isletme->currentData().toInt();
    Isletme* secilenIsletme = isletmeListesi[isletmeIndex];

    // ✅ ComboBox'tan seçilen otobüs türünü al
    Otobus::Tur secilenTur;
    QString turText = ui->comboBoxTur->currentText();
    if(turText == "Şehirlerarası") {
        secilenTur = Otobus::SEHIRLERARASI;
    } else if(turText == "Şehir İçi") {
        secilenTur = Otobus::SEHIRICI;
    } else if(turText == "Turizm") {
        secilenTur = Otobus::TURIZM;
    } else {
        secilenTur = Otobus::PERSONEL;
    }

    // ✅ Doğru constructor ile Otobüs oluştur
    Otobus* yeniOtobus = new Otobus(plaka, marka, model, koltukSayisi, secilenTur, secilenIsletme);

    // ✅ İşletmeye otobüs ekle
    secilenIsletme->otobusEkle(yeniOtobus);

    QMessageBox::information(this, "Başarılı",
                             QString("Otobüs %1 işletmesine başarıyla eklendi!")
                                 .arg(secilenIsletme->getAd()));

    accept(); // Dialog'u kapat
}

// ===============================================
// ✅ Getter metodları (dışarıdan erişim için)
// ===============================================

QString OtobusEkleForm::getPlaka() const {
    return ui->lineEditPlaka->text();
}

QString OtobusEkleForm::getMarka() const {
    return ui->lineEditMarka->text();
}

QString OtobusEkleForm::getModel() const {
    return ui->lineEditModel->text();
}

int OtobusEkleForm::getKoltukSayisi() const {
    return ui->spinBoxKoltuk->value();
}

QString OtobusEkleForm::getOtobusTuru() const {
    return ui->comboBoxTur->currentText();
}

QString OtobusEkleForm::getSecilenIsletmeId() const {
    int isletmeIndex = ui->comboBox_isletme->currentData().toInt();
    if (isletmeIndex >= 0 && isletmeIndex < isletmeListesi.size()) {
        return isletmeListesi[isletmeIndex]->getId();  // getId() metodunun Isletme sınıfında tanımlı olması gerekir.
    }
    return QString();
}
