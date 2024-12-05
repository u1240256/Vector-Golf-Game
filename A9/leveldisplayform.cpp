/* Assignment 9: Educational App
 * CS 3505
 * leveldisplayform.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This source file defines the `LevelDisplayForm` class, which is responsible
 * for rendering and managing the visual representation of a level in the educational
 * app. It handles the drawing of elements like the golf ball, goal, obstacles,
 * and velocity vectors, as well as animations such as the ball entering the hole
 * and particles emitted during events. It also provides functionality to update
 * the positions and velocities of objects in the level.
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
    , levelWidth(120)
    , levelHeight(40)
    , levelOffsetX(-(levelWidth/2))
    , levelOffsetY(-(levelHeight/2))
    , waveOffset(0.0f)
{
    ui->setupUi(this);

    waveAmplitude = normalWaveAmplitude;
    waveFrequency = normalWaveFrequency;

    gridCoordinates = CoordinateGridConverter( levelWidth, levelHeight, this->width(), this->height(), 50, levelOffsetX, levelOffsetY);

    QObject::connect(&timer,
                     &QTimer::timeout,
                     this,
                     [this]{
                        float deltaTime = timer.interval() / 1000.0f;  // Convert milliseconds to seconds
                        updateParticles(deltaTime);
                        emit updateWorld(); update(); });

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

    drawObstacles( painter );

    drawGoal( painter );

    drawVelocity( painter );

    drawBall( painter );

    // Draw particles
    for (Particle& particle : particles) {
        particle.draw(painter, gridCoordinates.getGridSize( Vector2(1, 0) ).magnitude() );
    }
}

void LevelDisplayForm::drawGrid( QPainter& painter ) {
    // Update coordinates if grid is resized.
    gridCoordinates = CoordinateGridConverter( levelWidth, levelHeight, this->width(), this->height(), this->width() / 15, levelOffsetX, levelOffsetY);

    drawRect(painter,
             Vector2(0,0),
             Vector2(this->width(), this->height()),
             QPen(Qt::transparent),
             QBrush( QColor( 49, 135, 49 )));

    drawRect(painter,
             gridCoordinates.getGridCoordinates( Vector2( levelOffsetX, levelHeight + levelOffsetY ) ),
             gridCoordinates.getGridSize( Vector2( levelWidth, levelHeight ) ),
             QPen(Qt::transparent),
             QBrush( QColor( 91, 138, 91 ) ) );

    // Horizontal lines
    for ( int i = 0; i <= levelHeight ; i++ ) {
        painter.setOpacity(0.2);
        if ( i % 4 == 0 ) {
            painter.setOpacity(1);
            drawText( painter,
                     gridCoordinates.getGridCoordinates( Vector2( -3 + levelOffsetX, i - 0.5 + levelOffsetY ) ),
                     QString::number( i + levelOffsetY ),
                     QPen(Qt::white) );
        }

        drawLine( painter,
                 gridCoordinates.getGridCoordinates( Vector2( levelOffsetX, i + levelOffsetY ) ),
                 gridCoordinates.getGridCoordinates( Vector2( levelWidth + levelOffsetX, i + levelOffsetY ) ),
                 QPen(Qt::white) );


    }

    // Vertical lines
    for ( int j = 0; j <= levelWidth ; j++ ) {
        painter.setOpacity(0.2);
        if ( j % 4 == 0 ) {
            painter.setOpacity(1);
            drawText( painter,
                     gridCoordinates.getGridCoordinates( Vector2( j - 0.5 + levelOffsetX, -2 + levelOffsetY) ),
                     QString::number( j + levelOffsetX ),
                     QPen(Qt::white) );
        }

        drawLine( painter,
                 gridCoordinates.getGridCoordinates( Vector2( j + levelOffsetX , levelOffsetY ) ),
                gridCoordinates.getGridCoordinates( Vector2( j + levelOffsetX , levelHeight + levelOffsetY ) ),
                 QPen(Qt::white) );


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
    if ( ballInHole ) {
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

QLineF LevelDisplayForm::drawLine( QPainter& painter, Vector2 startPt, Vector2 endPt, QPen style) {
    painter.setPen( style );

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

QPolygonF LevelDisplayForm::drawPolygon( QPainter& painter, QVector<Vector2> points, QPen style, QBrush fill ) {
    painter.setPen( style );
    painter.setBrush( fill );

    QPolygonF polygon;

    for( Vector2 point : points ) {
        polygon << QPointF( point.x(), point.y() );
    }

    painter.drawPolygon(polygon);

    return polygon;
}

void LevelDisplayForm::drawText( QPainter& painter, Vector2 point, QString text, QPen style ) {
    painter.setPen( style );
    painter.drawText( QPoint( point.x(), point.y() ), text );
}

void LevelDisplayForm::drawArrow( QPainter& painter, Vector2 startPt, Vector2 endPt, QPen style, QBrush fill ) {
    QLineF arrowLine = drawLine( painter, startPt, endPt, style );
    QLineF perpendicularLine = arrowLine.normalVector();
    perpendicularLine.setLength( 3 );

    Vector2 pt1 = Vector2( perpendicularLine.p2().x(), perpendicularLine.p2().y() );
    perpendicularLine.setAngle( perpendicularLine.angle() - 180 );

    Vector2 pt2 = Vector2(perpendicularLine.p2().x(), perpendicularLine.p2().y() );

    arrowLine.setAngle( arrowLine.angle() - 180 );
    arrowLine.setLength( 5 );
    Vector2 pt3 = Vector2( arrowLine.p2().x(), arrowLine.p2().y() );

    drawTriangle( painter, pt1, pt2, pt3, style, fill );
}

void LevelDisplayForm::drawObstacles( QPainter& painter ) {
    for( const auto &singleObstacleCornerPositions : obstacleCornerPositions ) {
        QVector<Vector2> scaledObstacleCornerPositions;

        for ( Vector2 corner : singleObstacleCornerPositions ) {
            scaledObstacleCornerPositions.push_back( gridCoordinates.getGridCoordinates( corner ) );
        }

        drawPolygon( painter,
                 scaledObstacleCornerPositions,
                 QPen( Qt::white ),
                 QBrush( Qt::white ));
    }
}

void LevelDisplayForm::updateLevelDisplayPositions( Vector2 golfBallPosition, Vector2 goalHolePosition, QVector<QVector<Vector2>> obstacleCornerPositions ) {
    this->ballPosition = golfBallPosition;
    this->goalPosition = goalHolePosition;
    this->obstacleCornerPositions = obstacleCornerPositions;
    this->ballPosition = golfBallPosition;

    this->goalPosition = goalHolePosition;

    QString positionText = "("
                           + QString::number( (int) golfBallPosition.x() ) + ", "
                           + QString::number( (int) golfBallPosition.y() ) + ")";

    ui->BallPositionLabel->setText(positionText);
}

void LevelDisplayForm::levelCompleted() {
  //  qDebug() << "Level Completed";
 //   timer.stop();
}

void LevelDisplayForm::updateSwingLabel( int swingCount, int par ) {
    ui->SwingCountLabel->setText( QString::number(swingCount) + " / " + QString::number(par) );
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

void LevelDisplayForm::onLoadLevel() {
    ballInHole = false;

    // Increase the flag waving amplitude and frequency
    waveAmplitude = normalWaveAmplitude;
    waveFrequency = normalWaveFrequency;

    emitParticles = false;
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
