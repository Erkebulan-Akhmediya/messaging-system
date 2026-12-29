#pragma once

#include "event.h"
#include <utility>

struct EventEmitter {

    EventEmitter() = default;

    EventEmitter(const EventEmitter&) = delete;
    EventEmitter operator=(const EventEmitter&) = delete;

    virtual std::pair<EventType, EventPayload> emit() = 0;
    virtual ~EventEmitter() = 0;
};
