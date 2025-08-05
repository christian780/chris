#include "about.h"
#include "ui_about.h"
#include "logo_init.h"

#include <QPushButton>

about::about(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::about)
{
    ui->setupUi(this);
    QPixmap logo = Logo_init::logo512();


    if (!logo.isNull()) {
        ui->label_1->setPixmap(
            logo.scaled(ui->label_1->size(), Qt::KeepAspectRatio));
    } else {
        qDebug() << "⚠️ No logo available to display!";
    }
    connect(ui->cl_buttn, SIGNAL(triggered(void)), SLOT(on_cl_buttn_clicked()));

}

about::~about()
{
    delete ui;
}

void about::exitdialog(){



}

void about::on_cl_buttn_clicked()
{
    accept();
}

