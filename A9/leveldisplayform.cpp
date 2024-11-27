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
<<<<<<< HEAD
    , levelWidth(52)
    , levelHeight(20)
    , waveOffset(0.0f)
=======
    , swingCount(0)
    , waveOffset(0.0f)
    , waveAmplitude(0.2f)
    , waveFrequency(0.1f)

>>>>>>> JoeEthan
{
    ui->setupUi(this);

    waveAmplitude = normalWaveAmplitude;
    waveFrequency = normalWaveFrequency;

    gridCoordinates = CoordinateGridConverter( levelWidth, levelHeight, this->width(), this->height(), 30);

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

    drawGrid( painter );

    drawGoal( painter );

    drawVelocity( painter );

    drawBall( painter );

    drawObstacles( painter );

    // Draw particles
    for (Particle& particle : particles) {
        particle.draw(painter, gridCoordinates.getGridSize( Vector2(1, 0) ).magnitude() );
    }
}

void LevelDisplayForm::drawGrid( QPainter& painter ) {
    // Update coordinates if grid is resized.
    gridCoordinates = CoordinateGridConverter( levelWidth, levelHeight, this->width(), this->height(), 30);

    drawRect(painter,
             gridCoordinates.getGridCoordinates( Vector2( 0, levelHeight ) ),
             gridCoordinates.getGridSize( Vector2( levelWidth, levelHeight ) ),
             QPen(Qt::transparent),
             QBrush( QColor( 91, 138, 91 ) ) );

    // Horizontal lines
    for ( int i = 0; i <= levelHeight ; i++ ) {
        painter.setOpacity(0.2);
        if ( i % 4 == 0 && i > 0 ) {
            painter.setOpacity(1);
            drawText( painter,
                     gridCoordinates.getGridCoordinates( Vector2( -1, i - 0.5 ) ),
                     QString::number( i ),
                     QPen(Qt::white) );
        }

        drawLine( painter,
                 gridCoordinates.getGridCoordinates( Vector2( 0, i ) ),
                 gridCoordinates.getGridCoordinates( Vector2( levelWidth, i ) ),
                 QPen(Qt::white),
                 Qt::transparent );


    }

    // Vertical lines
    for ( int j = 0; j <= levelWidth ; j++ ) {
        painter.setOpacity(0.2);
        if ( j % 4 == 0 ) {
            painter.setOpacity(1);
            drawText( painter,
                     gridCoordinates.getGridCoordinates( Vector2( j - 0.5, -1) ),
                     QString::number( j ),
                     QPen(Qt::white) );
        }

        drawLine( painter,
                 gridCoordinates.getGridCoordinates( Vector2( j, 0 ) ),
                gridCoordinates.getGridCoordinates( Vector2( j, levelHeight ) ),
                 QPen(Qt::white),
                 Qt::transparent );


    }

    painter.setOpacity(1);
}

void LevelDisplayForm::drawGoal( QPainter& painter ) {
    // Draw Goal/Hole
    drawRect(painter,
             gridCoordinates.getGridCoordinates( goalPosition ),
             gridCoordinates.getGridSize( Vector2( 1, 1 ) ),
             QPen(Qt::white),
             QBrush(Qt::black));

    // Draw Flag Pole (Yellow)
    // Center pole on the blue block

    float flagPoleHeight = 2.8f;

    flagPosition = Vector2( goalPosition.x() + 0.4f, goalPosition.y() + flagPoleHeight  );
    Vector2 flagPoleSize = Vector2( 0.2, 2.8 );

    drawRect(painter,
             gridCoordinates.getGridCoordinates( flagPosition ),
             gridCoordinates.getGridSize( flagPoleSize ),
             QPen(Qt::black),
             QBrush(Qt::yellow));



    flagPosition = flagPosition + Vector2( windVelocity.x() > 0 ? 0.0 : 0.2, 0 );
    Vector2 flagSize = Vector2( windVelocity.x() > 0 ? 2 : -2, 1.2f );
    Vector2 clampedWind = windVelocity.magnitude() * 0.25 < 3 ? windVelocity * 0.25 : Vector2( 3, 3 );

    drawTriangle( painter,
                 gridCoordinates.getGridCoordinates( flagPosition ),
                 gridCoordinates.getGridCoordinates( flagPosition + Vector2( 0, flagSize.y() ) ),
                 gridCoordinates.getGridCoordinates( flagPosition + flagSize + clampedWind + Vector2( 0, flagSize.y() ) * -(0.5) ),
                 QPen( Qt::black ),
                 QBrush( Qt::red ) );
}

