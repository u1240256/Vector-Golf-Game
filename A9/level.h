/* Assignment 9: Educational App
 * CS 3505
 * level.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 * This header file defines the `Level` class, which encapsulates the properties
 * and functionality of a golf simulation level. It includes settings for gravity,
 * wind, global transformations, and obstacles, as well as methods to manage and
 * simulate the environment.
 */
#ifndef LEVEL_H
#define LEVEL_H

#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include "contactlistener.h"
#include "GolfMath/transformablerect.h"

enum class TransformationMode {
    Basic, ///< Basic transformation.
    Combo, ///< Combination of transformations.
    Transform ///< Advanced transformation.
};

class WidgetSettings {
    // Boolean flag to determine if the widget is visible
    bool visible = false;

    // Boolean flag to determine if the widget is editable
    bool editable = false;

public:
    // Default constructor.
    WidgetSettings() {}

    // Self-defined constructor.
    WidgetSettings( bool visible, bool editable ) : visible(visible), editable(editable) {}

    bool isVisible() { return visible; }
    bool isEditable() { return editable; }
};

class Level
{
    // Information about the level.

    bool levelCompleted = false;

    // Current transformation mode.
    TransformationMode transformMode = TransformationMode::Basic;

    // Settings for the gravity widget.
    WidgetSettings gravityWidget;

    // Settings for the wind widget.
    WidgetSettings windWidget;

    // Settings for the global transformation widget.
    WidgetSettings globalTransformWidget;

    double minDet = 0;
    double maxDet = 1;

    // Boolean flag to determine whether transformations are editable.
    bool transformEditable = true;

    // Initial vector entries.
    QVector<Vector2> initialVectorEntries = QVector<Vector2> { Vector2( 1, 0 ) };

    // Starting position of the golf ball.
    Vector2 golfBallStartPosition;

    // Position of the flag.
    Vector2 flagPosition;

    // Wind velocity.
    Vector2 wind;

    // Global transformation matrix.
    Matrix2x2 globalTransform;

    // List of obstacles in the level.
    QVector<TransformableRect*> obstacles;

    // Title of the level.
    QString levelTitle;

    // Description of the level.
    QString levelDescription;

    // Tutorial text for the level.
    QString levelTutorial;

    // Par for the level.
    int levelPar;

    // Best score that player has achieved on the level.
    int bestScore = INT_MAX;

    // Storage of simulation objects.
    b2World world;

    // Pointer to the golf ball body.
    b2Body* golfBall;

    // Pointer to the goal body.
    b2Body* goal;

    // Listener for collision events.
    ContactListener* contactListener;

    // The golf goal
    b2Body* flag;

    // Vector representing the golf ball's swing direction.
    Vector2 swingVector;

    // Obstacles transform matrix.
    Matrix2x2 initialObstacleMatrix;

public:
    ///
    /// \brief Constructor for the `Level` class.
    /// \param golfBallStartPos Starting position of the golf ball.
    /// \param goalPos Position of the goal.
    ///
    Level( Vector2 golfBallStartPos = Vector2( 50, 20 ), Vector2 goalPos = Vector2( 1, 1 ) );

    ///
    /// \brief updateWorld Updates the physics world.
    ///
    void updateWorld();

    ///
    /// \brief getGolfBallPosition Gets the current position of the golf ball.
    /// \return A `Vector2` representing the golf ball's position.
    ///
    Vector2 getGolfBallPosition();

    ///
    /// \brief getGolfBallVelocity Gets the current velocity of the golf ball.
    /// \param isPreview A reference to a boolean indicating if the velocity is a preview.
    /// \return A `Vector2` representing the golf ball's velocity.
    ///
    Vector2 getGolfBallVelocity( bool& isPreview );

    ///
    /// \brief getGoalPosition Gets the position of the goal.
    /// \return A `Vector2` representing the goal's position.
    ///
    Vector2 getGoalPosition();

    ///
    /// \brief getWindVelocity Gets the current wind velocity.
    /// \return A `Vector2` representing the wind velocity.
    ///
    Vector2 getWindVelocity();

    ///
    /// \brief getGravity Gets current gravity vector.
    /// \return A `Vector2` representing the gravity.
    ///
    Vector2 getGravity();

