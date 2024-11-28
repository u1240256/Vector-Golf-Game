#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "vectoriousgolfconnections.h"
#include "selectleveldialog.h"

#include <QMessageBox>
#include <QLabel>
#include <QDebug>

MainWindow::MainWindow(LevelDisplayForm* levelDisplayForm, LevelsModel* levelsModel, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , levelDisplayForm(levelDisplayForm)
    , levelsModel(levelsModel)
    , selectLevelDialog(nullptr)
{
    ui->setupUi(this);
    ui->levelDisplayLayout->addWidget( levelDisplayForm );
    connectLevelsDisplayFormAndModel( this, levelDisplayForm, levelsModel );

    // directionMagnitudeDisplayWidget = new directionmagnitudedisplay(this);
    // ui->horizontalLayout_2->insertWidget(0, directionMagnitudeDisplayWidget);

    connect( ui->swingButton,
             &QPushButton::clicked,
             this,
             &MainWindow::swingIfInputsValid );

    connect( this,
             &MainWindow::swing,
             levelsModel,
             &LevelsModel::hitBall );

    connect(levelsModel, &LevelsModel::ballEnteredHole, levelDisplayForm, &LevelDisplayForm::onBallEnteredHole);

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
    connect (ui->resetButton,&QPushButton::clicked,
            this,
            &MainWindow::onResetButtonClicked);
    connect ( ui-> selectLevelButton,&QPushButton::clicked,
            this,
            &MainWindow::onSelectButtonClicked);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::swingIfInputsValid(){
    if( ui->mathObjectInputs->validateAllInputs() ){
        onSwingButtonClicked();
        emit swing();
    }
}

void MainWindow::onResetButtonClicked() {
    emit resetBallPosition();
}

void MainWindow::onSwingButtonClicked() {
    emit swingButtonClicked();
}

void MainWindow::onSelectButtonClicked(){
    if (!selectLevelDialog) {
        qDebug() << "Creating SelectLevel dialog";
        selectLevelDialog = new SelectLevel(this);
    } else {
        qDebug() << "SelectLevel dialog already created";
    }
    selectLevelDialog->exec();
}
