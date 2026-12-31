#pragma once

#include "messages/messages.h"

struct MessageHandler {
    virtual void handle(const Message2& message) const = 0;
    virtual ~MessageHandler() = 0;
};

class CreateTopicHandler : public MessageHandler {
public:
    void handle(const Message2& message) const override;
};

class PublishHandler : public MessageHandler {
public:
    void handle(const Message2& message) const override;
};

class SubscribeHandler : public MessageHandler {
public:
    void handle(const Message2& message) const override;
};

class UnsubscribeHandler : public MessageHandler {
public:
    void handle(const Message2& message) const override;
};
