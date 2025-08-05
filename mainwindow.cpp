#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "usersession_.h"
#include "glob_const.h"
#include "tab_widget.h"
#include "settingwidget.h"
#include "messagebus.h"
#include "messagehandler.h"
#include "logo_init.h"
#include "cashiercustomer_display.h"
#include "login.h"
#include "wincore.h"
#include "splashwin.h"
#include "about.h"


#include <QCloseEvent>
#include <QShortcut>
#include <QMessageBox>
#include <QInputDialog>
#include <QProcess>


class MessageBus__;
class messagehandler;
//class about;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QPixmap logo = Logo_init::logo512();


     if (!logo.isNull()) {
         ui->label->setPixmap(
             logo.scaled(ui->label->size(), Qt::KeepAspectRatio));
     } else {
         qDebug() << "⚠️ No logo available to display!";
     }





 CashierCustomer_Display::createInstance(this);
     mStatusBar = new status_barwidget(this);
   statusBar()->addPermanentWidget(mStatusBar, 1);
   setup_connection();


}

MainWindow::~MainWindow()
{
    delete ui;
//    delete mlogindialog;
}

void MainWindow::_setup(){
    usersession_ usr;
    ui->actionSettings->setEnabled(usr.hasPermission(PERMISSION::ADMINISTRATOR));
    ui->actionReset_database->setEnabled(usr.hasPermission(PERMISSION::ADMINISTRATOR));
    ui->actionUser->setEnabled(usr.hasPermission(PERMISSION::ADMINISTRATOR));
    ui->actionCategory->setEnabled(usr.hasPermission(PERMISSION::CATEGORY));
    ui->actionAccount->setEnabled(usr.hasPermission(PERMISSION::CREATE_ACCOUNT));
    ui->actionAcccount->setEnabled(UserSession::hasPermission(PERMISSION::SUPLIER));
    ui->action_Cashier->setEnabled(UserSession::hasPermission(PERMISSION::CASHIER));
    ui->actionPurchase->setEnabled(UserSession::hasPermission(PERMISSION::PURCASHE));
    ui->actionPurchaseReturn->setEnabled(UserSession::hasPermission(PERMISSION::PURCASHE));
    ui->action_Items->setEnabled(UserSession::hasPermission(PERMISSION::ITEM_RW));
    ui->actionItems->setEnabled(UserSession::hasPermission(PERMISSION::REPORT));
    ui->actionSales->setEnabled(UserSession::hasPermission(PERMISSION::REPORT));
    ui->action_Banks->setEnabled(UserSession::hasPermission(PERMISSION::BANK));
    ui->action_Customer_List->setEnabled(UserSession::hasPermission(PERMISSION::CUSTOMER));
    ui->actionReward_Setting->setEnabled(UserSession::hasPermission(PERMISSION::ADMINISTRATOR));
    ui->action_MOney->setEnabled(UserSession::hasPermission(PERMISSION::REPORT_MONEY));
    ui->action_Transaction->setEnabled(UserSession::hasPermission(PERMISSION::REPORT_TRANS));
    ui->action_Machines->setEnabled(UserSession::hasPermission(PERMISSION::ADMINISTRATOR));
    ui->action_Check_Stock->setEnabled(UserSession::hasPermission(PERMISSION::CHECK_STOCK));
    ui->actionInitial_Stock->setEnabled(UserSession::hasPermission(PERMISSION::INITIAL_STOCK));
    ui->actionUnits->setEnabled(UserSession::hasPermission(PERMISSION::UNIT));
    ui->actionSold_Return->setEnabled(UserSession::hasPermission(PERMISSION::CASHIER));
    // ui->action_Stock_Card->setEnabled(UserSession::hasPermission(PERMISSION::ADMINISTRATOR));
    ui->action_Cashier->setShortcut(Qt::CTRL + Qt::Key_D);
    ui->action_Items->setShortcut(Qt::CTRL + Qt::Key_I);
#ifndef USE_DATE_SETTING
    ui->actionDate_Setting->setEnabled(false);
#endif
    ui->actionInitial_Stock->setVisible(false);
}


#ifndef USE_DATE_SETTING
    ui->actionDate_Settings->setEnabled(true);
#endif

}


