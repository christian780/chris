#ifndef TAB_CLOSEABLEWIDGET_H
#define TAB_CLOSEABLEWIDGET_H

class  Tab_CloseableWidget {
public:
    virtual ~Tab_CloseableWidget() {}
    virtual bool requestClose_() = 0;
};


#endif // TAB_CLOSEABLEWIDGET_H
