#include "leveldisplayform.h"
#include "ui_leveldisplayform.h"

LevelDisplayForm::LevelDisplayForm(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LevelDisplayForm)
{
    ui->setupUi(this);
}

LevelDisplayForm::~LevelDisplayForm()
{
    delete ui;
}
