#include "settingwidget.h"
#include "ui_settingwidget.h"
#include "customerdisplayman.h"
//#include "Escape.h"
#include "glob_const.h"
#include "pos_settings.h"
#include "guiutil.h"
#include "logo_init.h"
#include "winpref.h"
#include "usbtest/libusb/usb.h"

#include <qDebug>
#include <QFileDialog>
#include <QMessageBox>
#include <QMetaEnum>
#include <QSerialPortInfo>

#define TAB_APPLICATION 0
#define TAB_LOCALE  1
#define TAB_PRINT   2



settingWidget::settingWidget(QWidget *parent )
    : QWidget(parent)
    , ui(new Ui::settingWidget)
{
    ui->setupUi(this);
     connect(ui->checksign, SIGNAL(toggled(bool)), SLOT(sign_Changed()));
     connect(ui->save, SIGNAL(clicked(bool)), SLOT(save_clicked()));





}

settingWidget::~settingWidget()
{
    delete ui;
}

void settingWidget::messageReceived(Message *msg)
{
    // Handle the message — or leave empty if not needed
    qDebug() << "Received a message in settingWidget";
}

void settingWidget::sign_changed() { ui->linesign->setEnabled(ui->checksign->isChecked()); }

void settingWidget::save_clicked() {
//    saveToDbConfig();


    winpref::instance()->setValue(SETTINGS::LOGO, logo);
    // market name
    winpref::instance()->setValue(SETTING::MARKET_NAME, ui->lineAppName->text());
    winpref::instance()->setValue(SETTING::MARKET_SUBNAME, ui->plainSubName->toPlainText());
   winpref::instance()->setValue(SETTING::MACHINE_ID, ui->comboMachine->currentData().toMap()["id"]);
    winpref::instance()->setValue(SETTING::MACHINE_CODE, ui->comboMachine->currentData().toMap()["code"]);
    winpref::instance()->setValue(SETTING::MACHINE_NAME, ui->comboMachine->currentText());
    // taxes
    winpref::instance()->setValue(SETTING::USE_TAX, ui->groupBoxTax->isChecked());
    winpref::instance()->setValue(SETTING::TAX_VALUE, ui->lineSalesTax->text());
 winpref::instance()->setValue(SETTING::CASHIER_NAMEBASED, ui->groupNameBased->isChecked());
    winpref::instance()->setValue(SETTING::CAPITALIZE, ui->groupCapitalize->isChecked());
    winpref::instance()->setValue(SETTING::MULTIPLE_MINIMUM, ui->groupUseMinimumOrder->isChecked());
    winpref::instance()->setValue(SETTING::ZERO_STOCK_SALE, ui->groupZeroStock->isChecked());
    // locale
    winpref::instance()->setValue(SETTING::APPLICATION_LANGUAGE, ui->comboApplicationLanguage->currentData());
    winpref::instance()->setValue(SETTING::LOCALE_COUNTRY, ui->comboLocaleCounty->currentData().toInt());
    winpref::instance()->setValue(SETTING::LOCALE_LANGUAGE, ui->comboLocale->currentData().toInt());
    winpref::instance()->setValue(SETTING::LOCALE_USE_SIGN, ui->checksign->isChecked());
    winpref::instance()->setValue(SETTING::LOCALE_SIGN, ui->linesign->text());
    winpref::instance()->setValue(SETTING::LOCALE_DECIMAL, ui->spinMoneyDecimal->value());
    // printer
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_TYPE, ui->comboPrintCashierType->currentData());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_NAME, ui->comboPrintCashier->currentText());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_DEVICE, ui->linePrintCashierDevice->text());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_TITLE, ui->linePrintCashierTitle->text());
  winpref::instance()->setValue(SETTING::PRINTER_CASHIER_SUBTITLE, ui->plainPrintCashierSubtitle->toPlainText());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_FOOTER, ui->plainPrintCashierFooter->toPlainText());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_CPI10, ui->spinCashierCpi10->value());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_CPI12, ui->spinCashierCpi12->value());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_AUTOCUT, ui->checkPrintCashierCut->isChecked());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_KICK, ui->checkPrintCashierDrawer->isChecked());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_LINEFEED, ui->spinCashierLinefeed->value());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_PRICE_LINEFEED, ui->spinCashierPriceLinefeed->value());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_BARCODE_LEN, ui->spinBarcodeLength->value());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_SHOW_BARCODE, ui->checkShowBarcode->isChecked());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_ONLY_CPI10, ui->checkOnly10->isChecked());
    winpref::instance()->setValue(SETTING::INLINE_EDIT_QTY, ui->checkInlineEdit->isChecked());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_SHOW_ITEM_TOTAL, ui->checkShowTotalItem->isChecked());
    winpref::instance()->setValue(SETTING::PRINTER_CASHIER_PRICE_DOUBLE_FONT, ui->checkDoubleFont->isChecked());
#ifdef USE_LIBUSB
    int cur = ui->comboUsb->currentIndex();
    if (ui->comboUsb->isEnabled() && mUsbDevices.size() > 0) {
        Preference::setValue(SETTING::PRINTER_CASHIER_PRODUK_ID, mUsbDevices[cur].productId);
        Preference::setValue(SETTING::PRINTER_CASHIER_VENDOR_ID, mUsbDevices[cur].vendorId);
    }
#endif
    // cashier
    winpref::instance()->setValue(SETTING::CAI_ENABLE, ui->groupCAI->isChecked());
    winpref::instance()->setValue(SETTING::CAI_SUPLIER, ui->checkCAISuplier->isChecked());
    winpref::instance()->setValue(SETTING::CAI_CATEGORY, ui->checkCAICategory->isChecked());
    winpref::instance()->setValue(SETTING::CAI_UNIT, ui->checkCAIUnit->isChecked());
    winpref::instance()->setValue(SETTING::CAI_MARGIN, ui->checkCAIBuyPrice->isChecked());
    winpref::instance()->setValue(SETTING::CAI_DEFAULT_SUPLIER, ui->comboCAISuplier->currentData());
    winpref::instance()->setValue(SETTING::CAI_DEFAULT_CATEGORY, ui->comboCAICategory->currentData());
    winpref::instance()->setValue(SETTING::CAI_DEFAULT_UNIT, ui->comboCAIUnit->currentData());
    winpref::instance()->setValue(SETTING::CAI_DEFAULT_MARGIN, ui->doubleCAIBuyPrice->value());

    winpref::instance()->setValue(SETTING::CUSDISPLAY_WELCOME1, ui->lineWelcome1->text());
    winpref::instance()->setValue(SETTING::CUSDISPLAY_WELCOME2, ui->lineWelcome2->text());
    winpref::instance()->setValue(SETTING::CUSDISPLAY_DEVICE_DESCRIPTION, ui->comboCustomerDisplay->currentText());
    const auto &dataCustomerDisplay = ui->comboCustomerDisplay->currentData().toMap();
    winpref::instance()->setValue(SETTING::CUSDISPLAY_DEVICE_PRODUCT_ID, dataCustomerDisplay["product"].toInt());
    winpref::instance()->setValue(SETTING::CUSDISPLAY_DEVICE_VENDOR_ID, dataCustomerDisplay["vendor"].toInt());

    winpref::instance()->sync();
    winpref::instance()->applyApplicationSetting();
}


