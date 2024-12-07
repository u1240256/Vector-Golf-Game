/* Assignment 9: Educational App
 * CS 3505
 * levelsmodel.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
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

    ///
    /// \brief getLevel - Gets the information of the level with the specified index.
    /// \param index - Index (0..n) of level to get. (Index 0 corresponds to Level 1, etc.)
    /// \return Pointer to level object.
    ///
    Level* getLevel( int index );

    ///
    /// \brief getLevelsCount - Gets the number of levels loaded into the game.
    /// \return Int representing the number of levels loaded in the game.
    ///
    int getLevelsCount();

    ///
    /// \brief readJSON - Load levels from JSON into level objects.
    ///
    void readJSON();

    ///
    /// \brief saveProgress - Save high scores and completion for all levels.
    ///
    void saveProgress();

public slots:
    ///
    /// \brief loadLevel - Loads information from a level and starts simulating the level.
    /// \param index - Index of level (0..n) to load. (Index 0 corresponds to Level 1, etc.)
    ///
    void loadLevel( int index );

    ///
    /// \brief reloadLevel - Reloads information into the level.
    ///
    void reloadLevel();

    ///
    /// \brief loadNextLevel - Load level n+1, or level 0 if the last level was completed.
    ///
    void loadNextLevel();

    ///
    /// \brief updateWorld - Run one step of the simulation.
    ///
    void updateWorld();

    ///
    /// \brief hitBall - Apply force to the golf ball.
    ///
    void hitBall();

    ///
    /// \brief setGravityOfCurrentLevel - Sets the gravity of the level.
    /// \param gravityVector - Vector representing the gravity of the level.
    ///
    void setGravityOfCurrentLevel( Vector2 gravityVector );

    ///
    /// \brief setWindOfCurrentLevel - Sets the wind of the level.
    /// \param windVector - Vector representing the wind of the level.
    ///
    void setWindOfCurrentLevel( Vector2 windVector );

    ///
    /// \brief setGlobalTransformMatrixOfCurrentLevel - Sets the object transform matrix of the level.
    /// \param globalTransform - Matrix representing a transformation on all objects in a level.
    ///
    void setGlobalTransformMatrixOfCurrentLevel( Matrix2x2 globalTransform );

    ///
    /// \brief resetBallPosition - Move ball back to its initial position.
    ///
    void resetBallPosition();

    ///
    /// \brief setSwingVector - Set vector that will be applied to the golf ball.
    /// \param swingVector - Vector representing force that will be applied to the golf ball.
    ///
    void setSwingVector( Vector2 swingVector );

    ///
    /// \brief incrementSwings - Increase number of swings by 1 if the ball was successfully hit.
    ///
    void incrementSwings();



signals:
    ///
    /// \brief updateLevelDisplay - Tell the level display new information about the state of the level.
    /// \param golfBallPosition - The golf ball's position.
    /// \param goalPosition - The goal's position.
    /// \param obstacleCornerPositions - The positions of the obstacles.
    ///
    void updateLevelDisplay( Vector2 golfBallPosition, Vector2 goalPosition, QVector<QVector<Vector2>> obstacleCornerPositions );

    ///
    /// \brief updateVelocities - Tell the level display new information about objects' current velocities.
    /// \param isPreview - Whether the ball is currently in motion.
    /// \param golfBallVelocity - The velocity of the golf ball.
    /// \param windVelocity - The velocity of the level's wind.
    ///
    void updateVelocities( bool isPreview, Vector2 golfBallVelocity, Vector2 windVelocity );

    ///
    /// \brief levelCompleted - Tell other models that the level has been completed.
    ///
    void levelCompleted();

    ///
    /// \brief ballEnteredHole - Tell other models that the ball entered the hole.
    ///
    void ballEnteredHole();

    ///
    /// \brief updateSwingCount - Tell the level display that the number of swings has changed.
    /// \param swingCount - Current number of swings.
    /// \param par - Par of the current level.
    ///
    void updateSwingCount( int swingCount, int par );

    ///
    /// \brief setGravityWidget - Tell the main window the current gravity of the level.
    /// \param entries - Entries of the gravity vector.
    /// \param visible - Whether the gravity vector is visible.
    /// \param editable - Whether the gravity vector is editable.
    ///
    void setGravityWidget( Vector2 entries, bool visible, bool editable );

    ///
    /// \brief setWindWidget - Tell the main window the current wind of the level.
    /// \param entries - Entries of the wind vector.
    /// \param visible - Whether the wind vector is visible.
    /// \param editable - Whether the gravity vector is editable.
    ///
    void setWindWidget( Vector2 entries, bool visible, bool editable );

    ///
    /// \brief setGlobalTransformationWidget - Tell the main window the current object transformation of the level.
    /// \param entries - Entries of the object transformation matrix.
    /// \param visible - Whether the object transformation matrix is visible.
    /// \param editable - Whether the object transformation matrix is editable.
    /// \param minDet - The minimum alllowed determinant of the matrix.
    /// \param maxDet - The maximum allowed determinant of the matrix.
    ///
    void setGlobalTransformationWidget( Matrix2x2 entries, bool visible, bool editable, double minDet, double maxDet );

    ///
    /// \brief setTransformationWidget - Tell the main window the current state of the user's swing.
    /// \param entries - Entries of the transformation vectors.
    /// \param mode - Type of input mode for the level.
    /// \param editable - Whether the input is editable.
    ///
    void setTransformationWidget( QVector<Vector2> entries, TransformationMode mode, bool editable );

    ///
    /// \brief levelsCountUpdated - Tell the main window that the number of levels changed.
    /// \param count - An int representing the current number of levels.
    ///
    void levelsCountUpdated(int count);

    ///
    /// \brief sendLevelStats - Tell the win dialog the stats for the level after completion.
    /// \param levelName - The name of the current level.
    /// \param score - The most recent score on the level.
    /// \param bestScore - The best achieved score on the level.
    /// \param par - The par of the current level.
    ///
    void sendLevelStats( QString levelName, int score, int bestScore, int par );

    ///
    /// \brief sendLevelInformation - Tell the info dialog the information about the current level when loaded.
    /// \param levelName - The name of the current level.
    /// \param levelTutorial - The tutorial for the current level.
    ///
    void sendLevelInformation( QString levelName, QString levelTutorial );

    ///
    /// \brief levelLoaded - Tell the other models that a level was just loaded.
    ///
    void levelLoaded();
};

#endif // LEVELSMODEL_H
