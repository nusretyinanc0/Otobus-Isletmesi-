#include "mainwindowyeni.h"
#include "ui_mainwindowyeni.h"

MainWindowYeni::MainWindowYeni(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindowYeni)
{
    ui->setupUi(this);
}

MainWindowYeni::~MainWindowYeni()
{
    delete ui;
}
