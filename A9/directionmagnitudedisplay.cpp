#include "directionmagnitudedisplay.h"
#include "ui_directionmagnitudedisplay.h"

directionmagnitudedisplay::directionmagnitudedisplay(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::directionmagnitudedisplay)
{
    ui->setupUi(this);
}

directionmagnitudedisplay::~directionmagnitudedisplay()
{
    delete ui;
}

void directionmagnitudedisplay::updateValues(float x, float y, float magnitude)
{
    ui->xValue->setText(QString("X: %1").arg(x)); // Keep the text X
    ui->yValue->setText(QString("Y: %1").arg(y)); // Keep the text Y
    ui->magnitudeValue->setText(QString("Magnitude: %1").arg(magnitude)); // Keep the text Magnitude
}
