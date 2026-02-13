#ifndef SEFERFORM_H
#define SEFERFORM_H
#include <QDialog>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>
#include "sefer.h"
#include "seferdurumu.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class seferform;
}
QT_END_NAMESPACE

class seferform : public QDialog   // QWidget değil QDialog
{
    Q_OBJECT

public:
    explicit seferform(QWidget *parent = nullptr);
    ~seferform();

private slots:
    void on_pushButtonEkle_clicked();

signals:
    void seferEklendi(const Sefer &yeniSefer);

private:
    Ui::seferform *ui;

    // SQLite için yardımcı fonksiyonlar
    void setupDatabase();
    bool seferVarMi(const QString &seferKodu);
    bool seferKaydet(const Sefer &sefer);
};

#endif // SEFERFORM_H
