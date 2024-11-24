/* Assignment 9: Educational App
 * CS 3505
 * leveldisplayform.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 */
#ifndef LEVELDISPLAYFORM_H
#define LEVELDISPLAYFORM_H

#include <QWidget>
#include <QTimer>
#include "GolfMath/Vector2.h"

namespace Ui {
class LevelDisplayForm;
}

class LevelDisplayForm : public QWidget
{
    Q_OBJECT

public:
    explicit LevelDisplayForm(QWidget *parent = nullptr);
    ~LevelDisplayForm();

    void paintEvent(QPaintEvent* paintEvent);

public slots:
    void updateLevelDisplayPositions( Vector2 golfBallPosition, Vector2 goalHolePosition );

    void levelCompleted();

signals:
    void updateWorld( int levelIndex );

private:
    Ui::LevelDisplayForm *ui;
    QTimer timer;
    int gridSize;

    Vector2 ballPosition;
    Vector2 goalPosition;

    void drawGrid( QPainter& painter, int levelHeight, int levelWidth );

    float waveOffset = 0.0f;
    float waveAmplitude = 0.2f;
    float waveFrequency = 1.0f;
};

#endif // LEVELDISPLAYFORM_H
