/* Assignment 9: Educational App
 * CS 3505
 * particle.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 * This header file defines the `Particle` class, which
 * represents a single particle in a particle system. We will
 * update the state of particles when the ball enters the hole.
 */

#ifndef PARTICLE_H
#define PARTICLE_H

#include <QPointF>
#include <QColor>
#include <QPainter>

class Particle {
public:
    ///
    /// \brief Consturctor of Particle class
    /// \param position The initial position of the particle as a QPointF.
    ///
    Particle(QPointF position);

    ///
    /// \brief update Updates the particle's state over time.
    /// \param deltaTime The time step for the update, in seconds.
    ///
    void update(float deltaTime);

    ///
    /// \brief draw Draws the particle on the screen.
    /// \param painter A QPainter object used for rendering the particle.
    /// \param gridSize The size of the grid, used for scaling the particle's position.
    ///
    void draw(QPainter& painter, float gridSize);

    ///
    /// \brief isAlive Checks if the particle is still alive.
    /// \return True if the particle is alive, false otherwise.
    ///
    bool isAlive() const;

private:
    // The current position of the particle
    QPointF position;

    // The current velocity of the particle
    QPointF velocity;

    // The remaining lifetime of the particle, in seconds.
    float lifetime;

    // The color of the particle
    QColor color;
};

#endif // PARTICLE_H
