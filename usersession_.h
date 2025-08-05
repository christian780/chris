#ifndef USERSESSION__H
#define USERSESSION__H

#include <QVariantMap>
class usersession_
{
public:
   explicit usersession_();
     void init(const QVariantMap &data);
     QString username();
     QString name();
     int id();
     bool hasPermission(int permission);
//     void destroy();
    void logout();
     bool isLoggedIn();

private:
//    usersession_();

    int mId = 0;
    QString mUsername;
    QString mName;
    QList<int> mPermission;
    bool mLoggedIn = false;

};

#endif // USERSESSION__H
