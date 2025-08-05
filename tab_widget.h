#ifndef TAB_WIDGET_H
#define TAB_WIDGET_H


#include <QTabWidget>
#include <QLabel>
#include <functional>

class TabWidget : public QTabWidget {
    Q_OBJECT

public:
    enum Type { Root, Purchase, Cashier };

    explicit TabWidget(QWidget *parent = nullptr);
    TabWidget(int type, QWidget *parent = nullptr);

    void addCustomTab(QWidget *widget, const QString &name);
    void addCustomTab(QWidget *widget, const QString &name, const QString &iconName);
    bool hasAvailableTab(std::function<bool(QWidget *)> func);
    void closeAllTabAndFree();

    inline int Type() const { return mType_; }
    inline void setNewWidgetFactory(std::function<QWidget *()> func) { mNewWidgetFunc = func; }

public slots:
    void RemoveTabAt(int index);
    void RemoveTab();
    void CreatnewTab();
    void switchToNextTab();
    void switchToprevTab();

private:
    int mType_ = Root;
    int mCounter_ = 1;
    QLabel *mLabel_ = nullptr;
    std::function<QWidget *()> mNewWidgetFunc = nullptr;
};

#endif // TAB_WIDGET_H

