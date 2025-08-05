#ifndef SETTINGWIDGET_H
#define SETTINGWIDGET_H

#include "messagehandler.h"
#include "messagebus.h"

//#include "messagebus.h"

//#include <usb.h>
#include <QLocale>
#include <QMap>
#include <QWidget>

#include <QWidget>

class QComboBox;

namespace Ui {
class settingWidget;
}

class MessageBus__;

class settingWidget : public QWidget, public messagehandler
{
    Q_OBJECT

public:
  explicit settingWidget( QWidget *parent = nullptr );
    ~settingWidget();

private:
    Ui::settingWidget *ui;
    QMap<QString, QLocale::Language> LocaleLanguage;
    QMap<QString, QLocale::Country> LocaleCountry;
    QList<QLocale> AllLocales;
//    QList<UsbDevice> UsbDevices;
    QString logo;
    void setupappliaction();
    void setuplocale();
    void setupprinter();
    void setupcashier();
    void setcurrentcombo(QComboBox *combo, QVariant value);
    void updatefromDBConfig(const QVariantList &data);
    void savetoDbConfig();
    void setupcustomerDisplay();
    QPixmap getlogo();

private slots:
    void sign_changed();
//    void cashierprintTypeChanged();
     void save_clicked();
//    void tabchanged();
//    void printTestClicked();
 //   void localeLanguageChanged();
//    void checkWidget();
//    void onCustomerDisplayClicked();
 //   void pushLogoClicked();
 //   void pushresetLogoClicked();

protected:
   void messageReceived(Message *msg) override;


};

#endif // SETTINGWIDGET_H
