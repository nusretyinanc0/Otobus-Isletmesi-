#ifndef MAINWINDOWYENI_H
#define MAINWINDOWYENI_H

#include <QMainWindow>

namespace Ui {
class MainWindowYeni;
}

class MainWindowYeni : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindowYeni(QWidget *parent = nullptr);
    ~MainWindowYeni();

private:
    Ui::MainWindowYeni *ui;
};

#endif // MAINWINDOWYENI_H
