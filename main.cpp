#include "mainwindow.h"
#include <QApplication>
#include "veritabani.h"  // Veritabanı bağlantı sınıfı
#include "bilet.h"       // Bilet sınıfı eklendi

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Veritabanına bağlan
    if (!Veritabani::getInstance().baglantiAc()) {
        qCritical("Veritabanına bağlanılamadı, uygulama kapatılıyor.");
        return -1;
    }

    // Tüm tabloları oluştur (varsa dokunmaz)
    if (!Veritabani::getInstance().tumTablolariOlustur()) {
        qCritical("Tablolar oluşturulamadı, uygulama kapatılıyor.");
        return -1;
    }

    // Bilet tablosunu oluştur
    if (!bilet::createBiletTable()) {
        qCritical("Bilet tablosu oluşturulamadı!");
        // Uygulamayı kapatmak yerine warning verebilirsiniz
    }

    MainWindow w;
    w.show();

    return a.exec();
}
