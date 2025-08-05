#ifndef STATUS_BARWIDGET_H
#define STATUS_BARWIDGET_H

#include <QWidget>

namespace Ui {
class status_barwidget;
}

class status_barwidget : public QWidget
{
    Q_OBJECT

public:
    explicit status_barwidget(QWidget *parent = nullptr);
    ~status_barwidget();
    void update_user();

private slots:
    void update_clock();


private:
    Ui::status_barwidget *ui;
};

#endif // STATUS_BARWIDGET_H
