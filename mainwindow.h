#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>
#include "isletmeform.h"
#include "otobusekleform.h"
#include "seferform.h"
#include "sefer.h"

// Yeni eklenen dialoglar
#include "yolcudialog.h"
#include "biletdialog.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnIsletme_clicked();
    void on_btnOtobus_clicked();
    void on_btnSefer_clicked();
    void on_btnYolcu_clicked();   // Yolcu dialogu aç
    void on_btnBilet_clicked();   // Bilet dialogu aç

    void on_actionSeferEkle_triggered();
    void seferEklendiSlot(const Sefer& yeniSefer);

private:
    Ui::MainWindow *ui;
    QList<Sefer> seferListesi;
};

#endif // MAINWINDOW_H
