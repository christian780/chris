#ifndef WINPREF_H
#define WINPREF_H

//#include "logo_init.h"
#include "app_settings.h"
#include <QObject>
#include <QSettings>
#include <QString>

using namespace GLOBAL_CONST;

class winpref {
public:
    // Singleton instance accessor
    static winpref* instance();

    // Singleton lifecycle
    static void destroy();
    static void createInstance();

    // API
    void setValue(const QString &key, const QVariant &data);
    int getInt(const QString &key, int def = 0);
    QString getString(const QString &key);
    bool getBool(const QString &key, bool def = false);
    double getDouble(const QString &key, double def = 0.0f);
    void sync();

    void applyApplicationSetting();
    QString formatMoney(double val);
    QString formatMoney(int val);
    QString formatMoney(float val);
    QString formatFloat(float val);
    QString defaultSqlitePath();

private:
    winpref();                   // Constructor private
    ~winpref();                  // Destructor private
    static winpref *sInstance;    // Singleton pointer
    QSettings *mSetting = nullptr;
};

#endif // WINPREF_H
