#pragma once

enum class StatusType {
    Slowdown,
    Overload,
    Burning,
    Shield,
    ItemPickup
};

const int StatusTypeCount = 5;