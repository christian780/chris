#ifndef SPLWIN_H
#define SPLWIN_H

#include <QDialog>

namespace Ui {
class splwin;
}

class splwin : public QDialog
{
    Q_OBJECT

public:
    explicit splwin(QWidget *parent = nullptr);
    ~splwin();
    void setLogo(const QString &imagePath);  // or accept QPixmap


private:
    Ui::splwin *ui;
};

#endif // SPLWIN_H
