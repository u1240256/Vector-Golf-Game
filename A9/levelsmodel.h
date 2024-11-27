/* Assignment 9: Educational App
 * CS 3505
 * levelsmodel.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 */
#ifndef LEVELSMODEL_H
#define LEVELSMODEL_H

#include <QWidget>
#include "level.h"
#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"

class LevelsModel : public QWidget
{
    Q_OBJECT

    QVector<Level*> levels;
    int currentLevelIndex;
    int swingCount;

public:
    explicit LevelsModel(QWidget *parent = nullptr);
    Level* getLevel( int index );

public slots:
    void updateWorld();

    void hitBall();

    void setGravityOfCurrentLevel( Vector2 gravityVector );

    void setWindOfCurrentLevel( Vector2 windVector );

    void setGlobalTransformMatrixOfCurrentLevel( Matrix2x2 globalTransform );

    void resetBallPosition();

    void setSwingVector( Vector2 swingVector );

    void incrementSwings();

signals:
    void updateLevelDisplay( Vector2 golfBallPosition, Vector2 goalPosition, QVector<QVector<Vector2>> obstacleCornerPositions );
    void levelCompleted();
    void updateVelocities( bool isPreview, Vector2 golfBallVelocity, Vector2 windVelocity );
    void onlyEnableInputVector();
    void ballEnteredHole();
    void updateSwingCount( int swingCount );
};

#endif // LEVELSMODEL_H
