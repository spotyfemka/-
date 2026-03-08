#include "solverwindow.h"
#include "ui_solverwindow.h"
#include "startwindow.h"

SolverWindow::SolverWindow(QWidget *parent) :
    QWidget(parent), ui(new Ui::SolverWindow)
{
    ui->setupUi(this);
}

SolverWindow::~SolverWindow()
{
    delete ui;
}

void SolverWindow::prepareGame(int testNum, int size)
{
    currentTest = testNum;
    fieldSize = size;

    createField(size);

    board.assign(size, std::vector<int>(size,0));

    setupWaves();
}

void SolverWindow::createField(int size)
{
    QLayoutItem *item;

    while((item = ui->gridLayout->takeAt(0)) != nullptr)
    {
        if(item->widget()) delete item->widget();
        delete item;
    }

    cells.clear();
    cells.resize(size, std::vector<QPushButton*>(size));

    for(int r=0;r<size;r++)
    {
        for(int c=0;c<size;c++)
        {
            QPushButton *btn = new QPushButton(this);

            btn->setFixedSize(size==12 ? 30 : 50 , size==12 ? 30 : 50);

            btn->setStyleSheet("background:white;border:1px solid gray;");

            btn->setAttribute(Qt::WA_TransparentForMouseEvents);

            ui->gridLayout->addWidget(btn,r,c);

            cells[r][c] = btn;
        }
    }
}

void SolverWindow::setupWaves()
{
    if(currentTest == 1)
    {
        int w[][2] = { {0,2},{1,4},{4,4} };

        for(auto &p : w)
        {
            int r = p[0];
            int c = p[1];

            board[r][c] = -1;

            cells[r][c]->setText("≈");
        }
    }

    if(currentTest == 2)
    {
        int r = 3;
        int c = 1;

        board[r][c] = -1;

        cells[r][c]->setText("≈");
    }

    if(currentTest == 3)
    {
        int w[][2] =
            {
                {4,9},
                {10,9},
                {1,10},
                {8,10},
                {4,11}
            };

        for(auto &p : w)
        {
            board[p[0]][p[1]] = -1;
            cells[p[0]][p[1]]->setText("≈");
        }
    }
}

bool SolverWindow::canPlaceShip(int r,int c)
{
    if(board[r][c] != 0) return false;

    for(int dr=-1; dr<=1; dr++)
    {
        for(int dc=-1; dc<=1; dc++)
        {
            int nr=r+dr;
            int nc=c+dc;

            if(nr>=0 && nr<fieldSize && nc>=0 && nc<fieldSize)
            {
                if(board[nr][nc]==1) return false;
            }
        }
    }

    return true;
}

void SolverWindow::placeShip(int r,int c)
{
    board[r][c]=1;
}

void SolverWindow::removeShip(int r,int c)
{
    board[r][c]=0;
}

bool SolverWindow::solve(int index)
{
    if(index == fieldSize*fieldSize)
        return true;

    int r = index / fieldSize;
    int c = index % fieldSize;

    if(board[r][c] == -1)
        return solve(index+1);

    if(canPlaceShip(r,c))
    {
        placeShip(r,c);

        if(solve(index+1))
            return true;

        removeShip(r,c);
    }

    if(solve(index+1))
        return true;

    return false;
}

void SolverWindow::drawSolution()
{
    for(int r=0;r<fieldSize;r++)
    {
        for(int c=0;c<fieldSize;c++)
        {
            if(board[r][c] == 1)
            {
                cells[r][c]->setStyleSheet(
                    "background:#333;border:1px solid black;border-radius:15px;");
            }
        }
    }
}

void SolverWindow::on_btnSolve_clicked()
{
    solve(0);

    drawSolution();
}

void SolverWindow::on_btnBack_clicked()
{
    StartWindow *menu = new StartWindow();
    menu->show();
    this->close();
}
