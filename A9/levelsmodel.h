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
public:
    explicit LevelsModel(QWidget *parent = nullptr);
    Level* getLevel( int index ) const;

public slots:
    void updateWorld( int levelIndex );

    void hitBall();

    void setGravityOfCurrentLevel( Vector2 gravityVector );

    void setWindOfCurrentLevel( Vector2 windVector );

    void setGlobalTransformMatrixOfCurrentLevel( Matrix2x2 globalTransform );

    void resetBallPosition();

    void setSwingVector( Vector2 swingVector );

signals:
    void updateLevelDisplay( Vector2 golfBallPosition, Vector2 goalPosition, QVector<QPair<Vector2,Vector2>> obstaclePositions );
    void levelCompleted();
    void updateVelocities( bool isPreview, Vector2 golfBallVelocity, Vector2 windVelocity );
    void onlyEnableInputVector();
    void ballEnteredHole();

private:
    QVector<Level*> levels;
    int currentLevelIndex;
};

#endif // LEVELSMODEL_H
