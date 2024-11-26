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

    void updateVectorVelocityDisplay( Vector2 golfBallVelocity );

    void updateCurrentVector( Vector2 currentVector );

    void levelCompleted();

signals:
    void updateWorld( int levelIndex );
    void updateVectors();

private:
    Ui::LevelDisplayForm *ui;
    QTimer timer;
    int gridSize;
    bool isPreviewVector;

    Vector2 ballPosition;
    Vector2 goalPosition;
    Vector2 ballVelocity;
    QVector<QPair<Vector2, Vector2>> obstaclePositions;

    Vector2 currentlyEnteredVector;

    void drawGoal( QPainter& painter );
    void drawGrid( QPainter& painter, int levelHeight, int levelWidth );
    void drawBall( QPainter& painter );
    void drawVelocity( QPainter& painter );
    void drawObstacles( QPainter& painter );

    void drawArrow( QPainter& painter, Vector2 startPt, Vector2 endPt, QPen style, QBrush fill );

    float waveOffset = 0.0f;
    float waveAmplitude = 0.5f;
    float waveFrequency = 1.0f;
};

#endif // LEVELDISPLAYFORM_H
