#ifndef MESSAGEBUS_H
#define MESSAGEBUS_H

#include <QObject>
#include <QList>



class Message;
class messagehandler;


class MessageBus__ : public QObject
{
    Q_OBJECT
public:
    MessageBus__(QObject *parent = nullptr);
    void sendMessage(Message *msg);
    void registerHandler(messagehandler *handler);
    void removeHandler(messagehandler *handler);

public slots:
 //   void messageRecieved(Message *msg);

signals:
 //   void newMessageToSend(Message *msg);

private:
    QList<messagehandler *> mMessagehandler;

};

#endif // MESSAGEBUS_H
