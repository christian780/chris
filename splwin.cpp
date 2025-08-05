#include "splwin.h"
#include "ui_splwin.h"

splwin::splwin(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::splwin)
{
    ui->setupUi(this);
}

splwin::~splwin()
{
    delete ui;
}

void splwin::setLogo(const QString &imagePath) {
    QPixmap logo(imagePath);
    ui->labellogo->setPixmap(logo.scaled(128, 128, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}
