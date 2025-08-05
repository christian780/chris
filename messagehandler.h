#ifndef MESSAGEHANDLER_H
#define MESSAGEHANDLER_H

#include <QList>
#include <QtMessageHandler>



class MessageBus__;
class Message;

class messagehandler
{
public:
    messagehandler();
    virtual ~messagehandler();
    void setMessageBus(MessageBus__ *bus);
    bool consumeMessage(Message *msg);
    void clearInterested();
    int sendMessage(Message *msg);
    void setAlwaysListen(int msg_type);
    void removeAlwaysListern(int msg_type);

protected:
    MessageBus__ *mMessagebus;
    QList<int> mInterests;
    QList<int> mAlwaysListen;

    virtual void messageReceived(Message *msg) = 0;
};

#endif // MESSAGEHANDLER_H
