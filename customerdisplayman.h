#ifndef CUSTOMERDISPLAYMAN_H
#define CUSTOMERDISPLAYMAN_H

#include "glob_const.h"
#include "app_settings.h"
#include "winpref.h"

#include <QObject>
#include <QSerialPort>


class customerdisplayman : public QObject
{
      Q_OBJECT

public:
    customerdisplayman(QObject *parent = nullptr);

    ~customerdisplayman();

    bool open();
    bool openPort(int vendorId, int productId);
    void close();
    bool write(const QByteArray &data);
    void wait();

private:
    QSerialPort mPort;
    int mVendorId;
    int mProductId;


private slots:
    void bytesWritten();

};

#endif // CUSTOMERDISPLAYMAN_H
