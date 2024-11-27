#ifndef SELECTLEVEL_H
#define SELECTLEVEL_H

#include <QDialog>

namespace Ui {
class SelectLevel;
}

class SelectLevel : public QDialog
{
    Q_OBJECT

public:
    explicit SelectLevel(QWidget *parent = nullptr);
    ~SelectLevel();

private:
    Ui::SelectLevel *ui;
};

#endif // SELECTLEVEL_H
