#include "cashiercustomer_display.h"
#include "app_settings.h"
#include "winpref.h"

 #include <QLocale>

using namespace GLOBAL_CONST;
//CashierCustomer_Display::CashierCustomer_Display() {}
static CashierCustomer_Display *sInstance = nullptr;

void CashierCustomer_Display::createInstance(QObject *parent) {
    if (sInstance == nullptr)
        sInstance = new CashierCustomer_Display(parent);
}

CashierCustomer_Display *CashierCustomer_Display::instance() { return sInstance;}

void CashierCustomer_Display::timeout() {
    if (!mIsEnabled)
        return;
    check_State();
}

CashierCustomer_Display::CashierCustomer_Display(QObject *parent) : QObject(parent) {
    mTimer.setSingleShot(true);
    connect(&mTimer, SIGNAL(timeout()), SLOT(timeout()));
    mTimer.start(2000);
}

void CashierCustomer_Display::check_State() {
    if (!mIsEnabled)
        return;
    if (mCurrentState == Item) {
        showtotal();
    } else if (mCurrentState == Payment || mCurrentState == None) {
        shownone();
    }
}

void CashierCustomer_Display::shownone() {
    if (!mIsEnabled)
        return;
//    auto welcome1 = getString(SETTING::CUSDISPLAY_WELCOME1);
     auto welcome1 = winpref::instance()->getString(GLOBAL_CONST::SETTING::CUSDISPLAY_WELCOME1);
     auto welcome2 = winpref::instance()->getString(GLOBAL_CONST::SETTING::CUSDISPLAY_WELCOME2);
//    LibPrint::CustomerDisplay disp;
//    disp.clear().writeString(welcome1);
//    disp.bottom().left().writeString(welcome2);
//    writeData(disp.data());
    mCurrentState = None;
}

void CashierCustomer_Display::showtotal() {
    if (!mIsEnabled)
        return;

//    CustomerDisplay disp;
 //   disp.clear().writeString(tr("Total"), Preference::formatMoney(mCashierModel->getTotal()));
 //   writeData(disp.data());
    mCurrentState = Total;
}
