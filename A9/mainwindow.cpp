/* Assignment 9: Educational App
 * CS 3505
 * mainwindow.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This source file defines the `MainWindow` class, which serves as the primary
 * user interface for the educational app. It integrates multiple components.
 * The class also manages signals and slots to coordinate
 * between UI elements and application logic.
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "vectoriousgolfconnections.h"
#include "selectleveldialog.h"

#include <QMessageBox>
#include <QLabel>
#include <QDebug>
#include <QFormLayout>

const QString MainWindow::PROGRAM_TITLE = "Vectorious Golf";
const QString MainWindow::WELCOME_MESSAGE = "Welcome to Vectorious Golf!";
const float MainWindow::INFO_DIALOG_RATIO = 0.75;

MainWindow::MainWindow(LevelDisplayForm* levelDisplayForm, LevelsModel* levelsModel, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , levelDisplayForm(levelDisplayForm)
    , levelsModel(levelsModel)
    , selectLevelDialog( new SelectLevel( this ) )
    , infoDialog( InfoDialog( this ) )
    , winDialog( WinDialog( this ) )
    , mainMenuForm( MainMenuForm() )
{
    ui->setupUi(this);
    ui->levelDisplayLayout->addWidget( levelDisplayForm );
    connectLevelsDisplayFormAndModel( this, levelDisplayForm, levelsModel );

    // directionMagnitudeDisplayWidget = new directionmagnitudedisplay(this);
    // ui->horizontalLayout_2->insertWidget(0, directionMagnitudeDisplayWidget);
    this->setWindowTitle( PROGRAM_TITLE );
    infoDialog.setWindowTitle( PROGRAM_TITLE + " | Info" );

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
             &VectorGolfInputWidgets::obstacleTransformMatrixChanged,
             levelsModel,
             &LevelsModel::setGlobalTransformMatrixOfCurrentLevel );
    connect (ui->actionRetry_Level,
            &QAction::triggered,
            this,
            &MainWindow::onResetButtonClicked);
    connect ( ui->actionSelect_Level,
            &QAction::triggered,
            this,
            &MainWindow::onSelectButtonClicked);
    connect( ui->actionReload_Levels,
            &QAction::triggered,
            levelsModel,
            &LevelsModel::readJSON);
    connect( ui->actionView_Tutorial,
             &QAction::triggered,
             this,
             qOverload<>( &MainWindow::displayInfo ) );
    connect( levelsModel,
             &LevelsModel::sendLevelInformation,
             this,
             qOverload<QString, QString>( &MainWindow::displayInfo ) );
    connect(levelsModel,
            &LevelsModel::sendLevelStats,
            &winDialog,
            &WinDialog::onLevelComplete);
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
    connect (&winDialog,
            &WinDialog::nextLevel,
            levelsModel,
            &LevelsModel::loadNextLevel);
    connect(&winDialog,
            &WinDialog::retryLevel,
            levelsModel,
            &LevelsModel::reloadLevel);
    connect( &mainMenuForm,
             &MainMenuForm::popUpSelectLevels,
             this,
            [this] { onSelectButtonClicked();
                     ui->mainMenuWidget->hide();
                     ui->playViewWidget->show();
                     ui->menuFile->setTitle("Menu");
                    } );
    connect( &mainMenuForm,
             &MainMenuForm::goToPlayingZone,
             this,
             [this] { ui->mainMenuWidget->hide();
                      ui->playViewWidget->show();
                      displayInfo();
                      ui->menuFile->setTitle("Menu"); } );
    connect( &mainMenuForm,
             &MainMenuForm::exitGame,
             this,
             [this, levelsModel] { levelsModel->saveProgress();
                                   this->close(); } );
    connect( ui->actionMain_Menu,
            &QAction::triggered,
            this,
            [this] {
                ui->playViewWidget->hide();
                ui->mainMenuWidget->show();
                ui->menuFile->setTitle("");
            });

    levelsModel->loadLevel( 0 );

    QFormLayout* mainMenuFormHolder = new QFormLayout();
    mainMenuFormHolder->addWidget( &mainMenuForm );
    ui->mainMenuWidget->setLayout( mainMenuFormHolder );
    ui->mainMenuWidget->showFullScreen();
    ui->playViewWidget->hide();
    ui->menuFile->setTitle("");

    infoDialog.hide();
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

///
/// \brief MainWindow::onResetButtonClicked Sends a signal to level class when clicked.
///
void MainWindow::onResetButtonClicked() {
    emit resetBallPosition();
}

///
/// \brief MainWindow::onSwingButtonClicked Sends a signal to level class when clicked.
///
void MainWindow::onSwingButtonClicked() {
    emit swingButtonClicked();
}

void MainWindow::onSelectButtonClicked(){
    emit levelsModel->levelsCountUpdated(levelsModel->getLevelsCount());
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

void MainWindow::setGlobalTransformationWidget( Matrix2x2 entries, bool visible, bool editable, double minDet, double maxDet ) {
    if ( visible ) {
        ui->mathObjectInputs->enableObstacleTransformMatrix( editable, entries, minDet, maxDet );
    } else {
        ui->mathObjectInputs->disableObstacleTransformMatrix();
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

void MainWindow::getLevelIntro(int level){

    Level* currentLevel = levelsModel->getLevel(level - 1);

    QString title = currentLevel->getLevelTitle();

    QString description = currentLevel->getLevelDescription();

    emit showLevelIntro( title, description );
}

void MainWindow::displayInfo( QString title, QString description ){
    infoDialog.setTitleAndDescription( title, description );
    displayInfo();
}

void MainWindow::displayInfo(){
    if( mainMenuForm.isVisible() ){
        return;
    }

    infoDialog.show();
    infoDialog.returnToDefaultPositionAndSize();
}

void MainWindow::resizeEvent( QResizeEvent* ){
    int infoDialogWidth = this->width() * INFO_DIALOG_RATIO;
    int infoDialogHeight = this->height() * INFO_DIALOG_RATIO;

    infoDialog.setDefaultSize( infoDialogWidth, infoDialogHeight );
    infoDialog.scaleToDefaultSize();
}

void MainWindow::moveEvent( QMoveEvent* ){
    float marginRatio = (1 - INFO_DIALOG_RATIO) / 2;
    int infoDialogXPos = this->pos().x() + marginRatio * this->width();
    int infoDialogYPos = this->pos().y() + marginRatio * this->height();

    infoDialog.setDefaultPosition( infoDialogXPos, infoDialogYPos );
    infoDialog.moveToDefaultPosition();
}

void MainWindow::onLevelCompleted() {
    winDialog.show();
}
