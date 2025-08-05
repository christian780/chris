#include "splashwin.h"
#include "ui_splashwin.h"

splashwin::splashwin(QWidget *parent)
    : QDialog(parent)
    ,ui(new Ui::splashwin)
{
    ui->setupUi(this);
    setWindowFlags(Qt::FramelessWindowHint | Qt::SplashScreen);
    setWindowFlags(Qt::CustomizeWindowHint | Qt::Dialog);
}

splashwin::~splashwin()
{
    delete ui;
}

void splashwin::setMessage(const QString &msg){
    QFont font;
    font.setPointSize(10);  // 🎯 Set the font size here
    font.setBold(true);
    font.setFamily("Segoe UI");
//     ui->label->setText(msg);
    ui->label->setFont(font);  // Apply to the QLabel
    ui->label->setText(msg);   // Set the messag
     qApp->processEvents();
//    this->showMessage(msg, Qt::AlignBottom | Qt::AlignCenter, Qt::white);
}

//void splashwin::refreshLogo() { ui->label->setPixmap(LogoCached::logo256()); }

void splashwin::setLogo(const QString &imagePath) {
    QPixmap logo(imagePath);
    if (!logo.isNull()) {
        ui->labelLogo->setPixmap(
            logo.scaled(128, 128, Qt::KeepAspectRatio, Qt::SmoothTransformation)
            );
    } else {
        qDebug() << "Logo image failed to load:" << imagePath;
    }
}
