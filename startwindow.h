#ifndef STARTWINDOW_H
#define STARTWINDOW_H

#include <QMainWindow>

class SolverWindow;

QT_BEGIN_NAMESPACE
namespace Ui { class StartWindow; }
QT_END_NAMESPACE

class StartWindow : public QMainWindow
{
    Q_OBJECT

public:
    StartWindow(QWidget *parent = nullptr);
    ~StartWindow();

private slots:
    void on_btnTest1_clicked();
    void on_btnTest2_clicked();
    void on_btnTest3_clicked();
    void on_btnTest4_clicked();
    void on_btnTest5_clicked();
    void on_btnExit_clicked();

private:
    Ui::StartWindow *ui;
    SolverWindow *solver;
    void launchTest(int testNum, int size);
};

#endif
