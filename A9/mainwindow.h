/* Assignment 9: Educational App
 * CS 3505
 * mainwindow.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This header file defines the `MainWindow` class, which serves as the primary
 * user interface for the educational app. It integrates multiple components.
 * The class also manages signals and slots to coordinate
 * between UI elements and application logic.
 */


#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "leveldisplayform.h"
#include "levelsmodel.h"
#include "selectleveldialog.h"
#include "infodialog.h"
#include "windialog.h"
#include "mainmenuform.h"
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow( LevelDisplayForm* levelDisplayForm, LevelsModel* levelsModel, QWidget *parent = nullptr );
    ~MainWindow();

public slots:
    ///
    /// \brief setGravityWidget - Set the entries of the gravity widget.
    /// \param entries - Entries to set in gravity widget.
    /// \param visible - Whether the gravity widget should be visible.
    /// \param editable - Whether the gravity widget should be editable.
    ///
    void setGravityWidget( Vector2 entries, bool visible, bool editable );

    ///
    /// \brief setWindWidget - Set the entries of the wind widget.
    /// \param entries - Entries to set in wind widget.
    /// \param visible - Whether the wind widget should be visible.
    /// \param editable - Whether the wind widget should be editable.
    ///
    void setWindWidget( Vector2 entries, bool visible, bool editable );

    ///
    /// \brief setGlobalTransformationWidget - Set the entries of the object transformation widget.
    /// \param entries - Entries to set in object transformation widget.
    /// \param visible - Whether the object transformation widget should be visible.
    /// \param editable - Whether the object transformation widget should be editable.
    /// \param minDet - The minimum allowed determinant for the object transformation matrix.
    /// \param maxDet - The maximum allowed determinant for the object transformation matrix.
    ///
    void setGlobalTransformationWidget( Matrix2x2 entries, bool visible, bool editable, double minDet, double maxDet );

    ///
    /// \brief setTransformationWidget - Set the entries of the swing input.
    /// \param entries - Entries to set in swing input.
    /// \param mode - Mode that user should use to set input.
    /// \param editable - Whether the swing input should be editable.
    ///
    void setTransformationWidget( QVector<Vector2> entries, TransformationMode mode, bool editable );

    ///
    /// \brief getLevelIntro - Get the introduction for the current level.
    /// \param index - Index of level to get introduction of. (Indexed 1..n)
    ///
    void getLevelIntro( int index );

    ///
    /// \brief displayInfo - Tell information dialog to display info about the current level.
    /// \param title - Title of the current level.
    /// \param description - Description of the current level.
    ///
    void displayInfo( QString title, QString description );

    ///
    /// \brief displayInfo - Tell information dialog to display info last displayed.
    ///
    void displayInfo();

    ///
    /// \brief onLevelCompleted - Actions to take when a level is completed.
    ///
    void onLevelCompleted();

private slots:
    ///
    /// \brief swingIfInputsValid - Apply a force to the ball if inputs have been validated.
    ///
    void swingIfInputsValid();

    ///
    /// \brief onResetButtonClicked - Actions to take when the reset button is clicked.
    ///
    void onResetButtonClicked();

    ///
    /// \brief onSelectButtonClicked - Actions to take when the select button is clicked.
    ///
    void onSelectButtonClicked();

    ///
    /// \brief onSwingButtonClicked -
    ///
    void onSwingButtonClicked();


signals:
    ///
    /// \brief resetBallPosition - Ask the model to reset the ball's position.
    ///
    void resetBallPosition();

    ///
    /// \brief swing - Ask the model to swing at the ball.
    ///
    void swing();

    ///
    /// \brief resetTriggered - Tell the model that a reset should occur.
    ///
    void resetTriggered();

    ///
    /// \brief swingButtonClicked - Tell other models that the swing button was clicked.
    ///
    void swingButtonClicked();

    ///
    /// \brief showLevelIntro - Tell the info dialog to show the level intro.
    /// \param title - Level title to show.
    /// \param description - Level description to show.
    ///
    void showLevelIntro(  QString title , QString description );

private:
    Ui::MainWindow *ui;
    LevelDisplayForm* levelDisplayForm;
    LevelsModel* levelsModel;
    SelectLevel* selectLevelDialog;
    InfoDialog infoDialog;
    WinDialog winDialog;
    MainMenuForm mainMenuForm;
    static const QString PROGRAM_TITLE;
    static const QString WELCOME_MESSAGE;
    static const float INFO_DIALOG_RATIO;

    ///
    /// \brief resizeEvent - Resize the info dialog
    ///        when this window changes size
    ///
    void resizeEvent( QResizeEvent* );

    ///
    /// \brief moveEvent - Move the info dialog
    ///        when this window moves
    ///
    void moveEvent( QMoveEvent* );
};
#endif // MAINWINDOW_H
