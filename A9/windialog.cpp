#include "windialog.h"
#include "ui_windialog.h"

winDialog::winDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::winDialog)
{
    ui->setupUi(this);
}

winDialog::~winDialog()
{
    delete ui;
}
