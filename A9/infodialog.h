/* Assignment 9: Educational App
 * CS 3505
 * infodialog.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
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

class InfoDialog : public QDialog
{
    Q_OBJECT

public:
    explicit InfoDialog( QWidget* parent = nullptr );
    ~InfoDialog();

public slots:
    void setTitle( QString title );
    void setDescription( QString description );
    void setTitleAndDescription( QString title, QString description );
    void setDefaultPosition( int xPosition, int yPosition );
    void setDefaultSize( int width, int height );
    void moveToDefaultPosition();
    void scaleToDefaultSize();
    void returnToDefaultPositionAndSize();

private:
    Ui::InfoDialog *ui;
    QPoint defaultPosition;
    QSize defaultSize;
};

#endif // INFODIALOG_H
