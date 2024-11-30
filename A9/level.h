/* Assignment 9: Educational App
 * CS 3505
 * level.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 */
#ifndef LEVEL_H
#define LEVEL_H

#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include "contactlistener.h"
#include "transformablerect.h"

enum class TransformationMode {
    Basic,
    Combo,
    Transform
};

class WidgetSettings {
    bool visible = false;
    bool editable = false;

public:
    WidgetSettings() {}
    WidgetSettings( bool visible, bool editable ) : visible(visible), editable(editable) {}

    bool isVisible() { return visible; }
    bool isEditable() { return editable; }
};

class Level
{
    // Information about the level.
    TransformationMode transformMode = TransformationMode::Basic;
    WidgetSettings gravityWidget;
    WidgetSettings windWidget;
    WidgetSettings globalTransformWidget;
    bool transformEditable = true;

    QVector<Vector2> initialVectorEntries = QVector<Vector2> { Vector2( 1, 0 ) };

    Vector2 golfBallStartPosition;
    Vector2 flagPosition;
    Vector2 wind;
    Matrix2x2 globalTransform;

    QVector<TransformableRect*> obstacles;

    QString levelTitle;
    QString levelDescription;

    // Storage of simulation objects.
    b2World world;
    b2Body* golfBall;
    b2Body* goal;
    ContactListener* contactListener;
    b2Body* flag; // The golf goal
    Vector2 swingVector;

public:
    Level( Vector2 golfBallStartPos = Vector2( 50, 20 ), Vector2 goalPos = Vector2( 1, 1 ) );

    void updateWorld();

    Vector2 getGolfBallPosition();
    Vector2 getGolfBallVelocity( bool& isPreview );
    Vector2 getGoalPosition();
    Vector2 getWindVelocity();
    Vector2 getGravity();
    Matrix2x2 getGlobalTransformation();
    QVector<QVector<Vector2>> getObstacleCorners();
    ContactListener& getContactListener();

    WidgetSettings getGravityProperties();
    WidgetSettings getWindProperties();
    WidgetSettings getGlobalTransformationProperties();
    bool getTransformEditable();

    TransformationMode getTransformMode();
    QVector<Vector2> getInitialVectorEntries();
    QVector<QVector<Vector2>> getInitialObstacleCorners();

    QString getLevelTitle();
    QString getLevelDescription();

    void setGolfBallVelocity( Vector2 golfBallVelocity );
    void setGravity( Vector2 newGravity );
    void setWind( Vector2 newWind );
    void setGlobalTransform( Matrix2x2 globalTransform );
    void addObstacle( Vector2 bottomLeftPosition, Vector2 topRightPosition );

    void setGravityProperties( bool isVisible, bool isEditable );
    void setWindProperties( bool isVisible, bool isEditable );
    void setGlobalTransformProperties( bool isVisible, bool isEditable );

    void setTransformMode( TransformationMode mode );
    void setInitialVectorEntries( QVector<Vector2> initialEntries );
    void setTransformEditable( bool editable );

    void setLevelTitle( QString title );
    void setLevelDescription( QString description ) ;

    void swingClub();
    void resetGolfBallPosition();

private:
    bool levelCompleted = false;
    void setGoal( Vector2 goalLocation );
};

#endif // LEVEL_H