void LevelDisplayForm::drawBall(QPainter& painter) {
    if (ballInHole) {
        // Ball has entered the hole; do not draw it
        return;
    }

    drawEllipse( painter,
                gridCoordinates.getGridCoordinates( ballPosition ),
                gridCoordinates.getGridSize( Vector2( 1, 1 ) ),
                QPen( Qt::black ),
                QBrush( Qt::white ) );
}


void LevelDisplayForm::drawVelocity( QPainter& painter ) {
    if (ballInHole) {
        // Ball is in the hole, so do not draw the velocity arrow
        return;
    }

    QPen pen;
    QBrush brush;
    if ( isPreviewVector ) {
        pen = QPen( Qt::yellow, 2, Qt::DotLine );
        brush = QBrush( Qt::yellow );
    } else {
        pen = QPen( Qt::blue, 2, Qt::SolidLine );
        brush = QBrush( Qt::blue );
    }

    Vector2 arrowCentering = Vector2( 0.5f, -0.5F );

    drawArrow( painter,
              gridCoordinates.getGridCoordinates( ballPosition + ballVelocity + arrowCentering),
              gridCoordinates.getGridCoordinates( ballPosition + arrowCentering ),
              pen,
              brush );

    arrowCentering = Vector2( 0, 1.2 );

    drawArrow( painter,
              gridCoordinates.getGridCoordinates( flagPosition + windVelocity + arrowCentering ),
              gridCoordinates.getGridCoordinates( flagPosition + arrowCentering ),
              QPen( QColor( 135, 24, 24 ), 2, Qt::DashLine),
              QBrush( QColor( 135, 24, 24 ) ) );

}

QLineF LevelDisplayForm::drawLine( QPainter& painter, Vector2 startPt, Vector2 endPt, QPen style, QBrush fill ) {
    painter.setPen( style );
    painter.setBrush( fill );

    QLineF line = QLineF( startPt.x(), startPt.y(), endPt.x(), endPt.y() );

    painter.drawLine( line );

    return line;
}

QRectF LevelDisplayForm::drawRect( QPainter& painter, Vector2 topLeftPt, Vector2 rectSize, QPen style, QBrush fill ) {
    painter.setPen( style );
    painter.setBrush( fill );

    QRectF rect = QRectF( topLeftPt.x(), topLeftPt.y(), rectSize.x(), rectSize.y() );

    painter.drawRect( rect );

    return rect;
}

QPolygonF LevelDisplayForm::drawTriangle( QPainter& painter, Vector2 pt1, Vector2 pt2, Vector2 pt3, QPen style, QBrush fill ) {
    painter.setPen( style );
    painter.setBrush( fill );

    QPolygonF triangle;
    triangle << QPointF( pt1.x(), pt1.y() ) << QPointF( pt2.x(), pt2.y() ) << QPointF( pt3.x(), pt3.y() );

    painter.drawPolygon(triangle);

    return triangle;
}

QRectF LevelDisplayForm::drawEllipse( QPainter& painter, Vector2 center, Vector2 radii, QPen style, QBrush fill ) {
    painter.setPen( style );
    painter.setBrush( fill );

    QRectF ellipse = QRectF( center.x(), center.y(), radii.x(), radii.y() );

    painter.drawEllipse( ellipse );

    return ellipse;
}

void LevelDisplayForm::drawText( QPainter& painter, Vector2 point, QString text, QPen style ) {
    painter.setPen( style );

    painter.drawText( QPoint( point.x(), point.y() ), text );
}

