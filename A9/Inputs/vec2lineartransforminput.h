/* Assignment 9: Educational App
 * CS 3505
 * vec2lineartransforminput.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This header file defines the `Vec2LinearTransformInput` class, which allows
 * users to interact with a vector and apply a linear transformation to it using
 * a 2x2 matrix. The class extends `AbstractVectorInput` and provides methods
 * for setting and retrieving the pre-transformed vector and transformation
 * matrix entries, as well as handling user input updates and validations.
 */


#ifndef VEC2LINEARTRANSFORMINPUT_H
#define VEC2LINEARTRANSFORMINPUT_H

#include "GolfMath/Matrix2x2.h"
#include "abstractvectorinput.h"
#include <QWidget>

namespace Ui {
class Vec2LinearTransformInput;
}

class Vec2LinearTransformInput : public QWidget, public AbstractVectorInput
{
    Q_OBJECT

public:
    ///
    /// \brief Vec2LinearTransformInput - Creates a Vec2LinearTransformInput
    /// \param parent - The parent widget of this widget
    ///
    explicit Vec2LinearTransformInput( QWidget* parent = nullptr );

    ///
    /// frees allocated resources
    ~Vec2LinearTransformInput();

    ///
    /// \return the result of transforming the inputted vector with the inputted matrix
    ///
    Vector2 getVector();

    ///
    /// \brief setPreTransformedVector - Set the uneditable vector that is transformed
    ///        by the editable transformation matrix
    /// \param preTransformedVector - New contents of the vector
    ///
    void setPreTransformedVector( Vector2 preTransformedVector );

    ///
    /// \brief setTransformationMatrixEntries - Set the editable transformation matrix
    /// \param matrixEntries - New contens of the matrix
    ///
    void setTransformationMatrixEntries( Matrix2x2 matrixEntries );

private slots:
    ///
    /// \brief updateUserVector - helper method that evalues and displays
    ///        the result of transforming the inputted vector with the
    ///        inputted matrix
    ///
    void updateUserVector();

signals:
    void vectorContentsChanged();

private:
    Ui::Vec2LinearTransformInput* ui;
    bool preTransformedVectorIsSet = false;
    ///
    /// \throw an InvalidExpressionException if the currently inputted matrix
    ///        contains an invalid formula.
    ///
    void throwExceptionIfMatrixInvalid();
};

#endif // VEC2LINEARTRANSFORMINPUT_H
