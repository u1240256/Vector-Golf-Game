#include "directionmagnitudedisplay.h"
#include "ui_directionmagnitudedisplay.h"
#include "GolfMath/Vector2.h"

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

void directionmagnitudedisplay::updateValues( Vector2 velocity )
{
    ui->xValue->setText(QString("X: %1").arg(velocity.x())); // Keep the text X
    ui->yValue->setText(QString("Y: %1").arg(velocity.y())); // Keep the text Y
    //ui->magnitudeValue->setText(QString("Magnitude: %1").arg(magnitude)); // Keep the text Magnitude
}
