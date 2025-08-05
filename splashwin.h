#ifndef SPLASHWIN_H
#define SPLASHWIN_H

#include <QDialog>
#include <QSplashScreen>
#include <QTimer>

namespace Ui {
class splashwin;
}

class splashwin :  public QDialog
{
    Q_OBJECT

public:
    explicit splashwin(QWidget *parent = nullptr);
    ~splashwin();
    void setMessage(const QString &msg);
    void refreshLogo();
     void setLogo(const QString &imagePath);

private:
    Ui::splashwin *ui;
    QString msg = nullptr;
    QTimer* m_ellipsisTimer = nullptr;

};

#endif // SPLASHWIN_H
