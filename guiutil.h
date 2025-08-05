#ifndef GUIUTIL_H
#define GUIUTIL_H

#include <QComboBox>
#include <QVariantMap>
#include <QWidget>

class QTableView;


class guiutil
{
public:
    guiutil();
    static bool anyEmpty(const QList<QWidget *> &lists);
    static void setColumnWidth(QTableView *table, const QList<int> &widths);
    static QString toHtml(QString value);
    static void selectCombo(QComboBox *combo, const QVariant &value, const QString &key = "");
    static void selectComboByText(QComboBox *combo, const QString &value);
    static void clearAll(const QList<QWidget *> &lists);
    static void enableWidget(bool enable, const QList<QWidget *> &lists);
    static bool isWidgetFocused(QWidget *widget);
    static void populateCombo(QComboBox *combo, const QVariantList &list, const QString &holder);
    static void print(const QString &data);
};

#endif // GUIUTIL_H
