/* Assignment 9: Educational App
 * CS 3505
 * customlineedit.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: ...
 *
 * This header file defines the `CustomLineEdit` class, which extends the functionality
 * of the standard QLineEdit widget in Qt. It provides additional features, such as
 * setting custom styles for focus and read-only states.
 */

#ifndef CUSTOMLINEEDIT_H
#define CUSTOMLINEEDIT_H

#include <QLineEdit>
#include <QWidget>

namespace Ui {
class CustomLineEdit;
}

class CustomLineEdit : public QLineEdit
{
public:
    explicit CustomLineEdit( QWidget* parent = nullptr );
    void setStyleSheet( const QString& styleSheet );

private:
    static const QString DEF_FOCUS_STYLE;
    static const QString DEF_READ_ONLY_STYLE;
};

#endif // CUSTOMLINEEDIT_H
