#include "messagebus.h"
#include "messagehandler.h"

class   messagehandler;

MessageBus__::MessageBus__(QObject *parent ): QObject(parent) {}



void MessageBus__::removeHandler(messagehandler *handler) {
//    messagehandler mh;
    if ( mMessagehandler.contains(handler))
         mMessagehandler.removeOne(handler);
}

void MessageBus__::registerHandler(messagehandler *handler) {
    if (!mMessagehandler.contains(handler))
        mMessagehandler.append(handler);
}
