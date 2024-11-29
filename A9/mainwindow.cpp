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

    levelsModel->loadLevel( 0 );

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
        selectLevelDialog = new SelectLevel(this);
        connect(levelsModel,
                &LevelsModel::levelsCountUpdated,
                selectLevelDialog,
                &SelectLevel::updateLevelCount);
        connect(selectLevelDialog,
                &SelectLevel::loadLevelSignal,
                levelsModel,
                &LevelsModel::loadLevel);
        connect(selectLevelDialog,
                &SelectLevel::requestLevelIntro,
                this,
                &MainWindow::getLevelIntro);
        connect (this,
                &MainWindow::showLevelIntro,
                selectLevelDialog,
                &SelectLevel::showLevelIntro);

        emit levelsModel->levelsCountUpdated(levelsModel->getLevelsCount());
    }else {
        qDebug() << "SelectLevel dialog already created";
    }
    selectLevelDialog->exec();
}

void MainWindow::setGravityWidget( Vector2 entries, bool visible, bool editable ) {
    if ( visible ) {
        ui->mathObjectInputs->enableGravityVector( editable, entries );
    } else {
        ui->mathObjectInputs->disableGravityVector();
    }

}

void MainWindow::setWindWidget( Vector2 entries, bool visible, bool editable ) {
    if ( visible ) {
        ui->mathObjectInputs->enableWindVector( editable, entries );
    } else {
        ui->mathObjectInputs->disableWindVector();
    }

}

void MainWindow::setGlobalTransformationWidget( Matrix2x2 entries, bool visible, bool editable ) {
    if ( visible ) {
        ui->mathObjectInputs->enableGlobalTransformMatrix( editable, entries );
    } else {
        ui->mathObjectInputs->disableGlobalTransformMatrix();
    }
}

void MainWindow::setTransformationWidget( QVector<Vector2> entries, TransformationMode mode, bool editable ) {
    if ( mode == TransformationMode::Basic ) {
        ui->mathObjectInputs->enableBasicSwingVector( editable, entries[ 0 ] );
    } else if ( mode == TransformationMode::Combo ) {
        ui->mathObjectInputs->enableLinearComboSwingVector( entries[ 0 ], entries[ 1 ] );
    } else if ( mode == TransformationMode::Transform ) {
        ui->mathObjectInputs->enableLinearTransformSwingVector( entries[ 0 ], Matrix2x2( entries[1], entries [ 2 ] ) );
    }
}

void MainWindow::getLevelIntro(int index){

    Level* currentLevel = levelsModel->getLevel(index);

    QString title = currentLevel->getLevelTitle();

    QString description = currentLevel->getLevelDescription();

    emit showLevelIntro( title, description );
}
