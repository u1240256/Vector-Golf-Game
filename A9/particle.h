#ifndef PARTICLE_H
#define PARTICLE_H

#include <QPointF>
#include <QColor>
#include <QPainter>

class Particle {
public:
    Particle(QPointF position);

    void update(float deltaTime);
    void draw(QPainter& painter, float gridSize);

    bool isAlive() const;

private:
    QPointF position;
    QPointF velocity;
    float lifetime;
    QColor color;
};

#endif // PARTICLE_H
