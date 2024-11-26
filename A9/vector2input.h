#ifndef VECTOR2INPUT_H
#define VECTOR2INPUT_H

#include "GolfMath/Vector2.h"
#include "abstractvectorinput.h"
#include <QWidget>
#include <QSpinBox>
#include <array>

namespace Ui {
class Vector2Input;
}

class Vector2Input : public QWidget, public AbstractVectorInput
{
    Q_OBJECT

public:
    explicit Vector2Input( QWidget* parent = nullptr );
    ~Vector2Input();
    Vector2 getVector();

public slots:
    void setEntries( Vector2 entryValues );
    void setEntry( int entryIndex, double entryValue );
    void setEntryFormula( int entryIndex, const QString& formula );
    void setReadOnly( bool isReadOnly );

signals:
    void vectorContentsChanged();

private:
    Ui::Vector2Input *ui;
    std::array<QLineEdit*, 2> entryInputs;
    std::array<bool, 2> entryChangedSinceCached;
    std::array<double, 2> cachedEntries;
    void cacheEntries();
    void cacheEntry( int entryIndex, double valueToCache );
};

#endif // VECTOR2INPUT_H
