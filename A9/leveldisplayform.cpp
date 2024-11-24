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

    // Draw Goal/Hole
    painter.setPen(Qt::red);
    painter.setBrush(Qt::blue);
    painter.drawRect(QRect(goalPosition.x() * gridSize + 15,
                           (15 + 20 * gridSize) - (goalPosition.y() * gridSize),
                           gridSize, gridSize));

    // Draw Flag Pole (Yellow)
    // Center pole on the blue block
    float flagPoleX = goalPosition.x() + 0.5f;
    float flagPoleHeight = 2.0f;
    painter.setPen(Qt::black);
    painter.setBrush(Qt::yellow);
    painter.drawRect(QRectF((flagPoleX * gridSize) + 15 - 1,
                            (15 + 20 * gridSize) - ((goalPosition.y() + flagPoleHeight) * gridSize),
                            2,
                            flagPoleHeight * gridSize));

    // Draw Flag (Red color and align vertical edge to the pole)
    float flagX = flagPoleX;

    float flagHeight = 0.5f;
    float sideLength = (2 * flagHeight) / sqrt(3);
    float flagY = goalPosition.y() + flagPoleHeight - sideLength; // Top of the pole

    QPolygon flag;
    flag << QPoint((flagX * gridSize) + 15, (15 + 20 * gridSize) - ((flagY + 0.5f) * gridSize))  // Top point of the flag
         << QPoint((flagX * gridSize) + 15, (15 + 20 * gridSize) - (flagY * gridSize))          // Base left (align to pole)
         << QPoint((flagX * gridSize) + 15 + 0.6f * gridSize, (15 + 20 * gridSize) - ((flagY + 0.25f) * gridSize)); // Base right

    painter.setBrush(Qt::red);
    painter.setPen(Qt::black);
    painter.drawPolygon(flag);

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
                           + QString::number( golfBallPosition.x() ) + ", "
                           + QString::number( golfBallPosition.y() ) + ")";

    ui->BallPositionLabel->setText(positionText);
}

void LevelDisplayForm::levelCompleted() {
    qDebug() << "Level Completed";
    timer.stop();
}