    ///
    /// \brief getGlobalTransformation Gets the global transformation matrix.
    /// \return A `Matrix2x2` representing the global transformation.
    ///
    Matrix2x2 getGlobalTransformation();

    ///
    /// \brief getObstacleCorners Gets the corners of all obstacles in the level.
    /// \return A `QVector` of obstacle corners, each represented as a `Vector2`.
    ///
    QVector<QVector<Vector2>> getObstacleCorners();

    ///
    /// \brief getContactListener Gets the contact listener for the level.
    /// \return A reference to the `ContactListener` used for collision detection.
    ///
    ContactListener& getContactListener();

    ///
    /// \brief getGravityProperties Gets the properties of the gravity widget.
    /// \return A `WidgetSettings` object representing
    /// the gravity widget's visibility and editability.
    ///
    WidgetSettings getGravityProperties();

    ///
    /// \brief getWindProperties Gets the properties of the wind widget.
    /// \return A `WidgetSettings` object representing the
    /// wind widget's visibility and editability.
    ///
    WidgetSettings getWindProperties();

    ///
    /// \brief getGlobalTransformationProperties Gets the properties of the global transformation widget.
    /// \return A `WidgetSettings` object representing the global
    /// transformation widget's visibility and editability.
    ///
    WidgetSettings getGlobalTransformationProperties();

    ///
    /// \brief getTransformEditable Checks if transformations are editable.
    /// \return `true` if transformations are editable, otherwise `false`.
    ///
    bool getTransformEditable();

    ///
    /// \brief getTransformMode Gets the current transformation mode.
    /// \return The `TransformationMode` of the level.
    ///
    TransformationMode getTransformMode();

    ///
    /// \brief getInitialVectorEntries Gets the initial vector entries for the level.
    /// \return A `QVector` of `Vector2` objects
    /// representing the initial vector entries.
    ///
    QVector<Vector2> getInitialVectorEntries();

    ///
    /// \brief getInitialObstacleCorners Gets the initial obstacle corners.
    /// \return A `QVector` of obstacle corners,
    /// each represented as a `Vector2`.
    ///
    QVector<QVector<Vector2>> getInitialObstacleCorners();

    ///
    /// \brief getLevelTitle Gets the title of the level.
    /// \return A `QString` representing the level title.
    ///
    QString getLevelTitle();

    ///
    /// \brief Gets the description of the level.
    /// \return A `QString` representing the level description.
    ///
    QString getLevelDescription();

    /// \brief Gets a longer tutorial-style text about the level.
    /// \return A `QString` representing the level tutorial.
    ///
    QString getLevelTutorial();

    ///
    /// \brief Gets the goal for the number of shots in the level.
    /// \return An int representing the goal number of shots.
    ///
    int getLevelPar();

    ///
    /// \brief Gets the users lowest score on the level.
    /// \return An int representing the lowest score by the user on the level.
    ///
    int getBestScore();

    ///
    /// \brief Gets whether the level has been completed.
    /// \return A bool representing whether the level has been completed.
    ///
    bool getLevelCompleted();

    ///
    /// \brief getMinDet - Get the smallest determinant the object transformation matrix can have.
    /// \return An int representing the smallest allowed determinant.
    ///
    double getMinDet();

    ///
    /// \brief getMaxDet - Get the largest determinant the object transformation matrix can have.
    /// \return An int representing the largest allowed determinant.
    ///
    double getMaxDet();

    ///
    /// \brief setGolfBallVelocity - Sets the velocity of the golf ball.
    /// \param golfBallVelocity - A `Vector2` representing the new velocity.
    ///
    void setGolfBallVelocity( Vector2 golfBallVelocity );

    ///
    /// \brief setGravity Sets the gravity vector.
    /// \param newGravity newGravity A `Vector2` representing the new gravity vector.
    ///
    void setGravity( Vector2 newGravity );

    ///
    /// \brief setWind Sets the wind velocity.
    /// \param newWind A `Vector2` representing the new wind velocity.
    ///
    void setWind( Vector2 newWind );

    ///
    /// \brief setGlobalTransform Sets the global transformation matrix.
    /// \param globalTransform globalTransform A `Matrix2x2` representing the new transformation matrix.
    ///
    void setGlobalTransform( Matrix2x2 globalTransform );

