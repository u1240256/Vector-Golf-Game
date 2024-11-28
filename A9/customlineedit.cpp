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

const QString CustomLineEdit::DEF_FOCUS_STYLE = "QLineEdit:focus { background: rgb(240, 240, 240); } \n";
const QString CustomLineEdit::DEF_READ_ONLY_STYLE = "QLineEdit:read-only { background: rgb(220, 220, 220); } \n";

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


