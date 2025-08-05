#include "usersession_.h"
#include <QDebug>



//static usersession_ *sInstance = nullptr;

usersession_::usersession_() {}




void usersession_::init(const QVariantMap &data) {
    mId = data.value("id").toInt();
    mUsername = data.value("username").toString();
    mName = data.value("name").toString();
    mPermission = data.value("permissions").value<QList<int>>();
    mLoggedIn = true;
}

QString usersession_::username()  { return mUsername; }
QString usersession_::name()  { return mName; }
int usersession_::id() { return mId; }

bool usersession_::hasPermission(int permission)  {
    return mPermission.contains(permission);
}

void usersession_::logout() {
    mId = 0;
    mUsername.clear();
    mName.clear();
    mPermission.clear();
    mLoggedIn = false;
}

bool usersession_::isLoggedIn()  {
    return mLoggedIn;
}
