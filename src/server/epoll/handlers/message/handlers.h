#pragma once

#include "handler/handler.h"

struct MessageHandler {
    virtual void handle(const Message2& message) = 0;
    virtual ~MessageHandler() = 0;
};
