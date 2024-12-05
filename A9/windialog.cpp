#include "windialog.h"
#include "ui_windialog.h"

#include <QPushButton>

WinDialog::WinDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::WinDialog)
{
    ui->setupUi(this);

    ui->buttonBox->button(QDialogButtonBox::Ok)->setText("Next Level");
    ui->buttonBox->button(QDialogButtonBox::Cancel)->setText("Try Again");

    QObject::connect( ui->buttonBox,
                     &QDialogButtonBox::accepted,
                     this,
                     &WinDialog::requestNextLevel);

    QObject::connect( ui->buttonBox,
                     &QDialogButtonBox::rejected,
                     this,
                     &WinDialog::requestRetry);
}

WinDialog::~WinDialog()
{
    delete ui;
}

void WinDialog::onLevelComplete( QString levelName, int score, int bestScore, int par ) {
    ui->levelCompleteLabel->setText( "Level \"" + levelName + " \" Complete!");
    ui->scoreLabel->setText( "Score: " + QString::number( score - par ) + " from par (" + QString::number( score ) + " swings)." );
    ui->bestScoreLabel->setText( "Best Score: " + QString::number( bestScore - par ) + " from par (" + QString::number( bestScore ) + " swings)." );
}

void WinDialog::requestNextLevel() {
    emit nextLevel();
}

void WinDialog::requestRetry() {
    emit retryLevel();
}
