/* Assignment 9: Vectorious Golf
 * CS 3505
 * leveldisplay.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 */
#include "leveldisplay.h"
#include "ui_leveldisplay.h"

LevelDisplay::LevelDisplay(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LevelDisplay)
{
    ui->setupUi(this);
}

LevelDisplay::~LevelDisplay()
{
    delete ui;
}
