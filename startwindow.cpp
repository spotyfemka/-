#include "startwindow.h"
#include "ui_startwindow.h"
#include "solverwindow.h"
#include <QApplication>

StartWindow::StartWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::StartWindow)
{
    ui->setupUi(this);
}

StartWindow::~StartWindow()
{
    delete ui;
}

void StartWindow::launchTest(int testNum, int size)
{
    solver = new SolverWindow();
    solver->prepareGame(testNum, size);
    solver->show();
    this->close();
}

void StartWindow::on_btnTest1_clicked(){ launchTest(1,6); }
void StartWindow::on_btnTest2_clicked(){ launchTest(2,6); }

void StartWindow::on_btnTest3_clicked(){ launchTest(3,12); }
void StartWindow::on_btnTest4_clicked(){ launchTest(4,12); }

void StartWindow::on_btnTest5_clicked(){ launchTest(5,10); }

void StartWindow::on_btnExit_clicked()
{
    QApplication::quit();
}
