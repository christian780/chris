#ifndef LOGIN_H
#define LOGIN_H

#include "wincore.h"


#include <QDialog>
#include <QTimer>


QT_BEGIN_NAMESPACE
namespace Ui {
class Login;
}
QT_END_NAMESPACE

class MainWindow;
class Core;

class Login : public QDialog
{
    Q_OBJECT

public:
    explicit Login( QWidget *parent = nullptr);
    ~Login();
    void loginClicked();
    void showdialog();
    void reset();
    bool authenticate(const QString &username, const QString &password);



signals:
    void __loginSuccess();
private:
    Ui::Login *ui;
    MainWindow *Pos_win;  // Will be created after successful login
//    Core* m_core;  // Store the passed pointer
    QTimer* m_ellipsisTimer = nullptr;
    int m_ellipsisCount = 0;
};

#endif // LOGIN_H










/*
#ifndef LOGIN_H
#define LOGIN_H


#include <QDialog>

class MainWindow;
class Core;





namespace Ui {
class Login;
}

class Login : public QDialog
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();
    void  reset();
    void showDialog();



signals:
    void loginsuccess();


private slots:

    void loginClicked();

//    void openSetting();



private:
    Ui::Login *ui;
    MainWindow *Pos_win;
    Core *cor;


};

//Login logg;


#endif // LOGIN_H
*/


