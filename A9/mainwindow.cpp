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
    connectLevelsDisplayFormAndModel( this, levelDisplayForm, levelsModel );

    directionMagnitudeDisplayWidget = new directionmagnitudedisplay(this);
    //ui->horizontalLayout_2->addWidget(directionMagnitudeDisplayWidget);
    ui->horizontalLayout_2->insertWidget(0, directionMagnitudeDisplayWidget);

    connect( ui->swingButton,
             &QPushButton::clicked,
             this,
             &MainWindow::swingIfInputsValid );

    connect( this,
             &MainWindow::swing,
             levelsModel,
             &LevelsModel::hitBall );

    connect(levelsModel, &LevelsModel::ballEnteredHole, levelDisplayForm, &LevelDisplayForm::onBallEnteredHole);
    connect(ui->resetButton, &QPushButton::clicked, this, &MainWindow::resetTriggered);
    connect(this, &MainWindow::resetTriggered, levelDisplayForm, &LevelDisplayForm::onResetTriggered);

    connect( ui->mathObjectInputs,
             &VectorGolfInputWidgets::swingVectorChanged,
             levelsModel,
             &LevelsModel::setSwingVector );
    connect( ui->mathObjectInputs,
             &VectorGolfInputWidgets::gravityVectorChanged,
             levelsModel,
             &LevelsModel::setGravityOfCurrentLevel );
    connect( ui->mathObjectInputs,
             &VectorGolfInputWidgets::windVectorChanged,
             levelsModel,
             &LevelsModel::setWindOfCurrentLevel );
    connect( ui->mathObjectInputs,
             &VectorGolfInputWidgets::globalTransformMatrixChanged,
             levelsModel,
             &LevelsModel::setGlobalTransformMatrixOfCurrentLevel );

}

MainWindow::~MainWindow()
{
    delete ui;
}

<<<<<<< HEAD
void MainWindow::swingIfInputsValid(){
    if( ui->mathObjectInputs->validateAllInputs() ){
        emit swing();
    }
=======
void MainWindow::onVectorChanged() {
    emit sendCurrentVector( ui->mathObjectInputs->getSwingVector() );
}

void MainWindow::onSwingButtonClicked() {
    if (levelDisplayForm) {
        levelDisplayForm->onSwingButtonClicked(); // Update the label
    }
    emit vectorComputed( ui->mathObjectInputs->getSwingVector() );
>>>>>>> JoeEthan
}

void MainWindow::onResetButtonClicked() {
        // Level* level = levelsModel->getLevel(0);
        // if (level == nullptr) {
        //     throw std::runtime_error("Invalid level index.");
        // }

        // Vector2 resetPosition(0.0f, 0.1f );

        // level->resetBallPosition( resetPosition );

        // level -> setGoal( Vector2( 50, 0 ) );

        // level->updateWorld();
        // Vector2 goalPosition = level->getGoalPosition();
        // emit levelsModel->updateLevelDisplay( resetPosition, goalPosition );

        // // ui->widget->setEntries(Matrix2x2(Vector2( 1, 0 ), Vector2( 0, 1 )));

        // // ui->vectorInput->setEntries(Vector2( 0, 0 ));

        // qDebug() << "Reset successful: Ball position and inputs cleared.";
    emit resetTriggered();
    emit resetBallPosition();
}
// void MainWindow::onResetButtonClicked() {
//         Level* level = levelsModel->getLevel(0);
//         if (level == nullptr) {
//             throw std::runtime_error("Invalid level index.");
//         }

//         Vector2 resetPosition(0.0f, 1.0f );

//         level->resetBallPosition( resetPosition );

//         level -> setGoal( Vector2( 50, 0 ) );

//         level->updateWorld();
//         Vector2 goalPosition = level->getGoalPosition();
//         emit levelsModel->updateLevelDisplay( resetPosition, goalPosition );

//         // ui->widget->setEntries(Matrix2x2(Vector2( 1, 0 ), Vector2( 0, 1 )));

//         // ui->vectorInput->setEntries(Vector2( 0, 0 ));

//         qDebug() << "Reset successful: Ball position and inputs cleared.";
// }
