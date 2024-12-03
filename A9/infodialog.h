#ifndef INFODIALOG_H
#define INFODIALOG_H

#include <QDialog>

namespace Ui {
class InfoDialog;
}

class InfoDialog : public QDialog
{
    Q_OBJECT

public:
    explicit InfoDialog( QWidget* parent = nullptr );
    ~InfoDialog();

public slots:
    void setTitle( QString title );
    void setDescription( QString description );
    void setTitleAndDescription( QString title, QString description );

private:
    Ui::InfoDialog *ui;
};

#endif // INFODIALOG_H
