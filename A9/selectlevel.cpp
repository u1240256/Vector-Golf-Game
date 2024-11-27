#include "selectlevel.h"
#include "ui_selectlevel.h"

SelectLevel::SelectLevel(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SelectLevel)
{
    ui->setupUi(this);
}

SelectLevel::~SelectLevel()
{
    delete ui;
}
