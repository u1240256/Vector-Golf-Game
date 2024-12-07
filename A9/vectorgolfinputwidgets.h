/* Assignment 9: Educational App
 * CS 3505
 * vectorgolfinputwidgets.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This header file defines the `VectorGolfInputWidgets` class, which provides
 * a flexible UI for managing vector and matrix inputs associated with gameplay
 * mechanics such as swing vectors, gravity, wind, and global transformations.
 * It supports different modes for vector input, including linear combination
 * and matrix transformations, and offers validation functionality for user inputs.
 * The class handles user interaction, signal emissions for input changes, and
 * input validation with error feedback.
 */


#ifndef VECTORGOLFINPUTWIDGETS_H
#define VECTORGOLFINPUTWIDGETS_H

#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"
#include "Inputs/abstractvectorinput.h"
#include "Inputs/vector2input.h"
#include "Inputs/matrix2x2input.h"
#include <QLabel>
#include <QWidget>

namespace Ui {
class VectorGolfInputWidgets;
}

class VectorGolfInputWidgets : public QWidget
{
    Q_OBJECT

public:
    explicit VectorGolfInputWidgets(QWidget *parent = nullptr);
    ~VectorGolfInputWidgets();

    ///
    /// \brief enableLinearComboSwingVector - Sets the vector input mode of the
    ///        swing vector to linear combo mode. This mode lets the user input two
    ///        scalars that will each be applied to a different base vector. The sum
    ///        of both scalar-vector products is the user's input vector. Vectors cannot
    ///        be directly edited by the user in this mode.
    /// \param leftBaseVector - The vector that will appear in the left scalar-vector product
    ///        of the linear combination.
    /// \param rightBaseVector - The vector that will appear in the right scalar-vector product
    ///        of the linear combination.
    ///
    void enableLinearComboSwingVector( Vector2 leftBaseVector, Vector2 rightBaseVector );

    ///
    /// \brief enableBasicSwingVector - Sets the vector input mode of the swing vector
    ///        to basic mode. This mode lets the user directly edit one 2-dimensional
    ///        vector input.
    /// \param isEditable - Whether or not the swing vector can be editted by the user
    /// \param initialEntries - The initial entries of the editable vector input. Both
    ///        entries are zero by default.
    ///
    void enableBasicSwingVector( bool isEditable = true, Vector2 initialEntries = Vector2( 0, 0 ) );

    ///
    /// \brief enableLinearTransformSwingVector - Sets the vector input mode of the swing
    ///        vector to linear transformation mode. This mode lets the user directly edit
    ///        one 2x2 matrix input, which will be applied to an uneditable vector to produce
    ///        the user's input vector. Vectors cannot be directly edited by the user in this
    ///        mode.
    /// \param vector - The uneditable vector that the user's chosen matrix will be applied to
    ///        to produce the user's input vector
    /// \param initialMatrixEntries - The initial entries of the editable matrix input. By default,
    ///        these entries resemble those of the identity matrix.
    ///
    void enableLinearTransformSwingVector( Vector2 vector, Matrix2x2 initialMatrixEntries = Matrix2x2( Vector2( 1, 0 ), Vector2( 0, 1 ) ) );

    ///
    /// \brief enableGravityVector - Displays a vector input associated with gravity.
    ///        By default, the vector input can be editted by the user, but it can be
    ///        set to be uneditable.
    /// \param isEditable - Whether or not the gravity vector input can be editted by the
    ///        user. True by default.
    /// \param initialEntries - The initial entries of the gravity vector input.
    ///
    void enableGravityVector( bool isEditable = true, Vector2 initialEntries = Vector2( 0, 0 ) );

    ///
    /// \brief disableGravityVector - Removes the gravity vector input from the UI.
    ///
    void disableGravityVector();

    ///
    /// \brief setGravityVectorEditable - If the gravity vector input is enabled, makes it
    ///        editable or uneditable.
    /// \param isEditable - Whether or not the gravity vector input can be editted by the user.
    ///
    void setGravityVectorEditable( bool isEditable );

    ///
    /// \brief setGravityVectorEntries - Sets the entries of the gravity input vector.
    /// \param entries - The new entries of the gravity input vector.
    ///
    void setGravityVectorEntries( Vector2 entries );

    ///
    /// \brief enableWindVector - Displays a vector input associated with wind.
    ///        By default, the vector input can be editted by the user, but it can be
    ///        set to be uneditable.
    /// \param isEditable - Whether or not the wind vector input can be editted by the
    ///        user. True by default.
    /// \param initialEntries - The initial entries of the wind vector input.
    ///
    void enableWindVector( bool isEditable = true, Vector2 initialEntries = Vector2( 0, 0 ) );

