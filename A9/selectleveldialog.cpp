#include "selectleveldialog.h"
#include "ui_selectleveldialog.h"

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
