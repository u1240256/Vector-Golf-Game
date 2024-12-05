/* Assignment 9: Educational App
 * CS 3505
 * mainwindow.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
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
#include "directionmagnitudedisplay.h"
#include "infodialog.h"
#include "windialog.h"
#include "mainmenuform.h"

#include "vector2input.h"
#include "matrix2x2input.h"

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
    void setGravityWidget( Vector2 entries, bool visible, bool editable );
    void setWindWidget( Vector2 entries, bool visible, bool editable );
    void setGlobalTransformationWidget( Matrix2x2 entries, bool visible, bool editable, double minDet, double maxDet );
    void setTransformationWidget( QVector<Vector2> entries, TransformationMode mode, bool editable );
    void getLevelIntro( int index );
    void displayInfo( QString title, QString description );
    void displayInfo();
    void onLevelCompleted();

private slots:
    void onResetButtonClicked();
    void swingIfInputsValid();
    void onSelectButtonClicked();
    void onSwingButtonClicked();


signals:
    void resetBallPosition();
    void swing();
    void resetTriggered();
    void swingButtonClicked();
    void showLevelIntro(  QString title , QString description );

private:
    Ui::MainWindow *ui;
    directionmagnitudedisplay *directionMagnitudeDisplayWidget;
    LevelDisplayForm* levelDisplayForm;
    LevelsModel* levelsModel;
    SelectLevel* selectLevelDialog;
    InfoDialog infoDialog;
    WinDialog winDialog;
    MainMenuForm mainMenuForm;
    void resizeEvent( QResizeEvent* );
    void moveEvent( QMoveEvent* );
    static const QString PROGRAM_TITLE;
    static const QString WELCOME_MESSAGE;
    static const float INFO_DIALOG_RATIO;
};
#endif // MAINWINDOW_H
