/* Assignment 9: Educational App
 * CS 3505
 * directionmagnitudedisplay.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 * This header file defines the `directionmagnitudedisplay` class, which is a
 * custom QDialog responsible for displaying the direction and magnitude
 * of a vector. The class provides functionality to update the displayed
 * values based on a given velocity vector.
 */

#ifndef DIRECTIONMAGNITUDEDISPLAY_H
#define DIRECTIONMAGNITUDEDISPLAY_H

#include <QDialog>

#include "GolfMath/Vector2.h"

namespace Ui {
class directionmagnitudedisplay;
}

class directionmagnitudedisplay : public QDialog
{
    Q_OBJECT

public:
    ///
    /// \brief Constructor for directionmagnitudedisplay.
    /// \param parent Pointer to the parent widget. Defaults to `nullptr`.
    ///
    explicit directionmagnitudedisplay(QWidget *parent = nullptr);

    ///
    /// \brief Destructor for directionmagnitudedisplay.
    ///
    ~directionmagnitudedisplay();

    ///
    /// \brief updateValues Updates the displayed values with a given velocity vector.
    /// \param velocity A `Vector2` object representing the velocity.
    ///
    void updateValues(Vector2 velocity);

private:
    ///
    /// \brief ui Pointer to the UI instance for managing the dialog components.
    ///
    Ui::directionmagnitudedisplay *ui;
};

#endif // DIRECTIONMAGNITUDEDISPLAY_H
