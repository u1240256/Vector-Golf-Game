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

private:
    Ui::SelectLevel *ui;
    int gameLevel;

public slots:
    void showLevelIntro( QString title, QString description );
    void updateLevelCount(int count);
private slots:
    void onValueChanged( int level );
    void loadLevel();
signals:
    void loadLevelSignal(int gameLevel);
    void requestLevelIntro( int level );
};

#endif // SELECTLEVELDIALOG_H
