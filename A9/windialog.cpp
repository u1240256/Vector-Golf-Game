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
    ui->levelCompleteLabel->setText( levelName + " Complete!");
    int scoreFromPar = score - par;
    int bestScoreFromPar = bestScore - par;
    ui->scoreLabel->setText( "Par " + QString(scoreFromPar >= 0 ? "+" : "") + QString::number( scoreFromPar ) + " | " + QString::number( score ) + " swing" + QString( score > 1 ? "s" : "" ) );
    ui->bestScoreLabel->setText( "Par " + QString(bestScoreFromPar >= 0 ? "+" : "") + QString::number( bestScoreFromPar ) + " | " + QString::number( score ) +  " swing" + QString( score > 1 ? "s" : "" ) );
}

void WinDialog::requestNextLevel() {
    emit nextLevel();
}

void WinDialog::requestRetry() {
    emit retryLevel();
}
