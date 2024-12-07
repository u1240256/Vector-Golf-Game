/* Assignment 9: Educational App
 * CS 3505
 * windialog.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This header file defines the `WinDialog` class, which provides a dialog
 * interface to indicate that the user has beaten a level with some
 * information about the level.
 */
#ifndef WINDIALOG_H
#define WINDIALOG_H

#include <QDialog>

namespace Ui {
class WinDialog;
}

class WinDialog : public QDialog
{
    Q_OBJECT

public:
    explicit WinDialog(QWidget *parent = nullptr);
    ~WinDialog();

public slots:
    ///
    /// \brief onLevelComplete - Actions to take when a level is completed.
    /// \param levelName - Name of level that was just completed.
    /// \param score - Score on level that was just completed.
    /// \param bestScore - Best score on level that was just completed.
    /// \param par - Par of level that was just completed.
    ///
    void onLevelComplete( QString levelName, int score, int bestScore, int par );

    ///
    /// \brief requestNextLevel - Ask level model to load next level.
    ///
    void requestNextLevel();

    ///
    /// \brief requestRetry - Ask level model to reload current level.
    ///
    void requestRetry();

signals:
    ///
    /// \brief nextLevel - Ask level model to load next level.
    ///
    void nextLevel();

    ///
    /// \brief retryLevel - Ask level model to reload current level.
    ///
    void retryLevel();

private:
    Ui::WinDialog *ui;
};

#endif // WINDIALOG_H
