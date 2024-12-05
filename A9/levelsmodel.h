/* Assignment 9: Educational App
 * CS 3505
 * levelsmodel.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This header file defines the `LevelsModel` class, which manages the logic
 * and data for multiple levels in the educational app.
 */
#ifndef LEVELSMODEL_H
#define LEVELSMODEL_H

#include <QWidget>
#include <QMessageBox>
#include "level.h"
#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"

class LevelsModel : public QWidget
{
    Q_OBJECT

    QVector<Level*> levels;
    int currentLevelIndex;
    int swingCount;
    bool levelOver = false;

public:
    explicit LevelsModel(QWidget *parent = nullptr);

    Level* getLevel( int index );

    int getLevelsCount();

    void readJSON();

    void saveProgress();

public slots:

    void loadLevel( int index );

    void reloadLevel();

    void loadNextLevel();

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
    //void onlyEnableInputVector();
    void ballEnteredHole();
    void updateSwingCount( int swingCount, int par );

    void setGravityWidget( Vector2 entries, bool visible, bool editable );
    void setWindWidget( Vector2 entries, bool visible, bool editable );
    void setGlobalTransformationWidget( Matrix2x2 entries, bool visible, bool editable, double minDet, double maxDet );
    void setTransformationWidget( QVector<Vector2> entries, TransformationMode mode, bool editable );
    void levelsCountUpdated(int count);

    void sendLevelStats( QString levelName, int score, int bestScore, int par );
    void sendLevelInformation( QString levelName, QString levelTutorial );

    void levelLoaded();
};

#endif // LEVELSMODEL_H
