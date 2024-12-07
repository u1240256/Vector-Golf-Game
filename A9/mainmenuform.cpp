/* Assignment 9: Educational App
 * CS 3505
 * mainmenuform.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/5/24
 *
 * This source file defines the `MainmenuForm` class, which presents
 * a main menu for the user to interact with.
 */
#include "mainmenuform.h"
#include "ui_mainmenuform.h"

MainMenuForm::MainMenuForm(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainMenuForm)
{
    ui->setupUi(this);

    connect( ui->startButton,
            &QPushButton::clicked,
            this,
            [this] { emit goToPlayingZone(); } );
    connect( ui->selectLevelButton,
            &QPushButton::clicked,
            this,
            [this] { emit popUpSelectLevels(); } );
    connect( ui->exitButton,
            &QPushButton::clicked,
            this,
            [this] { emit exitGame(); } );
}

MainMenuForm::~MainMenuForm()
{
    delete ui;
}

