#ifndef WINDIALOG_H
#define WINDIALOG_H

#include <QDialog>

namespace Ui {
class WinDialog;
}

class WinDialog : public QDialog
{
    Q_OBJECT

public:
    explicit WinDialog(QWidget *parent = nullptr);
    ~WinDialog();

public slots:
    void onLevelComplete( QString levelName, int score, int bestScore, int par );
    void requestNextLevel();
    void requestRetry();

signals:
    void nextLevel();
    void retryLevel();

private:
    Ui::WinDialog *ui;
};

#endif // WINDIALOG_H
