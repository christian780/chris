#include "tab_widget.h"
//#include "logo_init.h"
#include "tab_closeablewidget.h"

#include "mainwindow.h"
#include <QApplication>
#include <QDebug>
#include <QLabel>
#include <QPixmap>
#include <QShortcut>
#include <QVBoxLayout>

TabWidget::TabWidget(QWidget *parent) : TabWidget(Root, parent) {}


TabWidget::TabWidget(int type, QWidget *parent) : QTabWidget(parent), mType_(type) {
    if (mType_ == Root) {
        auto lay = new QVBoxLayout(this);
         mLabel_ = new QLabel();
    //    mLabel_->setPixmap(Logo_init::logo512());
    //    mLabel_->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        lay->addWidget(mLabel_);
        setLayout(lay);
    } else if (mType_ == Purchase) {
        setTabPosition(QTabWidget::West);
        new QShortcut(QKeySequence(Qt::CTRL + Qt::Key_PageDown), this, SLOT(nextTab()));
        new QShortcut(QKeySequence(Qt::CTRL + Qt::Key_PageUp), this, SLOT(prevTab()));
    } else {
        setTabPosition(QTabWidget::West);
        new QShortcut(QKeySequence(Qt::CTRL + Qt::Key_T), this, SLOT(newTab()));
        new QShortcut(QKeySequence(Qt::CTRL + Qt::Key_PageDown), this, SLOT(nextTab()));
        new QShortcut(QKeySequence(Qt::CTRL + Qt::Key_PageUp), this, SLOT(prevTab()));
    }
    setTabsClosable(true);
    connect(this, SIGNAL(tabCloseRequested(int)), SLOT(RemoveTab(int)));
    setTabBarAutoHide(true);
}

void TabWidget::addCustomTab(QWidget *widget, const QString &name) {
    if (mType_ == Root && mLabel_->isVisible())
        mLabel_->setVisible(false);
    addTab(widget, name);
    setCurrentIndex(indexOf(widget));
}

void TabWidget::addCustomTab(QWidget *widget, const QString &name, const QString &iconName) {
    if (mType_ == Root && mLabel_->isVisible())
        mLabel_->setVisible(false);
    addTab(widget, QIcon(iconName), name);
    setCurrentIndex(indexOf(widget));
}

void TabWidget::RemoveTabAt(int index) {
    if (mType_ != Root && index == 0)
        return;
    if (mType_ == Root) {
        TabWidget *w = dynamic_cast<TabWidget *>(widget(index));
        if (w != nullptr && w->mType_ == Cashier) {
            for (int i = w->count() - 1; i >= 0; i--) {
                auto tc = dynamic_cast<Tab_CloseableWidget *>(w->widget(i));
                if (tc != nullptr) {
                    w->setCurrentIndex(i);
                    qApp->processEvents();
                    if (!tc->requestClose_()) {
                        return;
                    }
                    w->RemoveTabAt(i);
                }
            }
        }
    } else if (mType_ == Cashier) {
        auto tc = dynamic_cast<Tab_CloseableWidget*>(widget(index));
        if (tc != nullptr && !tc->requestClose_())
            return;
    }
    widget(index)->deleteLater();
    removeTab(index);
    if (count() == 0 && mType_ == Root)
        mLabel_->setVisible(true);
}

void TabWidget::RemoveTab() {
    auto w = static_cast<QWidget *>(QObject::sender());
    for (int i = 0; i < count(); i++)
        if (widget(i) == w)
            RemoveTabAt(i);
}

bool TabWidget::hasAvailableTab(std::function<bool(QWidget *)> func) {
    for (int i = 0; i < count(); i++) {
        bool ok = func(widget(i));
        if (ok) {
            setCurrentIndex(indexOf(widget(i)));
            return true;
        }
    }
    return false;
}

void TabWidget::closeAllTabAndFree() {
    for (int i = count() - 1; i >= 0; i--) {
        auto w = widget(i);
        w->deleteLater();
        RemoveTabAt(i);
    }
}

void TabWidget::CreatnewTab() {
    if (mNewWidgetFunc != nullptr) {
        addTab(mNewWidgetFunc(), QString("#%1").arg(mCounter_++, 3, 10, QChar('0')));
        setCurrentIndex(count() - 1);
    }
}

void TabWidget::switchToNextTab() {
    if (count() == 1)
        return;
    int cur = currentIndex() + 1;
    if (cur >= count())
        cur = 0;
    setCurrentIndex(cur);
}

void TabWidget::switchToprevTab() {
    if (count() == 1)
        return;
    int cur = currentIndex() - 1;
    if (cur < 0)
        cur = count() - 1;
    setCurrentIndex(cur);
}
