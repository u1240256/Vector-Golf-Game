/* Assignment 9: Educational App
 * CS 3505
 * leveldisplayform.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 * This header file defines the `LevelDisplayForm` class, which is responsible
 * for rendering and managing the visual representation of a level in the educational
 * app. It handles the drawing of elements like the golf ball, goal, obstacles,
 * and velocity vectors, as well as animations such as the ball entering the hole
 * and particles emitted during events. It also provides functionality to update
 * the positions and velocities of objects in the level.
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

    Ui::LevelDisplayForm *ui;
    QTimer timer;
    int gridSize;
    int levelWidth;
    int levelHeight;
    int levelOffsetX;
    int levelOffsetY;
    bool isPreviewVector;

    CoordinateGridConverter gridCoordinates;

    //int swingCount;


    Vector2 ballPosition;
    Vector2 goalPosition;
    Vector2 flagPosition;
    Vector2 ballVelocity;
    Vector2 windVelocity;

    QVector<QVector<Vector2>> obstacleCornerPositions;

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

public:
    explicit LevelDisplayForm(QWidget *parent = nullptr);
    ~LevelDisplayForm();

    ///
    /// \brief paintEvent - Paints the current state of the level.
    ///
    void paintEvent(QPaintEvent*);

public slots:
    ///
    /// \brief updateLevelDisplayPositions - Updates the positions of the golf ball, goal hole, and obstacles in the level.
    /// \param golfBallPosition - Position of the golf ball.
    /// \param goalHolePosition - Position of the goal hole.
    /// \param obstaclePositions - Positions of the obstacles.
    ///
    void updateLevelDisplayPositions( Vector2 golfBallPosition, Vector2 goalHolePosition, QVector<QVector<Vector2>> obstacleCornerPositions );

    ///
    /// \brief updateVectorVelocityDisplay - Updates the velocities of the golf ball and wind.
    /// \param isPreview - Whether or not the golf ball's velocity has actually been applied.
    /// \param golfBallVelocity - The velocity of the golf ball.
    /// \param windVelocity - The velocity of the wind.
    ///
    void updateVectorVelocityDisplay( bool isPreview, Vector2 golfBallVelocity, Vector2 windVelocity );

    ///
    /// \brief updateSwingLabel - Update the label showing how many swings the player has taken.
    /// \param swingCount - Number of swings the player has taken.
    ///
    void updateSwingLabel( int swingCount, int par );

    ///
    /// \brief levelCompleted - Tells connections that the level has been completed.
    ///
    void levelCompleted();

    ///
    /// \brief onBallEnteredHole - Plays an animation when the ball enters the hole.
    ///
    void onBallEnteredHole();

    void onLoadLevel();

    ///
    /// \brief updateParticles - Simulate one step of particles.
    /// \param deltaTime - Time that's passed.
    ///
    void updateParticles(float deltaTime);

    ///
    /// \brief emitParticle - Emit a new particle.
    ///
    void emitParticle();

signals:
    ///
    /// \brief updateWorld - Ask to simulate one tick of the world.
    ///
    void updateWorld();

private:

    ///
    /// \brief drawGoal - Draw the golf flag and hole.
    /// \param painter
    ///
    void drawGoal( QPainter& painter );

    ///
    /// \brief drawGrid - Draw the grid labels and lines.
    /// \param painter
    ///
    void drawGrid( QPainter& painter );

    ///
    /// \brief drawBall - Draw the golf ball.
    /// \param painter
    ///
    void drawBall( QPainter& painter );

    ///
    /// \brief drawVelocity - Draw the velocity arrows representing wind and golf ball velocity.
    /// \param painter
    ///
    void drawVelocity( QPainter& painter );

    ///
    /// \brief drawObstacles - Draw the obstacles.
    /// \param painter
    ///
    void drawObstacles( QPainter& painter );

    ///
    /// \brief drawLine - Draw a line using Vector2 coordinates.
    /// \param painter
    /// \param startPt - First point on the line.
    /// \param endPt - End point of the line.
    /// \param style - Color and style of line to draw.
    /// \return - Copy of line drawn.
    ///
    QLineF drawLine( QPainter& painter, Vector2 startPt, Vector2 endPt, QPen style);

    ///
    /// \brief drawRect - Draw a rectangle with a top left coordinate and widths/heights.
    /// \param painter
    /// \param topLeftPt - Upper left point of the rectangle.
    /// \param rectSize - Width and height of rectangle.
    /// \param style - Color and style of rectangle outline.
    /// \param fill - Color of rectangle fill.
    /// \return - Copy of rectangle drawn.
    ///
    QRectF drawRect( QPainter& painter, Vector2 topLeftPt, Vector2 rectSize, QPen style, QBrush fill );

    ///
    /// \brief drawTriangle - Draw a triangle with the given three points.
    /// \param painter
    /// \param pt1 - Point 1 of triangle.
    /// \param pt2 - Point 2 of triangle.
    /// \param pt3 - Point 3 of triangle.
    /// \param style - Color and style of triangle outline.
    /// \param fill - Color of triangle fill.
    /// \return - Copy of triangle drawn.
    ///
    QPolygonF drawTriangle( QPainter& painter, Vector2 pt1, Vector2 pt2, Vector2 pt3, QPen style, QBrush fill );

    ///
    /// \brief drawEllipse - Draw an ellipse with the given center and radii.
    /// \param painter
    /// \param center - Center of ellipse.
    /// \param radii - Major and minor radii of ellipse.
    /// \param style - Color and style of ellipse outline.
    /// \param fill - Color of ellipse fill.
    /// \return - Copy of ellipse drawn.
    ///
    QRectF drawEllipse( QPainter& painter, Vector2 center, Vector2 radii, QPen style, QBrush fill );

    ///
    /// \brief drawPolygon
    /// \param painter
    /// \param points
    /// \param style
    /// \param fill
    /// \return
    ///
    QPolygonF drawPolygon( QPainter& painter, QVector<Vector2> points, QPen style, QBrush fill );

    ///
    /// \brief drawText - Draw text starting at the given point.
    /// \param painter
    /// \param point - Point to start drawing text.
    /// \param text - Text to draw.
    /// \param style - Color of text to draw.
    ///
    void drawText( QPainter& painter, Vector2 point, QString text, QPen style );

    ///
    /// \brief drawArrow - Draw arrow with point at the starting position.
    /// \param painter
    /// \param startPt - Position of arrow points.
    /// \param endPt - Position of arrow termination.
    /// \param style - Colorand style of line to draw.
    /// \param fill - Color of arrow fill.
    ///
    void drawArrow( QPainter& painter, Vector2 startPt, Vector2 endPt, QPen style, QBrush fill );
};

#endif // LEVELDISPLAYFORM_H
