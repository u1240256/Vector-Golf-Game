#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "leveldisplayform.h"
#include "levelsmodel.h"
#include "selectleveldialog.h"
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
    void setGravityWidget( Vector2 entries, bool visible, bool editable );
    void setWindWidget( Vector2 entries, bool visible, bool editable );
    void setGlobalTransformationWidget( Matrix2x2 entries, bool visible, bool editable );
    void setTransformationWidget( QVector<Vector2> entries, TransformationMode mode, bool editable );
    void getLevelIntro( int index );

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
};
#endif // MAINWINDOW_H
