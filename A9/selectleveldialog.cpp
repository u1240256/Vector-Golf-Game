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

    connect(this,
            SelectLevel::loadLevel(),
            LevelsModel,
            &LevelsModel::loadLevel);
}

SelectLevel::~SelectLevel()
{
    delete ui;
}

void SelectLevel::onValueChanged(int level){
    gameLevel = level;
    showLevelIntro(level);
}

void SelectLevel::showLevelIntro(int level){
    qDebug() << level;
}

void SelectLevel::loadLevel(){
    qDebug() << gameLevel;
    emit loadLevelSignal(gameLevel);
}
