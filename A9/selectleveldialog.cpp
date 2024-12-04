/* Assignment 9: Educational App
 * CS 3505
 * selectleveldialog.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This source file defines the `SelectLevel` class, which provides a dialog
 * interface for users to select and load different game levels. The class
 * includes functionality to display level intros, update the available level
 * count, and signal level selection to other components.
 */

#include "selectleveldialog.h"
#include "ui_selectleveldialog.h"

SelectLevel::SelectLevel(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SelectLevel)
    , gameLevel(0)
{
    ui->setupUi(this);
    connect(ui->spinBox,
            SIGNAL(valueChanged(int)),
            this,
            SLOT(onValueChanged(int)));

    connect(ui->startButton,
            &QPushButton::clicked,
            this,
            &SelectLevel::loadLevel);

    gameLevel = ui->spinBox->value();
}

SelectLevel::~SelectLevel()
{
    delete ui;
}

void SelectLevel::showEvent(QShowEvent* event) {
    QDialog::showEvent(event);
    gameLevel = ui->spinBox->value();
    emit requestLevelIntro(gameLevel);
}


void SelectLevel::updateLevelCount(int count) {

    ui->spinBox->setMaximum(count);
}

void SelectLevel::onValueChanged(int level){

    gameLevel = level;
    qDebug()<< level;
    emit requestLevelIntro( gameLevel );
}

void SelectLevel::showLevelIntro(QString title, QString description){

    ui->levelTitle->setText(title);

    ui->levelDescription->setText(description);
}

void SelectLevel::loadLevel(){

    emit loadLevelSignal(gameLevel - 1);

    accept();
}
