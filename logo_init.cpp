#include "logo_init.h"
#include "app_settings.h"
#include "winpref.h"

#include <QDebug>
#include <QFile>

// Singleton instance pointer
Logo_init* Logo_init::instance = nullptr;

Logo_init::Logo_init(QObject* parent)
    : QObject(parent) {}

// Create or get the singleton instance
Logo_init* Logo_init::createInstance(QObject* parent) {
    if (!instance) {
        qDebug() << "Creating Logo_init instance...";
        instance = new Logo_init(parent);
        instance->load();
    }
    return instance;
}

QPixmap Logo_init::logo32()  {
    if (instance) {
        return instance->m_logo32;
    }
    return QPixmap();
}
QPixmap Logo_init::logo64()  {

    if (instance) {
        return instance->m_logo64;
    }
    return QPixmap();
}
QPixmap Logo_init::logo128()  {
    if (instance) {
        return instance->m_logo128;
    }
    return QPixmap();
}
QPixmap Logo_init::logo256()  {
    if (instance) {
        return instance->m_logo256;
        qDebug()<<"never got here";
    }
    return QPixmap();

}
QPixmap Logo_init::logo512() {
if (instance) {
        return instance->m_logo512;
    }
    return QPixmap();
}

void Logo_init::load() {
    QPixmap mainPixmap = getMainPixmap();
    m_logo512 = mainPixmap.scaled(512, 512, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    m_logo256 = mainPixmap.scaled(256, 256, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    m_logo128 = mainPixmap.scaled(128, 128, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    m_logo64  = mainPixmap.scaled(64, 64, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    m_logo32  = mainPixmap.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}

QPixmap Logo_init::getMainPixmap() {
    QString logoPath = winpref::instance()->getString(GLOBAL_CONST::SETTING::LOGO);
    qDebug() << "Logo path from settings:" << logoPath;

    if (!logoPath.isEmpty() && QFile::exists(logoPath)) {
        QPixmap px;
        if (px.load(logoPath)) {
            return px;
        } else {
            qDebug() << "❌ Failed to load logo at:" << logoPath;
        }
    }

    QPixmap fallback(":/MEDESA STICKER.png");
    if (fallback.isNull()) {
        qDebug() << "⚠️ Fallback image is missing!";
    }
    return fallback;
}
