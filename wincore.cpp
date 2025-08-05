#include "wincore.h"
#include "splashwin.h"
#include "login.h"
#include "guimain/devmain.h"
#include "mainwindow.h"
#include "winpref.h"
#include "customerdisplayman.h"
#include "usbtest/libusb/usb.h"

#include <QCoreApplication>
#include <QCryptographicHash>

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>

static QString TAG{"CORE"};


Core::Core(QObject *parent)
    : QObject(parent),
    m_usbContext(nullptr),
//    log_win(nullptr),
    mainwin(nullptr),
    m_ellipsisTimer(nullptr),
    msg("Initializing application...")
{
    qDebug() << "CORE: Initialize application";
    Usb::init();

}

Core::~Core(){

    if (m_usbContext) {
        libusb_exit(m_usbContext);  // ✅ cleanup libusb if initialized
        m_usbContext = nullptr;
    }

    qDebug() << TAG << "Application Exited";
    winpref::destroy();
    Usb::destroy();



}

void Core::setup()
{

    qDebug() << "[Core::setup] Running setup...";

    // ✅ Initialize USB
    int res = libusb_init(&m_usbContext);
    if (res != LIBUSB_SUCCESS) {
        qDebug() << "libusb init failed:" << libusb_error_name(res);
        QMessageBox::warning(nullptr, "USB Error", "Failed to initialize USB.");
        return;
    }
    qDebug() << "[Core::setup] libusb initialized.";

    // ✅ Show splash screen
    splashwin* spl = new splashwin();
    spl->setLogo("C:/poss/POS/image/MEDESA LOGO 2.png");  // ✅ Use forward slashes
    spl->setMessage("Initializing...");
    spl->show();
    QCoreApplication::processEvents();



    // Phase 1: 3 second delay
    QTimer::singleShot(3000, this, [this, spl]() {
        // Phase 2: Start blinking "Loading Components..."
        m_ellipsisCount = 0;
        m_ellipsisTimer = new QTimer(this);
        connect(m_ellipsisTimer, &QTimer::timeout, this, [this, spl]() {
            m_ellipsisCount = (m_ellipsisCount + 1) % 4;
            QString dots = QString(".").repeated(m_ellipsisCount);
            spl->setMessage("Loading Components" + dots);
        });
        m_ellipsisTimer->start(500);
    });
/*
    // ✅ Animate blinking "Initializing..."
    m_ellipsisCount = 0;
    m_ellipsisTimer = new QTimer(this);
    connect(m_ellipsisTimer, &QTimer::timeout, this, [this, spl]() {
        m_ellipsisCount = (m_ellipsisCount + 1) % 4;
        QString dots = QString(".").repeated(m_ellipsisCount);
//        spl->setMessage(msg + dots);
       spl->setMessage("Loading Components" + dots);
    });
    m_ellipsisTimer->start(500);
*/


    // ✅ Wait 5 seconds before showing login
    QTimer::singleShot(5000, [this, spl]() {
        m_ellipsisTimer->stop();
        m_ellipsisTimer->deleteLater();

        spl->close();
        delete spl;

        // ✅ Show login dialog
        Login login;
         login.exec();


    });

}


bool Core::initdb()
{
//    customerdisplayman man;

    // Optional: Remove previous connection
    if (QSqlDatabase::contains("qt_sql_default_connection"))
        QSqlDatabase::removeDatabase("qt_sql_default_connection");

    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("C:/poss/POS/admin2.db");

    if (!m_db.open()) {
        qWarning() << "Database error:" << m_db.lastError().text();
        return false;
    }

    qDebug() << "Connected to SQLite database.";
    setup();
    return true;
}


QSqlDatabase& Core::database() {
    return m_db;
}



