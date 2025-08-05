#include "mainwindow.h"
#include "wincore.h"
#include "login.h"
#include "logo_init.h"
#include "winpref.h"
#include "settings.h"

#include <libusb.h>
#include <QDebug>
#include <QTextStream>
#include <QDateTime>
#include <QMutex>
#include <QApplication>
#include <QDir>
#include <QDirIterator>
#include <QPalette>
#include <QStyleFactory>
#include <QMessageBox>
#include <memory>              // ✅ For std::unique_ptr



//extern class Core* cor;

static QTextStream sLogStream;
class Logo_init;

// Optional: use a mutex for thread-safe logging
static QMutex logMutex;

void MessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    Q_UNUSED(context);

    QMutexLocker locker(&logMutex);  // Ensure thread safety

    QString typeStr;
    switch (type) {
    case QtDebugMsg:    typeStr = "DEBUG";    break;
    case QtInfoMsg:     typeStr = "INFO";     break;
    case QtWarningMsg:  typeStr = "WARNING";  break;
    case QtCriticalMsg: typeStr = "CRITICAL"; break;
    case QtFatalMsg:    typeStr = "FATAL";    break;
    }

    QString timeStr = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    sLogStream << QString("%1 [%2] %3\n").arg(timeStr, typeStr, msg);
    sLogStream.flush();  // Always flush to file

    if (type == QtFatalMsg)
        abort();  // Required for fatal logs
}

Core* cor = nullptr;  // ✅ define it here (after QApplication is created)

int main(int argc, char *argv[])
{



    QApplication a(argc, argv);
    QApplication::setStyle(QStyleFactory::create(QLatin1String("Fusion")));
    a.setApplicationName("Medesa");
    a.setOrganizationName("Medevasoft");
    a.setApplicationVersion("1.0");

     Logo_init::createInstance(&a);

    std::unique_ptr<Core> cor = std::make_unique<Core>();



    if (!cor->initdb()) {
        qWarning() << "App failed to initialize database.";
        return -1;
    }

    init_buff(store_buffer);



#ifndef QT_DEBUG
    QDir dir = QDir::home();
    dir.mkdir(".medesa");
    dir.cd(".smedesa");
    qSetMessagePattern("%{time yyyy-MM-dd HH:mm:ss} %{type} %{message}");
    qInstallMessageHandler(MessageHandler);
#ifdef Q_OS_WIN32
    const QString logFileName("log.log");
#else
    const QString logFileName(dir.absoluteFilePath("log.log"));
#endif
    QFile file(dir.absoluteFilePath(logFileName));
    QFileInfo fi(dir.absoluteFilePath(logFileName));
    if (fi.size() >= (2 * 1024 * 1024)) {
        QFile::rename(logFileName, logFileName + "." + QDateTime::currentDateTime().toString("yyyyMMddhhMMss"));
    }
    file.open(QFile::Append);
    sLogStream.setDevice(&file);
#endif





    qDebug() << "Exiting app...";
    return a.exec();
}

/*
QString appName = qApp->applicationName();       // "MEDESA"
QString org = qApp->organizationName();          // "Medevasoft"
QString version = qApp->applicationVersion();   // "24.11.01"
*/

/*
Core core;
core.setup();
*/