    ///
    /// \brief disableWindVector - Removes the wind vector input from the UI.
    ///
    void disableWindVector();

    ///
    /// \brief setWindVectorEditable - If the wind vector input is enabled, makes it
    ///        editable or uneditable.
    /// \param isEditable - Whether or not the wind vector input can be editted by the user.
    ///
    void setWindVectorEditable( bool isEditable );

    ///
    /// \brief setWindVectorEntries - Sets the entries of the wind input vector.
    /// \param entries - The new entries of the wind vector input.
    ///
    void setWindVectorEntries( Vector2 entries );

    ///
    /// \brief enableObstacleTransformMatrix - Displays a matrix input associated with
    ///        a trasnformation on global space. By default, the matrix input can be
    ///        editted by the user, but it can be set to be uneditable.
    /// \param isEditable - Whether or not the global transform matrix input can be
    ///        editted by the user. True by default.
    /// \param initialEntries - The initial entries of the global transform matrix input.
    ///        Be default, these entries resemble those of the identity matrix.
    /// \param minDetMagnitude - The minimum magnitude of this matrix's determinant.
    ///        This is 1.0 by default.
    /// \param maxDetMagnitude - The maximum magnitude of this matrix's determinant.
    ///        If this value is less than minDetMagnitude, no maximum will be enforced. By default,
    ///        this value is -1.0, meaning no maximum is enforced.
    ///
    void enableObstacleTransformMatrix( bool isEditable = true, Matrix2x2 initialEntries = Matrix2x2( Vector2( 1, 0 ), Vector2( 0, 1 ) ),
                                      double minDetMagnitude = 1.0, double maxDetMagnitude = -1.0 );

    ///
    /// \brief disableObstacleTransformMatrix - Removes the global transform matrix
    ///        input from the UI.
    ///
    void disableObstacleTransformMatrix();

    ///
    /// \brief setObstacleTransformMatrixEditable - If the global transform matrix input is
    ///        enabled, makes it editable or uneditable.
    /// \param isEditable - Whether or not the global transform matrix input can be editted
    ///        by the user.
    ///
    void setObstacleTransformMatrixEditable( bool isEditable );

    ///
    /// \brief setObstacleTransformMatrixEntries - Sets the entries of the global transfrom matrix input.
    /// \param entries - The new entries of the global transform matrix input.
    ///
    void setObstacleTransformMatrixEntries( Matrix2x2 entries );

    ///
    /// \brief getSwingVector - Returns the current entries of the swing vector input.
    /// \return - A Vector2 object containing the current entries of the swing vector input.
    /// \throws - An InvalidExpressionException if the swing vector input contains invalid
    ///           formula entries. Check whether this method will throw an exception with
    ///           the validateSwingVectorInput or validateAllInputs methods.
    ///
    Vector2 getSwingVector();

    ///
    /// \brief getGravityVector - Returns the current entries of the gravity vector input.
    /// \return - A Vector2 object containing the current entries of the gravity vector input.
    /// \throws - An InvalidExpressionException if the gravity vector input contains invalid
    ///           formula entries. Check whether this method will throw an exception with
    ///           the validateGravityVectorInput or validateAllInputs methods.
    ///
    Vector2 getGravityVector();

    ///
    /// \brief getWindVector - Returns the current entries of the wind vector input.
    /// \return - A Vector2 object containing the current entries of the wind vector input.
    /// \throws - An InvalidExpressionException if the swing vector input contains invalid
    ///           formula entries. Check whether this method will throw an exception with
    ///           the validateWindVectorInput or validateAllInputs methods.
    ///
    Vector2 getWindVector();

    ///
    /// \brief getSwingVector - Returns the current entries of the global transform matrix input.
    /// \return - A Vector2 object containing the current entries of the global transform matrix input.
    /// \throws - An InvalidExpressionException if the matrix vector input contains invalid
    ///           formula entries. Check whether this method will throw an exception with
    ///           the validateObstacleTransformMatrixInput or validateAllInputs methods.
    ///
    Matrix2x2 getObstacleTransformMatrix();

    ///
    /// \brief validateSwingVectorInput - Checks whether the swing vector input contains
    ///        valid entries. If any entry is invalid, an error message will be displayed to
    ///        the user.
    /// \return True if the swing vector input contains valid entries. Otherwise, false.
    ///
    bool validateSwingVectorInput();

