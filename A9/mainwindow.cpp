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
    connectLevelsDisplayFormAndModel( this, levelDisplayForm, levelsModel );

    directionMagnitudeDisplayWidget = new directionmagnitudedisplay(this);
    //ui->horizontalLayout_2->addWidget(directionMagnitudeDisplayWidget);
    ui->horizontalLayout_2->insertWidget(0, directionMagnitudeDisplayWidget);

    connect(ui->swingButton, &QPushButton::clicked, this, &MainWindow::onSwingButtonClicked);
    connect(ui->vectorInput, &Vector2Input::entryInputEdited, this, &MainWindow::onVectorChanged);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onVectorChanged() {
    emit sendCurrentVector( ui->vectorInput->getVector() );
}

void MainWindow::onSwingButtonClicked() {
    try{
        Vector2 inputVector = ui->vectorInput->getVector();
        Matrix2x2 inputMatrix = ui->widget->getMatrix();

        Vector2 finalVector = inputMatrix * inputVector;

        float magnitude = finalVector.magnitude();

        directionMagnitudeDisplayWidget->updateValues(finalVector);

        emit vectorComputed( finalVector );

    }catch(std::exception& e){ // Error handling
        QMessageBox::warning(this, "Error", QString("An error occurred").arg(e.what()));
    }
}

<<<<<<< Updated upstream
=======
void MainWindow::onResetButtonClicked() {
    emit resetBallPosition();
}
>>>>>>> Stashed changes
