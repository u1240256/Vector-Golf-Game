/* Assignment 9: Educational App
 * CS 3505
 * directionmagnitudedisplay.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 * This source file defines the `directionmagnitudedisplay` class, which is a
 * custom QDialog responsible for displaying the direction and magnitude
 * of a vector. The class provides functionality to update the displayed
 * values based on a given velocity vector.
 */


#include "directionmagnitudedisplay.h"
#include "ui_directionmagnitudedisplay.h"
#include "GolfMath/Vector2.h"

// Constructor constructs a `directionmagnitudedisplay` dialog.
directionmagnitudedisplay::directionmagnitudedisplay(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::directionmagnitudedisplay)
{
    ui->setupUi(this);
}

// Destructor for directionmagnitudedisplay class
directionmagnitudedisplay::~directionmagnitudedisplay()
{
    delete ui;
}

// This method updates the text labels in the dialog to show the x and y components
// of the vector and its magnitude.
void directionmagnitudedisplay::updateValues( Vector2 velocity )
{
    ui->xValue->setText(QString("X: %1").arg(velocity.x())); // Keep the text X
    ui->yValue->setText(QString("Y: %1").arg(velocity.y())); // Keep the text Y
    //ui->magnitudeValue->setText(QString("Magnitude: %1").arg(magnitude)); // Keep the text Magnitude
}
