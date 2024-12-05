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

