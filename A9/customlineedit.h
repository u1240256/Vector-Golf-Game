/* Assignment 9: Educational App
 * CS 3505
 * customlineedit.h
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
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

///
/// \brief The CustomLineEdit class - A Line Edit that can be focused by pressing the
///        tab key and whose style changes when set to read-only and when selected.
///
class CustomLineEdit : public QLineEdit
{
public:
    ///
    /// \brief CustomLineEdit - Creates a CustomLineEdit widget
    /// \param parent - The parent widget of this widget
    ///
    explicit CustomLineEdit( QWidget* parent = nullptr );

    ///
    /// \brief setStyleSheet - Set the stylesheet of this custom line edit widget.
    ///        If the stylesheet does not contain the following selectors,
    ///        they will be added with default properties: QLineEdit:read-only and QLineEdit::focus
    /// \param styleSheet
    ///
    void setStyleSheet( const QString& styleSheet );

private:
    static const QString DEF_FOCUS_STYLE;
    static const QString DEF_READ_ONLY_STYLE;
};

#endif // CUSTOMLINEEDIT_H
