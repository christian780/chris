#include "messagehandler.h"
//#include "message.h"
#include "messagebus.h"

class MessageBus__;

static int UNIQUE_ID = 0;

messagehandler::messagehandler() : mMessagebus(nullptr) {}


messagehandler::~messagehandler() {
//    MessageBus__ bu;
    if (mMessagebus != nullptr)
        mMessagebus->removeHandler(this);
}

void messagehandler::setMessageBus(MessageBus__ *bus) {
    mMessagebus = bus;
    bus->registerHandler(this);
}


