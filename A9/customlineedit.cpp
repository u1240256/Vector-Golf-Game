/* Assignment 9: Educational App
 * CS 3505
 * customlineedit.cpp
 * Authors:
 * Bingying Wang, Eden Parish, Ethan Nguyen,
 * Isaac Koizumi, Nate Fierro, Munkh-Orgil Purevdorj
 * Start Date: 11/20/24
 * End Date: 12/6/24
 *
 * This source file defines the `CustomLineEdit` class, which extends the functionality
 * of the standard QLineEdit widget in Qt. It provides additional features, such as
 * setting custom styles for focus and read-only states.
 */

#include "customlineedit.h"

CustomLineEdit::CustomLineEdit( QWidget* parent )
    : QLineEdit(parent)
{
    QString style;
    style.append( DEF_READ_ONLY_STYLE );
    style.append( DEF_FOCUS_STYLE );
    setStyleSheet( style );

    setFocusPolicy( Qt::StrongFocus );
}

const QString CustomLineEdit::DEF_FOCUS_STYLE = "QLineEdit:focus { background: rgb(240, 240, 240); color: black; } \n";
const QString CustomLineEdit::DEF_READ_ONLY_STYLE = "QLineEdit:read-only { background: rgb(230, 230, 230); color: black; } \n";

void CustomLineEdit::setStyleSheet( const QString& styleSheet ){
    QString newStyle( styleSheet );

    if( !newStyle.contains( "QLineEdit:focus" ) ){
        newStyle.append( DEF_FOCUS_STYLE );
    }

    if( !newStyle.contains( "QLineEdit:read-only" ) ){
        newStyle.append( DEF_READ_ONLY_STYLE );
    }

    this->QLineEdit::setStyleSheet( newStyle );
}


