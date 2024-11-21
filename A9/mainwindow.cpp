#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "vectoriousgolfconnections.h"

MainWindow::MainWindow(LevelDisplayForm* levelDisplayForm, LevelsModel* levelsModel, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->levelDisplayLayout->addWidget( levelDisplayForm );
    connectLevelsDisplayFormAndModel( levelDisplayForm, levelsModel );
}

MainWindow::~MainWindow()
{
    delete ui;
}
