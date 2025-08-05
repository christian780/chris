#include "customerdisplayman.h"
#include "winpref.h"

#include <QSerialPortInfo>

using namespace GLOBAL_CONST;

customerdisplayman::customerdisplayman(QObject *parent) : QObject(parent), mVendorId(0), mProductId(0) {
     connect(&mPort, &QSerialPort::bytesWritten, this, &customerdisplayman::bytesWritten);

}

customerdisplayman::~customerdisplayman() {
    close();
}

void customerdisplayman::bytesWritten() {}

void customerdisplayman::close() { mPort.close(); }

bool customerdisplayman::openPort(int vendorId, int productId) {
    if (mPort.isOpen()) {
        if (vendorId == mVendorId && productId == mProductId)
            return true;
        mPort.close();
    }
    auto all = QSerialPortInfo::availablePorts();
    foreach (const auto &port, all) {
        if (port.vendorIdentifier() == vendorId && port.productIdentifier() == productId) {
            mPort.setPort(port);
            return mPort.open(QSerialPort::WriteOnly);
        }
    }
    return false;
}

bool customerdisplayman::open() {
    int productId = winpref::instance()->getInt(SETTING::CUSDISPLAY_DEVICE_PRODUCT_ID);
    int vendorId = winpref::instance()->getInt(SETTING::CUSDISPLAY_DEVICE_VENDOR_ID);
    if (productId == 0 || vendorId == 0)
        return false;
    return openPort(vendorId, productId);
}


bool customerdisplayman::write(const QByteArray &data) {
    if (data.isEmpty())
        return false;
    if (!mPort.isOpen())
        return false;
    return mPort.write(data) > 0;
}

void customerdisplayman::wait() {
    mPort.waitForBytesWritten(10);
}