void LevelDisplayForm::drawArrow( QPainter& painter, Vector2 startPt, Vector2 endPt, QPen style, QBrush fill ) {
    QLineF arrowLine = drawLine( painter, startPt, endPt, style, fill );
    QLineF perpendicularLine = arrowLine.normalVector();
    perpendicularLine.setLength( 5 );

    Vector2 pt1 = Vector2( perpendicularLine.p2().x(), perpendicularLine.p2().y() );
    perpendicularLine.setAngle( perpendicularLine.angle() - 180 );

    Vector2 pt2 = Vector2(perpendicularLine.p2().x(), perpendicularLine.p2().y() );

    arrowLine.setAngle( arrowLine.angle() - 180 );
    arrowLine.setLength( 7 );
    Vector2 pt3 = Vector2( arrowLine.p2().x(), arrowLine.p2().y() );

    drawTriangle( painter, pt1, pt2, pt3, style, fill );
}

void LevelDisplayForm::drawObstacles( QPainter& painter ) {
    for( QPair<Vector2, Vector2> obstaclePositionPair : obstaclePositions ) {
        Vector2 topLeftCoordinate = Vector2( obstaclePositionPair.first.x(), obstaclePositionPair.second.y() );
        Vector2 rectSize = obstaclePositionPair.second + obstaclePositionPair.first * -1;

        drawRect( painter,
                 gridCoordinates.getGridCoordinates( topLeftCoordinate ),
                 gridCoordinates.getGridSize( rectSize ),
                 QPen( Qt::white ),
                 QBrush( Qt::white ));
    }
}

void LevelDisplayForm::updateLevelDisplayPositions( Vector2 golfBallPosition, Vector2 goalHolePosition, QVector<QPair<Vector2, Vector2>> obstacles ) {
    this->ballPosition = golfBallPosition;
    this->goalPosition = goalHolePosition;
    this->obstaclePositions = obstacles;
    if (!ballInHole) {
        this->ballPosition = golfBallPosition;
    }
    this->goalPosition = goalHolePosition;

    QString positionText = "Ball Position: ("
                           + QString::number( (int) golfBallPosition.x() ) + ", "
                           + QString::number( (int) golfBallPosition.y() ) + ")";
<<<<<<< HEAD

=======
>>>>>>> JoeEthan
    ui->BallPositionLabel->setText(positionText);
}

void LevelDisplayForm::onSwingButtonClicked(){
    if( !ballInHole ){
    swingCount += 1;
    }
    qDebug()<< "I came here and swing count is:" << swingCount;
    ui->SwingCountLabel->setText( "Swings: " + QString::number(swingCount));

}

void LevelDisplayForm::onResetTriggered() {
    if( !ballInHole ){
        swingCount = 0;
        ui->SwingCountLabel->setText("Swings: " + QString::number(swingCount));
        qDebug() << "Swing counter reset.";
    }
}


void LevelDisplayForm::levelCompleted() {
  //  qDebug() << "Level Completed";
 //   timer.stop();
}

void LevelDisplayForm::updateVectorVelocityDisplay( bool isPreview, Vector2 golfBallVelocity, Vector2 windVelocity ) {
    if (!ballInHole) {
        isPreviewVector = isPreview;
        this->ballVelocity = golfBallVelocity;
    }

    // Increment the wave offset to simulate the waving motion over time
    // To avoid large values and maintain smooth animation
    waveOffset += waveFrequency * 0.1f;
    if (waveOffset > 2 * M_PI) {
        waveOffset -= 2 * M_PI;
    }

    // Calculate the position of the third vertex (point C), the free corner of the flag
    // Add waving effects to its position
    float wave = waveAmplitude * ( sin(waveOffset) + 0.3f * sin(3 * waveOffset + M_PI / 4) );
    float offsetX = 2 * wave;
    float offsetY = 0.5 * sin(waveOffset * 2 + M_PI / 2);

    this->windVelocity = Vector2( windVelocity.x() + offsetX, windVelocity.y() + offsetY );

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
        Vector2 holePosition = gridCoordinates.getGridCoordinates( goalPosition + Vector2( 0.5f, 0 ) );

        Particle newParticle(QPointF( holePosition.x(), holePosition.y() ) );
        particles.append( newParticle );
        particlesEmitted++;
    } else {
        emitParticles = false;  // Stop emitting particles
    }
}

