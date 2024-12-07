/* Assignment 9: Educational App
 * CS 3505
 * mainmenuform.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/5/24
 *
 * This header file defines the `MainMenuForm` class, which provides a form
 * designed for to introduce the user to the application without overwhelming
 * them. In doing so, it gives the user only 3 options to choose from.
 */
#ifndef MAINMENUFORM_H
#define MAINMENUFORM_H

#include <QWidget>

namespace Ui {
class MainMenuForm;
}

class MainMenuForm : public QWidget
{
    Q_OBJECT

public:
    explicit MainMenuForm(QWidget *parent = nullptr);
    ~MainMenuForm();

signals:
    ///
    /// \brief goToPlayingZone - Signals to show the playing field of the game
    ///
    void goToPlayingZone();
    ///
    /// \brief popUpSelectLevels - Signals to pop up the select levels dialog
    ///
    void popUpSelectLevels();
    ///
    /// \brief exitGame - Signals for the project to close
    ///
    void exitGame();

private:
    Ui::MainMenuForm *ui;
};

#endif // MAINMENUFORM_H
