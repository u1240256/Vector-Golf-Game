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
