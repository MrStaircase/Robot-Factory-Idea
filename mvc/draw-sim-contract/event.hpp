#pragma once

enum class EventType{
    NONE,
    QUIT
};

struct Event{
    EventType type = EventType::NONE;
};