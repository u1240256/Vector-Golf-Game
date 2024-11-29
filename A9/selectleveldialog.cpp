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
}

SelectLevel::~SelectLevel()
{
    delete ui;
}

void SelectLevel::onValueChanged(int level){

    gameLevel = level;

    emit requestLevelIntro( gameLevel );
}

void SelectLevel::showLevelIntro(QString title, QString description){

    ui->levelTitle->setText(title);

    ui->levelDescription->setText(description);
}

void SelectLevel::loadLevel(){

    emit loadLevelSignal(gameLevel);

    accept();
}
