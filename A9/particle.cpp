/* Assignment 9: Educational App
 * CS 3505
 * particle.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 * This source file defines the `Particle` class, which
 * represents a single particle in a particle system. We will
 * update the state of particles when the ball enters the hole.
 * Particles are used to simulate visual effects.
 */

#include "particle.h"
#include <cstdlib>
#include <QDebug>

// Constructor for Particle class
Particle::Particle( QPointF position )
    : position( position )
    , lifetime( 1.0f )  // Particles live for 1 second
{
    // Random upward velocity
    velocity = QPointF((std::rand() % 100 - 50) / 50.0f, -(std::rand() % 100) / 50.0f);

    // Initial color of particles
    color = QColor( 255, 255, 0, 255 );
}

// Updates the particle's state over time.
void Particle::update( float deltaTime ) {
    position += velocity * deltaTime * 50;
    lifetime -= deltaTime;

    // Fade out over time
    int alpha = static_cast<int>( 255 * ( lifetime / 0.5f ) );
    if(alpha>=0 && alpha <=255){
        color.setAlpha(alpha);
    }
}

// Draw the particles on the screen
void Particle::draw( QPainter& painter, float gridSize ) {
    painter.setBrush( color );
    painter.setPen( Qt::NoPen );

    // Particle size is proportional to grid size
    float size = gridSize * 0.2f;

    // Draw a circle
    painter.drawEllipse( position, size, size );
}

// Determine if the particle is "Alive".
// Dead particles will no longer be updated or drawn.
bool Particle::isAlive() const {
    return lifetime > 0;
}
