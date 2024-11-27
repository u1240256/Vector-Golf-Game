#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "leveldisplayform.h"
#include "levelsmodel.h"
#include "directionmagnitudedisplay.h"

#include "vector2input.h"
#include "matrix2x2input.h"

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
    void onVectorChanged();

private slots:
    void onResetButtonClicked();

    void onSwingButtonClicked();

signals:
    void vectorComputed( Vector2 golfBallVelocity );
    void sendCurrentVector( Vector2 currentVector );
    void resetBallPosition();
    void resetTriggered();

private:
    Ui::MainWindow *ui;
    directionmagnitudedisplay *directionMagnitudeDisplayWidget;
    LevelDisplayForm* levelDisplayForm;
    LevelsModel* levelsModel;
};
#endif // MAINWINDOW_H
