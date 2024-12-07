/* Assignment 9: Educational App
 * CS 3505
 * vec2comboinput.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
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
    ///
    /// \brief Vec2ComboInput - Creates a Vec2ComboInput
    /// \param parent - The parent widget of this widget
    ///
    explicit Vec2ComboInput( QWidget* parent = nullptr );

    ///
    /// frees allocated resources
    ~Vec2ComboInput();

    ///
    /// \return The result of the linear combination currently inputted
    ///
    Vector2 getVector();

    ///
    /// \brief setupVectors - Set the entries of the uneditable vectors
    ///        in the linear combination.
    /// \param leftVector - The vector that appears in the left term of the combination
    /// \param rightVector - The vector that appears in the right term of the combination
    ///
    void setupVectors( Vector2 leftVector, Vector2 rightVector );

private slots:
    ///
    /// \brief updatePlayerVector - helper method that evalues and displays
    ///        the result of the linear combination currently inputted
    ///
    void updatePlayerVector();

signals:
    void vectorContentsChanged();

private:
    Ui::Vec2ComboInput *ui;
    bool vectorsHaveBeenSetup = false;

};

#endif // VEC2COMBOINPUT_H
