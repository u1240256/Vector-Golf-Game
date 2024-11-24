#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "vectoriousgolfconnections.h"

#include <QMessageBox>
#include <QLabel>
#include <QDebug>

MainWindow::MainWindow(LevelDisplayForm* levelDisplayForm, LevelsModel* levelsModel, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , levelDisplayForm(levelDisplayForm)
    , levelsModel(levelsModel)
{
    ui->setupUi(this);
    ui->levelDisplayLayout->addWidget( levelDisplayForm );
    connectLevelsDisplayFormAndModel( levelDisplayForm, levelsModel );

    directionMagnitudeDisplayWidget = new directionmagnitudedisplay(this);
    //ui->horizontalLayout_2->addWidget(directionMagnitudeDisplayWidget);
    ui->horizontalLayout_2->insertWidget(0, directionMagnitudeDisplayWidget);

    connect(ui->swingButton, &QPushButton::clicked, this, &MainWindow::onSwingButtonClicked);
    connect(ui->resetButton, &QPushButton::clicked, this, &MainWindow::onResetButtonClicked);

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

void MainWindow::onResetButtonClicked() {
        Level* level = levelsModel->getLevel(0);
        if (level == nullptr) {
            throw std::runtime_error("Invalid level index.");
        }

        Vector2 resetPosition(0.0f, 1.0f );

        level->resetBallPosition( resetPosition );

        level -> setGoal( Vector2( 50, 0 ) );

        level->updateWorld();
        Vector2 goalPosition = level->getGoalPosition();
        emit levelsModel->updateLevelDisplay( resetPosition, goalPosition );

        ui->widget->setEntries(Matrix2x2(Vector2( 0, 0 ), Vector2( 0, 0 )));

        ui->widget_2->setEntries(Vector2( 0, 0 ));

        qDebug() << "Reset successful: Ball position and inputs cleared.";
}
