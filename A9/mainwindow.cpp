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

    connect(ui->swingButton, &QPushButton::clicked, this, &MainWindow::onSwingButtonClicked);
    // connect(ui->vectorInput, &Vector2Input::entryInputEdited, this, &MainWindow::onVectorChanged);
    connect(ui->resetButton, &QPushButton::clicked, this, &MainWindow::onResetButtonClicked);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onVectorChanged() {
    // emit sendCurrentVector( ui->vectorInput->getVector() );
}

void MainWindow::onSwingButtonClicked() {
    // try{
    //     Vector2 inputVector = ui->vectorInput->getVector();
    //     Matrix2x2 inputMatrix = ui->widget->getMatrix();

    //     Vector2 finalVector = inputMatrix * inputVector;

    //     directionMagnitudeDisplayWidget->updateValues(finalVector);

    //     emit vectorComputed( finalVector );

    // }catch(std::exception& e){ // Error handling
    //     QMessageBox::warning(this, "Error", QString("An error occurred").arg(e.what()));
    // }
}

void MainWindow::onResetButtonClicked() {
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
