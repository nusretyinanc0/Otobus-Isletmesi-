#ifndef ISLETMEFORM_H
#define ISLETMEFORM_H

#include <QDialog>
#include "isletme.h"

namespace Ui {
class isletmeform;
}

class isletmeform : public QDialog
{
    Q_OBJECT

public:
    explicit isletmeform(QWidget *parent = nullptr);
    ~isletmeform();

private slots:
    void on_buttonBox_accepted();  // OK butonuna tıklanınca
    void on_buttonBox_rejected();  // Cancel butonuna tıklanınca

private:
    Ui::isletmeform *ui;

    // Yardımcı fonksiyonlar (gelecekte eklenebilir)
    bool validateForm();           // Form doğrulama
    void clearForm();             // Formu temizle
};

#endif // ISLETMEFORM_H
