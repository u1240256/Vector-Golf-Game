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

#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

LevelDisplayForm::LevelDisplayForm(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LevelDisplayForm)
    , timer(this)
    , waveOffset(0.0f)
    , waveAmplitude(0.2f)
    , waveFrequency(0.1f)
{
    ui->setupUi(this);

    waveAmplitude = normalWaveAmplitude;
    waveFrequency = normalWaveFrequency;
    //std::srand(static_cast<unsigned int>(std::time(nullptr)));
    QObject::connect(&timer,
                     &QTimer::timeout,
                     this,
                     [this]{
                        // if (ballInHole && ballSinkProgress < 1.0f) {
                        //     // Adjust the increment for desired speed
                        //     ballSinkProgress += 0.05f;
                        //     //qDebug() << "Updating ballSinkProgress:" << ballSinkProgress;
                        // }

                        float deltaTime = timer.interval() / 1000.0f;  // Convert milliseconds to seconds
                        updateParticles(deltaTime);
                        emit updateWorld( 0 ); update(); emit updateVectors(); });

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

    drawVelocity( painter );

    drawBall( painter );

    drawGoal( painter );

    drawObstacles( painter );
    // Draw particles
    for (Particle& particle : particles) {
        particle.draw(painter, gridSize);
    }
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

void LevelDisplayForm::drawGoal( QPainter& painter ) {
    // Draw Goal/Hole
    painter.setPen(Qt::red);
    painter.setBrush(Qt::blue);
    painter.drawRect(QRect(goalPosition.x() * gridSize + 15,
                           (15 + 20 * gridSize) - (goalPosition.y() * gridSize),
                           gridSize, gridSize));

    // Draw Flag Pole (Yellow)
    // Center pole on the blue block
    float flagPoleX = goalPosition.x() + 0.5f;
    float flagPoleHeight = 2.8f;
    painter.setPen(Qt::black);
    painter.setBrush(Qt::yellow);
    painter.drawRect(QRectF((flagPoleX * gridSize) + 15 - 1,
                            (15 + 20 * gridSize) - ((goalPosition.y() + flagPoleHeight) * gridSize),
                            2,
                            flagPoleHeight * gridSize));

    // Increment the wave offset to simulate the waving motion over time
    // To avoid large values and maintain smooth animation
    waveOffset += waveFrequency * 0.1f;
    if (waveOffset > 2 * M_PI) {
        waveOffset -= 2 * M_PI;
    }

    // Define the base coordinates for the flag's position
    // X-coordinate of the flagpole's top
    float baseX = flagPoleX * gridSize + 15;
    // Y-coordinate of the flagpole's top
    float baseY = (15 + 20 * gridSize) - ((goalPosition.y() + flagPoleHeight) * gridSize);

    // Set the dimensions of the flag, increasing its width and height for better visibility
    float flagWidth = 2.0f * gridSize;
    float flagHeight = 1.2f * gridSize;

    // Define the first vertex (point A) at the top of the flagpole, a fixed point
    QPointF pointA(baseX, baseY);

    // Define the second vertex (point B) at the bottom of the flagpole, another fixed point
    QPointF pointB(baseX, baseY + flagHeight);

    // Calculate the position of the third vertex (point C), the free corner of the flag
    // Add waving effects to its position
    // float wave = waveAmplitude * ( sin(waveOffset) + 0.3f * sin(3 * waveOffset + M_PI / 4) );
    // float offsetX = flagWidth + wave * gridSize;
    // float offsetY = 0.1f * gridSize * sin(waveOffset * 2 + M_PI / 2);

    float directionalFlagWidth = windVelocity.x() > 0 ? flagWidth : -flagWidth;

    QPointF pointC( baseX + windVelocity.x() + directionalFlagWidth , baseY + flagHeight / 2 - 2 * windVelocity.y() );

    // Draw the triangle flag
    QPolygonF flagShape;
    flagShape << pointA << pointB << pointC;

    painter.setBrush(Qt::red);
    painter.setPen(Qt::black);
    painter.drawPolygon(flagShape);
}

// void LevelDisplayForm::drawBall( QPainter& painter ) {
//     if (ballInHole && ballSinkProgress >= 1.0f) {
//         // Ball has fully sunk into the hole
//         qDebug() << "Ball has fully sunk.";
//         return;
//     }

//     // Apply sinking effect
//     float sinkOffset = ballSinkProgress * gridSize;
//     float scale = 1.0f - ballSinkProgress;  // Ball shrinks as it sinks

//     //qDebug() << "Drawing ball with sinkOffset:" << sinkOffset << "and scale:" << scale;

//     QRectF ballRect(
//         (ballPosition.x() * gridSize + 15) + (gridSize * (1 - scale) / 2),
//         ((15 + 19.9 * gridSize) - (ballPosition.y() * gridSize)) + sinkOffset,
//         gridSize * scale,
//         gridSize * scale
//         );

//     painter.setPen( Qt::black );
//     painter.setBrush( Qt::white );
//     // Use ballRect instead of the original rectangle
//     painter.drawEllipse( ballRect );
// }

void LevelDisplayForm::drawBall(QPainter& painter) {
    if (ballInHole) {
        // Ball has entered the hole; do not draw it
        return;
    }

    // Existing code to draw the ball
    painter.setPen(Qt::black);
    painter.setBrush(Qt::white);
    painter.drawEllipse(QRect(ballPosition.x() * gridSize + 15,
                              (15 + 19.9 * gridSize) - (ballPosition.y() * gridSize),
                              gridSize, gridSize));
}


void LevelDisplayForm::drawVelocity( QPainter& painter ) {
    if (ballInHole) {
        // Ball is in the hole, so do not draw the velocity arrow
        return;
    }


    // Draw ball velocity.
    Vector2 velocityStartPoint = Vector2( ballPosition.x() * gridSize + 15 + gridSize / 2, (15 + 19.9 * gridSize) - ballPosition.y() * gridSize + gridSize / 2 );
    Vector2 velocityEndPoint = Vector2( ( ballPosition.x() + ballVelocity.x() ) * gridSize + 15 + gridSize / 2, (15 + 19.9 * gridSize) - (ballPosition.y() + ballVelocity.y() ) * gridSize + gridSize / 2 );

    QPen pen;
    QBrush brush;
    if ( isPreviewVector ) {
        pen = QPen( Qt::yellow, 2, Qt::DotLine );
        brush = QBrush( Qt::yellow );
    } else {
        pen = QPen( Qt::blue, 2, Qt::SolidLine );
        brush = QBrush( Qt::blue );
    }

    drawArrow( painter, velocityStartPoint, velocityEndPoint, pen, brush );

    // Draw wind velocity.
    velocityStartPoint = Vector2( goalPosition.x() * gridSize + 15, (15 + 19.9 * gridSize) - goalPosition.y() * gridSize );
    velocityEndPoint = Vector2( ( goalPosition.x() + windVelocity.x()) * gridSize + 20, (15 + 19.9 * gridSize) - ( goalPosition.y() + windVelocity.y() ) * gridSize );

    pen = QPen( Qt::red, 2, Qt::DashLine);
    brush = QBrush( Qt::red );

    drawArrow( painter, velocityStartPoint, velocityEndPoint, pen, brush );

}

void LevelDisplayForm::drawArrow( QPainter& painter, Vector2 startPt, Vector2 endPt, QPen style, QBrush fill ) {
    QLineF arrowLine = QLine( endPt.x(), endPt.y(), startPt.x(), startPt.y());

    painter.setPen( style );

    painter.setBrush( fill );
    painter.drawLine( arrowLine );


    QLineF perpendicularLine = arrowLine.normalVector();
    //perpendicularLine.setP1( perpendicularLine.pointAt( 0.5 ) );
    perpendicularLine.setLength( 5 );

    QPointF p1 = perpendicularLine.p2();
    perpendicularLine.setAngle( perpendicularLine.angle() - 180 );

    QPointF p2 = perpendicularLine.p2();

    arrowLine.setAngle( arrowLine.angle() - 180 );
    arrowLine.setLength( 7 );

    QPolygonF arrowTip;
    arrowTip << p1 << p2 << arrowLine.p2();
    painter.drawPolygon( arrowTip );
}

void LevelDisplayForm::drawObstacles( QPainter& painter ) {
    painter.setPen( Qt::black );
    painter.setBrush( Qt::white );
    for( QPair<Vector2, Vector2> obstaclePositionPair : obstaclePositions ) {
        painter.drawRect( obstaclePositionPair.first.x() * gridSize + 15
                        , (15 + 19.9 * gridSize) - obstaclePositionPair.second.y() * gridSize
                        , obstaclePositionPair.second.x() * gridSize + 22.5 - (obstaclePositionPair.first.x() * gridSize + 15)
                        , -((15 + 19.9 * gridSize) - obstaclePositionPair.second.y() * gridSize - ((15 + 19.9 * gridSize) - obstaclePositionPair.first.y() * gridSize)));
    }
}

void LevelDisplayForm::updateLevelDisplayPositions( Vector2 golfBallPosition, Vector2 goalHolePosition, QVector<QPair<Vector2, Vector2>> obstacles ) {
    this->ballPosition = golfBallPosition;
    this->goalPosition = goalHolePosition;
    this->obstaclePositions = obstacles;
void LevelDisplayForm::updateLevelDisplayPositions( Vector2 golfBallPosition, Vector2 goalHolePosition ) {
    // this->ballPosition = golfBallPosition;
    // this->goalPosition = goalHolePosition;
    if (!ballInHole) {
        this->ballPosition = golfBallPosition;
    }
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

void LevelDisplayForm::updateVectorVelocityDisplay( Vector2 golfBallVelocity, Vector2 windVelocity ) {
    // if ( golfBallVelocity.magnitude() > 0 ) {
    //     isPreviewVector = false;
    //     this->ballVelocity = golfBallVelocity;
    // }
    // else {
    //     isPreviewVector = true;
    //     this->ballVelocity = currentlyEnteredVector;
    // }

    if (!ballInHole) {
        if (golfBallVelocity.magnitude() > 0) {
            isPreviewVector = false;
            this->ballVelocity = golfBallVelocity;
        } else {
            isPreviewVector = true;
            this->ballVelocity = currentlyEnteredVector;
        }
    }

    // Calculate the position of the third vertex (point C), the free corner of the flag
    // Add waving effects to its position
    float wave = waveAmplitude * ( sin(waveOffset) + 0.3f * sin(3 * waveOffset + M_PI / 4) );
    float offsetX = 2 * wave;
    float offsetY = 0.5 * sin(waveOffset * 2 + M_PI / 2);

    this->windVelocity = Vector2( windVelocity.x() + offsetX, windVelocity.y() + offsetY );

}

void LevelDisplayForm::updateCurrentVector( Vector2 currentVector ) {
    this->currentlyEnteredVector = currentVector;
}

void LevelDisplayForm::onBallEnteredHole() {
    //qDebug() << "Ball has entered the hole.";
    ballInHole = true;

    // Increase the flag waving amplitude and frequency
    waveAmplitude = dynamicWaveAmplitude;
    waveFrequency = dynamicWaveFrequency;

    // Start sinking animation
    // ballSinkProgress = 0.0f;

    // Start emitting particles
    emitParticles = true;
    particlesEmitted = 0;

}

void LevelDisplayForm::updateParticles(float deltaTime) {
    // Update existing particles
    for (int i = particles.size() - 1; i >= 0; --i) {
        particles[i].update(deltaTime);
        if (!particles[i].isAlive()) {
            particles.removeAt(i);
        }
    }

    // Emit new particles if needed
    if (emitParticles) {
        emitParticle();
    }
}

void LevelDisplayForm::emitParticle() {
    if (particlesEmitted < maxParticlesToEmit) {
        // Calculate the position at the hole
        float holeX = goalPosition.x() * gridSize + 15 + gridSize / 2;
        float holeY = (15 + 20 * gridSize) - (goalPosition.y() * gridSize) + gridSize / 2;

        Particle newParticle(QPointF(holeX, holeY));
        particles.append(newParticle);
        particlesEmitted++;
    } else {
        emitParticles = false;  // Stop emitting particles
    }
}
