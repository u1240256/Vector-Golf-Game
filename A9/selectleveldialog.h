#ifndef SELECTLEVELDIALOG_H
#define SELECTLEVELDIALOG_H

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
    void showLevelIntro( int level );

private:
    Ui::SelectLevel *ui;
    int gameLevel;

private slots:
    void onValueChanged( int level );
    void loadLevel();
signals:
    void loadLevelSignal(int gameLevel);
};

#endif // SELECTLEVELDIALOG_H
