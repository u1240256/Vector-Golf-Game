/* Assignment 9: Educational App
 * CS 3505
 * leveldisplayform.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 */
#ifndef LEVELDISPLAYFORM_H
#define LEVELDISPLAYFORM_H

#include <QWidget>
#include <QTimer>
#include "GolfMath/Vector2.h"
#include "particle.h"
#include "GolfMath/coordinategridconverter.h"

namespace Ui {
class LevelDisplayForm;
}

class LevelDisplayForm : public QWidget
{
    Q_OBJECT

public:
    explicit LevelDisplayForm(QWidget *parent = nullptr);
    ~LevelDisplayForm();

    void paintEvent(QPaintEvent* paintEvent);

public slots:
    void updateLevelDisplayPositions( Vector2 golfBallPosition, Vector2 goalHolePosition, QVector<QPair<Vector2,Vector2>> obstaclePositions );
    void onResetTriggered();

    void updateVectorVelocityDisplay( bool isPreview, Vector2 golfBallVelocity, Vector2 windVelocity );
    void onSwingButtonClicked();

    void updateLevelDisplayPositions( Vector2 golfBallPosition, Vector2 goalHolePosition );

    void updateCurrentVector( Vector2 currentVector );

    void levelCompleted();

    void onBallEnteredHole();

    void updateParticles(float deltaTime);

    void emitParticle();

signals:
    void updateWorld();
    void updateVectors();

private:
    Ui::LevelDisplayForm *ui;
    QTimer timer;
    int gridSize;
    int levelWidth;
    int levelHeight;

    CoordinateGridConverter gridCoordinates;

    int swingCount;
    bool isPreviewVector;

    Vector2 ballPosition;
    Vector2 goalPosition;
    Vector2 flagPosition;
    Vector2 ballVelocity;
    QVector<QPair<Vector2, Vector2>> obstaclePositions;
    Vector2 windVelocity;

    Vector2 currentlyEnteredVector;

    void drawGoal( QPainter& painter );
    void drawGrid( QPainter& painter );
    void drawBall( QPainter& painter );
    void drawVelocity( QPainter& painter );
    void drawObstacles( QPainter& painter );

    QLineF drawLine( QPainter& painter, Vector2 startPt, Vector2 endPt, QPen style, QBrush fill );
    QRectF drawRect( QPainter& painter, Vector2 topLeftPt, Vector2 rectSize, QPen style, QBrush fill );
    QPolygonF drawTriangle( QPainter& painter, Vector2 pt1, Vector2 pt2, Vector2 pt3, QPen style, QBrush fill );
    QRectF drawEllipse( QPainter& painter, Vector2 center, Vector2 radii, QPen style, QBrush fill );

    void drawText( QPainter& painter, Vector2 point, QString text, QPen style );

    void drawArrow( QPainter& painter, Vector2 startPt, Vector2 endPt, QPen style, QBrush fill );

    float waveOffset = 0.0f;
    float waveAmplitude = 0.5f;
    float waveFrequency = 1.0f;

    bool ballInHole = false;

    float ballSinkProgress = 0.0f;  // Progress of the ball sinking animation

    // Normal wave parameters
    const float normalWaveAmplitude = 0.2f;
    const float normalWaveFrequency = 0.1f;

    // Dynamic wave parameters (after ball enters hole)
    const float dynamicWaveAmplitude = 1.0f;
    const float dynamicWaveFrequency = 0.5f;

    QList<Particle> particles;
    bool emitParticles = false;
    int particlesEmitted = 0;
    const int maxParticlesToEmit = 200;
};

#endif // LEVELDISPLAYFORM_H
