#include "winpref.h"
#include <QDir>
#include <QLocale>

winpref* winpref::sInstance = nullptr;

winpref::winpref() {
#ifdef WIN_PORTABLE
    mSetting = new QSettings(QLatin1String("sultan.ini"), QSettings::IniFormat);
#else
    mSetting = new QSettings(QLatin1String("lekapin"), QLatin1String("MEDESA"));
#endif
}

winpref::~winpref() {
    delete mSetting;
    mSetting = nullptr;
}

winpref* winpref::instance() {
    if (!sInstance) {
        sInstance = new winpref();
    }
    return sInstance;
}

void winpref::destroy() {
    delete sInstance;
    sInstance = nullptr;
}

void winpref::createInstance() {
    instance();  // Ensure created
    sInstance->applyApplicationSetting();
}

void winpref::setValue(const QString &key, const QVariant &data) {
    mSetting->setValue(key, data);
}

int winpref::getInt(const QString &key, int def) {
    return mSetting->value(key, def).toInt();
}

QString winpref::getString(const QString &key) {
    return mSetting->value(key).toString();
}

bool winpref::getBool(const QString &key, bool def) {
    return mSetting->value(key, def).toBool();
}

double winpref::getDouble(const QString &key, double def) {
    return mSetting->value(key, def).toDouble();
}

void winpref::sync() {
    mSetting->sync();
}

void winpref::applyApplicationSetting() {
    QLocale locale(
        (QLocale::Language) getInt(SETTING::LOCALE_LANGUAGE, QLocale::English),
        (QLocale::Country) getInt(SETTING::LOCALE_COUNTRY, QLocale::English)
        );
    QLocale::setDefault(locale);
}

QString winpref::formatMoney(double val) {
    return QLocale().toString(val, 'f', getInt(SETTING::LOCALE_DECIMAL));
}

QString winpref::formatMoney(int val) {
    return QLocale().toString(val);
}

QString winpref::formatMoney(float val) {
    return QLocale().toString(val, 'f', getInt(SETTING::LOCALE_DECIMAL));
}

QString winpref::formatFloat(float val) {
    return QLocale().toString(val, 'f', 2);
}

QString winpref::defaultSqlitePath() {
    QString fullpath = getString(SETTING::SQLITE_FULLPATH);
    if (!fullpath.isEmpty())
        return fullpath;

    QString dirpath = getString(SETTING::SQLITE_DBPATH);
    QString dbname = getString(SETTING::SQLITE_DBNAME);
    QDir dir = QDir::home();
    if (dirpath.isEmpty()) {
        dir.mkdir(".sultan");
        dir.cd(".sultan");
    } else {
        dir.setPath(dirpath);
    }
    if (dbname.isEmpty())
        dbname = "sultan.db";
    if (!dbname.endsWith(".db"))
        dbname += ".db";

    return dir.absoluteFilePath(dbname);
}
