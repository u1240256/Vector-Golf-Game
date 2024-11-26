#include "particle.h"
#include <cstdlib>

Particle::Particle( QPointF position )
    : position( position )
    , lifetime( 1.0f )  // Particles live for 1 second
{
    // Random upward velocity
    velocity = QPointF((std::rand() % 100 - 50) / 50.0f, -(std::rand() % 100) / 50.0f);

    // Initial color of particles
    color = QColor( 255, 255, 0, 255 );
}

void Particle::update( float deltaTime ) {
    position += velocity * deltaTime * 50;
    lifetime -= deltaTime;

    // Fade out over time
    int alpha = static_cast<int>( 255 * ( lifetime / 1.0f ) );
    color.setAlpha(alpha);
}

void Particle::draw( QPainter& painter, float gridSize ) {
    painter.setBrush( color );
    painter.setPen( Qt::NoPen );
    float size = gridSize * 0.2f;
    painter.drawEllipse( position, size, size );
}

bool Particle::isAlive() const {
    return lifetime > 0;
}
