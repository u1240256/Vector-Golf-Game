#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "vectoriousgolfconnections.h"

#include <QMessageBox>
#include <QLabel>
#include <QDebug>

MainWindow::MainWindow(LevelDisplayForm* levelDisplayForm, LevelsModel* levelsModel, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->levelDisplayLayout->addWidget( levelDisplayForm );
    connectLevelsDisplayFormAndModel( levelDisplayForm, levelsModel );

    directionMagnitudeDisplayWidget = new directionmagnitudedisplay(this);
    //ui->horizontalLayout_2->addWidget(directionMagnitudeDisplayWidget);
    ui->horizontalLayout_2->insertWidget(0, directionMagnitudeDisplayWidget);

    connect(ui->swingButton, &QPushButton::clicked, this, &MainWindow::onSwingButtonClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onSwingButtonClicked() {
    try{
        Vector2 inputVector = ui->widget_2->getVector();
        Matrix2x2 inputMatrix = ui->widget->getMatrix();

        Vector2 finalVector = inputMatrix * inputVector;

        float magnitude = sqrt(pow(finalVector.x(), 2) + pow(finalVector.y(), 2));

        directionMagnitudeDisplayWidget->updateValues(finalVector.x(), finalVector.y(), magnitude);

        emit vectorComputed(finalVector.x(), finalVector.y(), magnitude);

    }catch(std::exception& e){ // Error handling
        QMessageBox::warning(this, "Error", QString("An error occurred").arg(e.what()));
    }
}