    ///
    /// \brief validateGravityVectorInput - Checks whether the gravity vector input contains
    ///        valid entries. If any entry is invalid, an error message will be displayed to
    ///        the user.
    /// \return True if the gravity vector input contains valid entries. Otherwise, false.
    ///
    bool validateGravityVectorInput();

    ///
    /// \brief validateWindVectorInput - Checks whether the wind vector input contains
    ///        valid entries. If any entry is invalid, an error message will be displayed to
    ///        the user.
    /// \return True if the wind vector input contains valid entries. Otherwise, false.
    ///
    bool validateWindVectorInput();

    ///
    /// \brief validateObstacleTransformMatrixInput - Checks whether the global transform matrix
    ///        input contains valid entries. If any entry is invalid, an error message will be
    ///        displayed to the user.
    /// \return True if the global transform matrix input contains valid entries. Otherwise, false.
    ///
    bool validateObstacleTransformMatrixInput();

    ///
    /// \brief validateAllInputs - Checks whether all inputs contain valid entries. If an entry is
    ///        invalid, an error message will be displayed to the user.
    /// \return True if all inputs contain valid entries. Otherwise, false.
    ///
    bool validateAllInputs();

signals:
    void swingVectorChanged( Vector2 swingVector );
    void gravityVectorChanged( Vector2 gravityVector );
    void windVectorChanged( Vector2 windVector );
    void obstacleTransformMatrixChanged( Matrix2x2 obstacleTransformMatrix );

private:
    Ui::VectorGolfInputWidgets* ui;
    AbstractVectorInput* activeSwingVectorInput;
    ///
    /// \brief enableVectorInput - Enables a vector input
    /// \param input - The vector input to enable
    /// \param inputLabel - The label associated with the vector input being enabled
    /// \param isEditable - Whether or not the vector input is editable by the user
    /// \param initialEntries - The initial entries of the vector input
    ///
    void enableVectorInput( Vector2Input* input, QLabel* inputLabel, bool isEditable, Vector2 initialEntries );

    ///
    /// \brief enableMatrixInput - Enables a matrix input
    /// \param input - The matrix input to enable
    /// \param inputLabel - The label associated with the matrix input being enabled
    /// \param isEditable - Whether or not the matrix input is editable by the user
    /// \param initialEntries - The initial entries of the matrix input
    /// \param validDetMagnitudeRange - A range for which the inputted matrix's determinant magnitude
    ///        is considered valid
    ///
    void enableMatrixInput( Matrix2x2Input* input, QLabel* inputLabel, bool isEditable, Matrix2x2 initialEntries, Vector2 validDetMagnitudeRange );

    ///
    /// \brief disableInput - Disable a vector or matrix input
    /// \param input - The vector or matrix input to disable
    /// \param inputLabel - The label associated with the input
    ///
    void disableInput( QWidget* input, QLabel* inputLabel );

    ///
    /// \brief validateVectorInput - Checks whether a vector input contains
    ///        valid entries. If any entry is invalid, an error message will be displayed to
    ///        the user.
    /// \param vectorInput - The vector input to validate
    /// \return True if the vector input contains valid entries. Otherwise, false.
    ///
    bool validateVectorInput( AbstractVectorInput* vectorInput );

    ///
    /// \brief validateMatrixInput - Checks whether a matrix input contains
    ///        valid entries. If any entry is invalid, an error message will be displayed to
    ///        the user.
    /// \param matrixInput - The matrix input to validate
    /// \return True if the matrix input contains valid entries. Otherwise, false.
    ///
    bool validateMatrixInput( Matrix2x2Input* matrixInput );

    ///
    /// \brief processSwingVectorChange - Called when the contents of a swing vector changes.
    ///        If the changed swing vector is the currently active swing vector and if it contains
    ///        valid entries, emits the swingVectorChanged signal.
    /// \param changedSwingVector - The swing vector that changed
    ///
    void processSwingVectorChange( AbstractVectorInput* changedSwingVector );

    ///
    /// \brief notifyGravityVectorChanged - If the gravity vector contains valid entries,
    ///        emits the gravityVectorChanged signal.
    ///
    void notifyGravityVectorChanged();

    ///
    /// \brief notifyWindVectorChanged - If the wind vector contains valid entries, emits
    ///        the windVectorChanged signal
    ///
    void notifyWindVectorChanged();

    ///
    /// \brief notifyObstacleTransformMatrixChanged - If the obstacle transform matrix
    ///        contains valid entries, emits the obstacleTransformMatrixChanged signal.
    ///
    void notifyObstacleTransformMatrixChanged();
};

#endif // VECTORGOLFINPUTWIDGETS_H