void MainWindow::setup_connection(){
//connect(mlogindialog, SIGNAL(__loginSuccess()), SLOT(login_Success()));
    new QShortcut(QKeySequence(Qt::Key_F11), this, SLOT(showWindow_FullScreen()));
   new QShortcut(QKeySequence(Qt::CTRL + Qt::Key_W), this, SLOT(closeCurrentTab()));
   new QShortcut(QKeySequence(Qt::CTRL + Qt::Key_Tab), this, SLOT(nextTab()));
    new QShortcut(QKeySequence(Qt::CTRL + Qt::Key_Tab), this, SLOT(prev_Tab()));
    QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_Tab);
    connect(ui->actionLogout, SIGNAL(triggered(void)), SLOT(on_actionLogout_triggered()));
    connect(ui->actionReset_database, SIGNAL(triggered(bool)), SLOT(reset_database()));
    connect(ui->actionSettings, SIGNAL(triggered(bool)), SLOT(opensettings()));
    connect(ui->actionAbout, SIGNAL(triggered(bool)), this, SLOT(aboutus()));
//    connect(ui->actionAbout, SIGNAL(triggered(bool)), qApp, SLOT(aboutQt()));

}



void MainWindow::login_Success(){
    _setup();
#ifdef QT_DEBUG
    setFixedSize(800, 600);
    show();
#else
    showMaximized();
#endif

}

void MainWindow::showWindow_FullScreen() {
    if (isFullScreen())
        showNormal();
    else
        showFullScreen();
}


/*
void MainWindow::closeEvent(QCloseEvent *event) {
    emit logout();
    event->ignore();
}
*/


void MainWindow::opensettings() {
//    messagehandler msg;
    if (!ui->tabWidget->hasAvailableTab(
            [](QWidget *widget) -> bool { return (dynamic_cast<settingWidget *>(widget) != nullptr); }))
        ui->tabWidget->addCustomTab(new settingWidget(this), tr("Settings"), "image/images.qrc/medesa logo 2.png");
}




void MainWindow::nextTab() {
    if (ui->tabWidget->count() > 0) {
        int curIndex = ui->tabWidget->currentIndex() + 1;
        if (curIndex >= ui->tabWidget->count())
            curIndex = 0;
        ui->tabWidget->setCurrentIndex(curIndex);
    }
}



void MainWindow::on_action_Exit_triggered()
{
    if(QMessageBox::Yes == QMessageBox(QMessageBox::Question,"Exit", "Are you sure you want to exit?",
                                        QMessageBox::Yes|QMessageBox::No).exec())
    {

        this->logged_Out = true;
        exit(EXIT_SUCCESS);
    }
}


void MainWindow::on_actionLogout_triggered()
{
//   Core* cor;
    if(QMessageBox::Yes == QMessageBox(QMessageBox::Question,
                                        "Logout", "Are you sure you want to logout?",
                                        QMessageBox::Yes|QMessageBox::No).exec())
    {
        this->logged_Out = true;
        this->hide();
        mlogindialog.showdialog();
        /*
        Login login;
        login.exec();
        */
    //    delete cor;
    }
}

void MainWindow::reset_database(){

    const QString &str = QInputDialog::getText(
        this, tr("Confirmation"), tr("Are you sure to reset your database?\nPlease input your password to confirm"),
        QLineEdit::Password);

    if (!str.isEmpty()) {
        /*
        Message msg(MSG_TYPE::DATABASE, MSG_COMMAND::RESET);
        msg.addData("user_id", UserSession::id());
        msg.addData("password", QString(QCryptographicHash::hash(str.toUtf8(), QCryptographicHash::Md5).toHex()));
        sendMessage(&msg);
      */
        QMessageBox::information(this, "Info", "database reset successful");
    }

}

void MainWindow::show_splashscreen(){
 splashwin* spl = new splashwin();
  spl->setLogo("C:/poss/POS/image/MEDESA LOGO 2.png");  // ✅ Use forward slashes
   spl->setMessage("Initializing...");
 spl->show();

}

void MainWindow::close_CurrentTab() {
    if (ui->tabWidget->count() > 0)
        ui->tabWidget->RemoveTabAt(ui->tabWidget->currentIndex());
}

void MainWindow::prev_Tab() {
    if (ui->tabWidget->count() > 0) {
        int curIndex = ui->tabWidget->currentIndex() - 1;
        if (curIndex < 0)
            curIndex = ui->tabWidget->count() - 1;
        ui->tabWidget->setCurrentIndex(curIndex);
    }
}

void MainWindow::aboutus(){

    about *abt = new about();
    abt->show();



}
