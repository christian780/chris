#ifndef WINCORE_H
#define WINCORE_H

#include "messagebus.h"
#include "messagehandler.h"
#include "login.h"
//#include "usbtest/libusb/usb.h"

#include <QObject>
#include <QString>
#include <QSqlDatabase>
#include <libusb.h>
#include <QSqlquery>
#include <QTimer>

class splashwin;
class Login;
class MainWindow;
class Usb;


class Core : public QObject
{
    Q_OBJECT

public:
    explicit Core(QObject *parent = nullptr);
    virtual ~Core();  // ✅ Add this declaration
     MessageBus__ *messageBus() { return mMessageBus; }



    bool initdb();
    void setup();
    bool authenticate(const QString &username, const QString &password);


    static Core& instance();    // Optional: make this a singleton

    QSqlDatabase& database();  // Getter for m_db


private:
    QSqlDatabase m_db;
    libusb_context* m_usbContext;
    Login* log_win;
    MainWindow* mainwin;
    const QString msg;
    QSqlQuery query;
    QTimer* m_ellipsisTimer = nullptr;
    int m_ellipsisCount = 0;
     MessageBus__ *mMessageBus;

};

#endif // WINCORE_H

























/*

#ifndef WINCORE_H
#define WINCORE_H

#include "login.h"

#include <QObject>
#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QStringList>
#include <QVariant>
#include <QVariantMap>
#include <libusb.h>



class MainWindow;
class splahwin;
class Login;

class Core : public QObject  {
    Q_OBJECT
public:

    Core();
    ~Core();
    // Access to database if needed
    QSqlDatabase database();

    bool initdb();


    //    QSqlDatabase getDatabase() const { return m_db; }
    bool isConnected() const { return m_db.isOpen(); }
    void setup();


private:

    // Database instance
    QSqlDatabase m_db;
    libusb_context *m_usbContext = nullptr;

    QMainWindow *mainwin = nullptr;
    //   MainWindow *win;
    Login *log_win = nullptr;
    const QString msg;





protected:
    bool initConfigJson();
    bool migrationCallback(const QString &str);



};


#endif // WINCORE_H
*/
