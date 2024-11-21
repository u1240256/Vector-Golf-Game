/* Assignment 9: Educational App
 * CS 3505
 * leveldisplayform.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 */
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
