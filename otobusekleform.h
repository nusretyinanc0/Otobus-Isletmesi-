#pragma once
#include <QDialog>
#include <QList>
#include <QMessageBox>
#include "otobus.h"
#include "isletme.h"
#include "ui_otobusekleform.h"

class OtobusEkleForm : public QDialog
{
    Q_OBJECT
public:
    explicit OtobusEkleForm(QWidget *parent = nullptr);
    ~OtobusEkleForm();

    // ✅ Getter metodları (form verilerini almak için)
    QString getPlaka() const;
    QString getMarka() const;
    QString getModel() const;
    int getKoltukSayisi() const;
    QString getOtobusTuru() const;
    QString getSecilenIsletmeId() const;

private slots:
    void on_pushButtonEkle_clicked();
    void loadIsletmeler();

private:
    Ui::OtobusEkleForm *ui;
    QList<Otobus> otobusListesi;
    QList<Isletme*> isletmeListesi;    // ✅ Pointer olarak değişti

    void setupIsletmeComboBox();
};
