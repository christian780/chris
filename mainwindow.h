#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "login.h"
#include "messagebus.h"
#include "messagehandler.h"
#include "tab_widget.h"
#include "status_barwidget.h"


#include <QMainWindow>
#include <QSplashScreen>
//#include <QtNetwork/QNetworkAccessManager>
//#include <QtNetwork/QNetworkReply>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void _setup();


private slots:
   void opensettings();
//    void logout();
    void showWindow_FullScreen();
    void login_Success();
    void show_splashscreen();
    void nextTab();

    void on_action_Exit_triggered();

    void on_actionLogout_triggered();
    void reset_database();
    void close_CurrentTab();
    void prev_Tab();
    void aboutus();

protected:
//    void closeEvent(QCloseEvent *event) override;
//    void showEvent(QShowEvent *event) override;
 //   void messageReceived(LibG::Message *msg) override;


private:
    Ui::MainWindow *ui;
    QSplashScreen spl;
    MessageBus__* mMessageBus;
    void setup_connection();
    Login mlogindialog;
    status_barwidget *mStatusBar;
    bool logged_Out;


//    QNetworkAccessManager nam;



};

#endif // MAINWINDOW_H
