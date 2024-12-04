/* Assignment 9: Educational App
 * CS 3505
 * selectleveldialog.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This header file defines the `SelectLevel` class, which provides a dialog
 * interface for users to select and load different game levels. The class
 * includes functionality to display level intros, update the available level
 * count, and signal level selection to other components.
 */

#ifndef SELECTLEVELDIALOG_H
#define SELECTLEVELDIALOG_H

#include <QDialog>

namespace Ui {
class SelectLevel;
}

class SelectLevel : public QDialog
{
    Q_OBJECT

public:
    explicit SelectLevel(QWidget *parent = nullptr);
    ~SelectLevel();
    void showEvent(QShowEvent* event);

private:
    Ui::SelectLevel *ui;
    int gameLevel;

public slots:
    void showLevelIntro( QString title, QString description );
    void updateLevelCount(int count);
private slots:
    void onValueChanged( int level );
    void loadLevel();
signals:
    void loadLevelSignal(int gameLevel);
    void requestLevelIntro( int level );
};

#endif // SELECTLEVELDIALOG_H
