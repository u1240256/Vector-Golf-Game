#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "leveldisplayform.h"
#include "levelsmodel.h"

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

private slots:
    void onSwingButtonClicked();


private:
    Ui::MainWindow *ui;
    void clearLayout(QLayout* layout);
};
#endif // MAINWINDOW_H
