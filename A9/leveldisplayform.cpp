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

#include <QPainter>
#include <QTimer>

LevelDisplayForm::LevelDisplayForm(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LevelDisplayForm)
    , timer(this)
{
    ui->setupUi(this);

    QObject::connect(&timer,
                     &QTimer::timeout,
                     this,
                     [this]{ emit updateWorld( 0 ); update(); });

    timer.start( 10 );
}

LevelDisplayForm::~LevelDisplayForm()
{
    delete ui;
}

void LevelDisplayForm::paintEvent( QPaintEvent* ) {
    // Create a painter
    QPainter painter( this );

    drawGrid( painter, 100, 100 );

    painter.end();
}

void LevelDisplayForm::drawGrid( QPainter& painter, int levelHeight, int levelWidth ) {
    int gridSize = 20;
    painter.setPen( Qt::white );

    for ( int i = 0; i < levelHeight ; i++ ) {
        painter.drawLine( 0, i * gridSize, levelWidth * gridSize, i * gridSize );
    }

    for ( int j = 0; j < levelWidth ; j++ ) {
        painter.drawLine( j * gridSize, 0, j * gridSize, levelHeight * gridSize );
    }

}
