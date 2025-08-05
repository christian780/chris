#include "status_barwidget.h"
#include "ui_status_barwidget.h"
#include "usersession_.h"

#include <QDateTime>
#include <QStringBuilder>
#include <QTimer>

class usersession_;


status_barwidget::status_barwidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::status_barwidget)
{
    ui->setupUi(this);
    update_clock();
}

status_barwidget::~status_barwidget()
{
    delete ui;
}

void status_barwidget::update_clock(){
    ui->label_Clock->setText(QDateTime::currentDateTime().toString("dd-MMMM-yyyy hh:mm:ss"));
    QTimer::singleShot(500, this, SLOT(update_clock()));
}

void status_barwidget::update_user(){
    usersession_ us;
    ui->labe_lUser->setText(us.username() % " - " % us.name());
}

