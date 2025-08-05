#ifndef CASHIERCUSTOMER_DISPLAY_H
#define CASHIERCUSTOMER_DISPLAY_H

#include "winpref.h"

#include <QObject>
#include <QTimer>

enum CustomerDisplay_State {
    None,
    Item,
    Total,
    Payment,
};

class CashierCustomer_Display : public QObject
{
    Q_OBJECT
public:
//    CashierCustomer_Display();
    static void createInstance(QObject *parent);
    static CashierCustomer_Display *instance();
    void showtotal();
    void shownone();
private:
    CashierCustomer_Display(QObject *parent = nullptr);

    QTimer mTimer;
    CustomerDisplay_State mCurrentState = None;
//    CashierTableModel *mCashierModel = nullptr;
    bool mIsEnabled = false;


     void check_State();
//    void writeData(const QByteArray &data);
//    QString getCount(const QString &count);

private slots:
    void timeout();
//    void itemInserted(CashierItem *item);
};

#endif // CASHIERCUSTOMER_DISPLAY_H
