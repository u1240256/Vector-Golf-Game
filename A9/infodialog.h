/* Assignment 9: Educational App
 * CS 3505
 * infodialog.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This header file defines the `InfoDialog` class, which is a custom QDialog
 * used to display informational content, such as a title and description.
 * It provides methods for dynamically setting and updating the displayed
 * information.
 */

#ifndef INFODIALOG_H
#define INFODIALOG_H

#include <QDialog>

namespace Ui {
class InfoDialog;
}

///
/// \brief The InfoDialog class - A custom dialog for presenting information
///        that contains a title and description to the user.
///
class InfoDialog : public QDialog
{
    Q_OBJECT

public:
    ///
    /// \brief InfoDialog - Creates a new InfoDialo widget
    /// \param parent - The parent widget of this widget
    ///
    explicit InfoDialog( QWidget* parent = nullptr );

    ///
    /// Frees allocated resources
    ~InfoDialog();

public slots:
    ///
    /// \brief setTitle - Sets the title displayed on this dialog
    /// \param title - The title to display on this dialog
    ///
    void setTitle( QString title );

    ///
    /// \brief setDescription - Sets the description displayed on this dialog
    /// \param description - The description to display on this dialog
    ///
    void setDescription( QString description );

    ///
    /// \brief setTitleAndDescription - Sets the title and description
    ///        to display on this dialog
    /// \param title - the title to display on this dialog
    /// \param description - the description to display on this dialog
    ///
    void setTitleAndDescription( QString title, QString description );

    ///
    /// \brief setDefaultPosition - Sets the default position of this dialog
    /// \param xPosition - The default horizontal position of this dialog
    /// \param yPosition - The default vertical position of this dialog
    ///
    void setDefaultPosition( int xPosition, int yPosition );

    ///
    /// \brief setDefaultSize - Sets the default size of this dialog
    /// \param width - The default width of this dialog
    /// \param height - The default height of this dialog
    ///
    void setDefaultSize( int width, int height );

    ///
    /// \brief moveToDefaultPosition - Moves this dialog to its default position
    ///
    void moveToDefaultPosition();

    ///
    /// \brief scaleToDefaultSize - Scales this dialog to its default size
    ///
    void scaleToDefaultSize();

    ///
    /// \brief returnToDefaultPositionAndSize - Moves this dialog to its default position
    ///        and scales this dialog to its default size.
    ///
    void returnToDefaultPositionAndSize();

private:
    Ui::InfoDialog *ui;
    QPoint defaultPosition;
    QSize defaultSize;
};

#endif // INFODIALOG_H
