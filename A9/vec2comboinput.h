/* Assignment 9: Educational App
 * CS 3505
 * vec2comboinput.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This header file defines the `Vec2ComboInput` class, which allows users to
 * input and interact with two vectors, combining them into a single resultant
 * vector.
 */


#ifndef VEC2COMBOINPUT_H
#define VEC2COMBOINPUT_H

#include "GolfMath/Vector2.h"
#include "abstractvectorinput.h"
#include <QWidget>

namespace Ui {
class Vec2ComboInput;
}

class Vec2ComboInput : public QWidget, public AbstractVectorInput
{
    Q_OBJECT

public:
    explicit Vec2ComboInput( QWidget* parent = nullptr );
    ~Vec2ComboInput();
    Vector2 getVector();
    void setVectors( Vector2 leftVector, Vector2 rightVector );

private slots:
    void updatePlayerVector();

signals:
    void vectorContentsChanged();

private:
    Ui::Vec2ComboInput *ui;
    bool vectorsHaveBeenSetup = false;
    void throwExceptionIfEntriesInvalid();

};

#endif // VEC2COMBOINPUT_H
