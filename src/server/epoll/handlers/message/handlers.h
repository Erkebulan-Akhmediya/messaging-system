#pragma once

#include "handler/handler.h"
#include <string>

struct MessageHandler {
    virtual void handle(MessageType type, const std::string& message) = 0;
    virtual ~MessageHandler() = 0;
};