    ///
    /// \brief addObstacle Adds a new obstacle to the level.
    /// \param bottomLeftPosition The bottom-left corner of the obstacle.
    /// \param topRightPosition  The top-right corner of the obstacle.
    ///
    void addObstacle( Vector2 bottomLeftPosition, Vector2 topRightPosition );

    ///
    /// \brief setGravityProperties Sets the properties of the gravity widget.
    /// \param isVisible Whether the widget is visible.
    /// \param isEditable Whether the widget is editable.
    ///
    void setGravityProperties( bool isVisible, bool isEditable );

    ///
    /// \brief setWindProperties Sets the properties of the wind widget.
    /// \param isVisible Whether the widget is visible.
    /// \param isEditable Whether the widget is editable.
    ///
    void setWindProperties( bool isVisible, bool isEditable );

    ///
    /// \brief setGlobalTransformProperties Sets the properties of the global transformation widget.
    /// \param isVisible Whether the widget is visible.
    /// \param isEditable Whether the widget is editable.
    ///
    void setGlobalTransformProperties( bool isVisible, bool isEditable );

    ///
    /// \brief setTransformMode Sets the transformation mode for the level.
    /// \param mode The new `TransformationMode`.
    ///
    void setTransformMode( TransformationMode mode );

    ///
    /// \brief setInitialVectorEntries Sets the initial vector entries for the level.
    /// \param initialEntries A `QVector` of `Vector2`
    /// representing the new initial entries.
    ///
    void setInitialVectorEntries( QVector<Vector2> initialEntries );

    ///
    /// \brief setTransformEditable Sets whether transformations are editable.
    /// \param editable `true` if transformations are editable, otherwise `false`.
    ///
    void setTransformEditable( bool editable );

    ///
    /// \brief setLevelTitle Sets the title of the level.
    /// \param title A `QString` representing the new title.
    ///
    void setLevelTitle( QString title );

    ///
    /// \brief setLevelDescription Sets the description of the level.
    /// \param description A `QString` representing the new description.
    ///
    void setLevelDescription( QString description ) ;

    /// \brief Sets the tutorial for the level.
    /// \param tutorial - A tutorial teaching the level's mechanics.
    ///
    void setLevelTutorial( QString tutorial );

    ///
    /// \brief Sets the par for a level.
    /// \param par - An int representing the par of the level.
    ///
    void setLevelPar( int par );

    ///
    /// \brief Sets the lowest score on the level.
    /// \param score - New lowest score for the level.
    ///
    void setBestScore( int score );

    ///
    /// \brief Sets whether the level has been completed before.
    /// \param completed - Whether the level has been completed before.
    ///
    void setLevelCompleted( bool completed );

    ///
    /// \brief setMinDet - Sets the minimum allowed determinant of the object transformation matrix.
    /// \param det - Determinant to set as minimum.
    ///
    void setMinDet( double det );

    ///
    /// \brief setMaxDet - Sets the maximum allowed determinant of the object transformation matrix.
    /// \param det - Determinant to set as maximum.
    ///
    void setMaxDet( double det );

    ///
    /// \brief swingClub - Simulates a swing of the golf club. Updates the golf ball's velocity based on the swing vector.
    /// \return
    ///
    bool swingClub();

    ///
    /// \brief resetGolfBallPosition Resets the golf ball to its starting position.
    ///
    void resetGolfBallPosition();

    ///
    /// \brief recordInitialObstacleTransform - records JSON given obstacle transform Matrix.
    /// \param initialObstacleTransform - Level's initial obstacle transform matrix.
    ///
    void recordInitialObstacleTransform( Matrix2x2 initialObstacleTransform );

    ///
    /// \brief getInitialObstacleTransform - returns Level's initial obstacle transform matrix.
    /// \return Level's initial obstacle transform matrix.
    ///
    Matrix2x2 getInitialObstacleTransform();


private:
    ///
    /// \brief setGoal - Sets the position of the goal.
    /// \param goalLocation - The new position of the goal.
    ///
    void setGoal( Vector2 goalLocation );
};

#endif // LEVEL_H
