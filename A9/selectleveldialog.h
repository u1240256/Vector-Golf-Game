/* Assignment 9: Educational App
 * CS 3505
 * selectleveldialog.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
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
    explicit SelectLevel( QWidget *parent = nullptr );
    ~SelectLevel();

    ///
    /// \brief showEvent - everytime spinbox changes, it changes the information it is showing.
    /// \param event - spinbox value changes
    ///
    void showEvent( QShowEvent* event );

private:

    ///
    /// \brief ui - qDialog box UI
    ///
    Ui::SelectLevel *ui;

    ///
    /// \brief gameLevel - selecting level
    ///
    int gameLevel;

public slots:
    ///
    /// \brief showLevelIntro got signal from the mainwindow with level's introduction.
    /// \param title - selecting level's title.
    /// \param description - selecting level's description.
    ///
    void showLevelIntro( QString title, QString description );

    ///
    /// \brief updateLevelCount Updates dialog's spinbox's max value
    /// \param count - level's count
    ///
    void updateLevelCount( int count );
private slots:

    ///
    /// \brief onValueChanged - emits requestLevelIntro signal
    /// \param level - level number
    ///
    void onValueChanged( int level );

    ///
    /// \brief loadLevel - loads selected level
    ///
    void loadLevel();
signals:

    ///
    /// \brief loadLevelSignal - requests loadLevel method in levelModel
    /// \param gameLevel - level number
    ///
    void loadLevelSignal(int gameLevel);

    ///
    /// \brief requestLevelIntro - requests spinbox value numbered level's intro
    /// \param level
    ///
    void requestLevelIntro( int level );
};

#endif // SELECTLEVELDIALOG_H
