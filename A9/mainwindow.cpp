#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "vectoriousgolfconnections.h"

#include <QMessageBox>
#include <QLabel>

MainWindow::MainWindow(LevelDisplayForm* levelDisplayForm, LevelsModel* levelsModel, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->levelDisplayLayout->addWidget( levelDisplayForm );
    connectLevelsDisplayFormAndModel( levelDisplayForm, levelsModel );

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

        // Clear the previous result before we are going to display a new one
        clearLayout(ui->levelDisplayLayout);

        ui->levelDisplayLayout->addWidget(new QLabel(
            QString("Direction: [%1, %2], Magnitude: %3")
                .arg(finalVector.x())
                .arg(finalVector.y())
                .arg(magnitude), this));

    }catch(std::exception& e){ // Error handling
        QMessageBox::warning(this, "Error", QString("An error occurred").arg(e.what()));
    }
}

// Clear layouts to avoid duplicate results
void MainWindow::clearLayout(QLayout* layout) {
    while (QLayoutItem* item = layout->takeAt(0)) {
        delete item->widget();
        delete item;
    }
}


