#include "login.h"
#include "ui_login.h"

#include "wincore.h"        // Access Core::instance() or global pointer `cor`
#include "mainwindow.h"
#include "logo_init.h"

#include <QMessageBox>
#include <QCryptographicHash>
#include <QDebug>
#include <QTimer>





Login::Login(QWidget *parent)
    : QDialog(parent),
    ui(new Ui::Login),
//    m_core(cor),
    Pos_win(nullptr)
{
    ui->setupUi(this);


    QPixmap logo = Logo_init::logo256();



    if (!logo.isNull()) {
        ui->logo_label->setPixmap(
            logo.scaled(ui->logo_label->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        qDebug() << "⚠️ No logo available to display!";
    }
    setWindowTitle("MEDESA POS");

    connect(ui->login_buttn, &QPushButton::clicked, this, &Login::loginClicked);
//    ui->labelVersion->setText(QString("App VERSION %1").arg(qApp->applicationVersion()));

    m_ellipsisTimer = new QTimer(this);
    connect(m_ellipsisTimer, &QTimer::timeout, this, [this]() {
        m_ellipsisCount = (m_ellipsisCount + 1) % 4;  // 0, 1, 2, 3
        QString dots = QString(".").repeated(m_ellipsisCount);
        ui->labelVersion_3->setText("Starting up" + dots);
//        ui->labelVersion_3->setText(QString("App VERSION %1").arg(qApp->applicationVersion()));
    });

    m_ellipsisTimer->start(500);  // 500 ms interval




//    ui->splash->setText("Starting up...");
//    QTimer::singleShot(10000, ui->splash, &QWidget::hide);  // Hide after 2 sec


    ui->labelVersion_2->setText(QString("App VERSION %1").arg(qApp->applicationVersion()));
}

Login::~Login()
{
    delete ui;
}

void Login::reset() {
    ui->lineUser->clear();
    ui->linePassword->clear();
    ui->lineUser->setFocus(Qt::TabFocusReason);
    ui->labelError_2->hide();
}

void Login::loginClicked()
{
    QString username = ui->lineUser->text();
    QString password = ui->linePassword->text();

    if (username.isEmpty() || password.isEmpty()) {
        ui->labelError_2->setText(tr("Fill all fields"));
        ui->labelError_2->show();
        return;
    }

    if (authenticate(username, password)) {

        QMessageBox::information(this, "Login", "Login successful!");
//
        Pos_win = new MainWindow();
        Pos_win->show();

        this->hide();  // Close login dialog
    } else {
        QMessageBox::warning(this, "Login Failed", "Incorrect username or password.");
    }
}


void Login::showdialog() {
    //    ui->logo_label->setPixmap(Logo_init::logo128());
    reset();
#ifdef QT_DEBUG
    ui->lineUser->setText("Medesa");
    ui->linePassword->setText("Medesa");
#endif
    exec();
}




bool Login::authenticate(const QString &username, const QString &password) {
    QSqlQuery query;
    QString hash = QString(QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex());

    query.prepare("SELECT 1 FROM admin WHERE user = :user AND password = :password");
    query.bindValue(":user", username);
    query.bindValue(":password", password);

    return query.exec() && query.next();
}







/*
#include "login.h"
#include "ui_login.h"
#include "glob_const.h"
#include "app_settings.h"
#include "logo_init.h"
#include "wincore.h"

#include <QApplication>
#include <QCloseEvent>
#include <QCryptographicHash>
#include <QDebug>
#include <QMessageBox>
#include <QStringBuilder>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>


using namespace GLOBAL_CONST;
class wincore;

Login::Login(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Login)
    , Pos_win(nullptr)  // ✅ don't initialize yet
{
    ui->setupUi(this);
    setWindowTitle(CONSTANT::WINDOW_TITLE.arg(tr("LOGIN")));

    connect(ui->login_buttn, SIGNAL(clicked()), this, SLOT(loginClicked()));
    ui->labelVersion_2->setText(QString("App VERSION %1").arg(qApp->applicationVersion()));
}


Login::~Login()
{
    delete ui;
}

void Login::reset(){
    ui->lineUser->clear();
    ui->linePassword->clear();
    ui->lineUser->setFocus(Qt::TabFocusReason);
    ui->labelError_2->hide();

}

void Login::showDialog(){

    ui->logo_label->setPixmap(Logo_init::logo128());
    reset();
#ifdef QT_DEBUG
    ui->lineUser->setText("Medesa");
    ui->linePassword->setText("Medesa");
#endif
    show();
}

void Login::loginClicked()
{
 //   QSqlDatabase db =  Core::instance().m_db;
//    QSqlQuery query = new QSqlQuery(Core::instance().m_db);
     QSqlQuery query(cor->database());  // ✅ Correct

    QByteArray hash;
    const QString username = ui->lineUser->text();
    const QString password = ui->linePassword->text();
    if (username.isEmpty() || password.isEmpty()) {
        ui->labelError_2->show();
        ui->labelError_2->setText(tr("fill all fields"));
        return ;
    }
    else{
        hash =  QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex();

        qDebug() << "username:" << username;
        qDebug() << "Hashed Password:" << hash;


        query.prepare("SELECT user, password, salt FROM admin WHERE user = :user AND password = :password");
        query.bindValue(":user", username);
        query.bindValue(":password", password);

        if (!query.exec()) {
            qCritical() << "Database query error:" << query.lastError().text();
            return ;
        }

        if (query.next() && query.value(1).toString() == password) {
            QMessageBox::information(this, "LOGIN", "Login Successful");

        } else {
            QMessageBox::warning(this, "Login Failed", "Authentication failed.");
            return ;

        }
    }

//        qDebug() << "Authentication failed:" << query.lastError().text();

}

*/

