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

    drawGrid( painter, 20, 52 );

    //Draw Ball
    painter.setPen( Qt::black );
    painter.setBrush( Qt::white );
    painter.drawEllipse( QRect(ballPosition.x() * gridSize + 15, (15 + 19.9 * gridSize) - (ballPosition.y() * gridSize), gridSize, gridSize));

    //Draw Goal
    painter.setPen( Qt::red );
    painter.setBrush( Qt::blue );
    painter.drawRect( QRect(goalPosition.x() * gridSize + 15, (15 + 20 * gridSize) - (goalPosition.y() * gridSize), gridSize, gridSize) );
    painter.end();
}

void LevelDisplayForm::drawGrid( QPainter& painter, int levelHeight, int levelWidth ) {
    int scaledHeight = ( this->height() - 30) / levelHeight;
    int scaledWidth = ( this->width() - 30) / levelWidth;

    gridSize = (scaledHeight < scaledWidth) ? scaledHeight : scaledWidth;

    painter.setBrush( QBrush( QColor( 91, 138, 91 ) ) );
    painter.drawRect( QRect( 15, 15, gridSize * levelWidth, gridSize * levelHeight ) );

    painter.setPen( Qt::white );


    // Horizontal lines
    for ( int i = 0; i <= levelHeight ; i++ ) {
        painter.setOpacity(0.2);
        if ( i % 4 == 0 ) {
            painter.setOpacity(1);
            painter.drawText( QPoint( 0, i * gridSize + 20),  QString::number( levelHeight - i ) );
        }
        painter.drawLine( 15, i * gridSize + 15, levelWidth * gridSize + 15, i * gridSize + 15);


    }

    // Vertical lines
    for ( int j = 0; j <= levelWidth ; j++ ) {
        painter.setOpacity(0.2);
        if ( j % 4 == 0 ) {
            painter.setOpacity(1);
            painter.drawText( QPoint( j * gridSize + 10, levelHeight * gridSize + 25),  QString::number( j ) );
        }
        painter.drawLine( j * gridSize + 15, 15, j * gridSize + 15, levelHeight * gridSize + 15);


    }

    painter.setOpacity(1);
}

void LevelDisplayForm::updateLevelDisplayPositions( Vector2 golfBallPosition, Vector2 goalHolePosition ) {
    ballPosition = golfBallPosition;
    this->goalPosition = goalHolePosition;
    QString positionText = "Ball Position: ("
                           + QString::number( (int) golfBallPosition.x() ) + ", "
                           + QString::number( (int) golfBallPosition.y() ) + ")";
    qDebug()<< golfBallPosition.x() << golfBallPosition.y();
    ui->BallPositionLabel->setText(positionText);
}

void LevelDisplayForm::levelCompleted() {
  //  qDebug() << "Level Completed";
 //   timer.stop();
}
