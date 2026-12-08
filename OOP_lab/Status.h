#pragma once
#include "StatusType.h"

class Status {
public:
    virtual ~Status() = default;

    virtual StatusType GetType() const = 0;
    virtual int GetAmount() const = 0;
    virtual void Increase(int amount) = 0;
    virtual bool BlocksMovement() const = 0;
    virtual bool TryBlockAbility() = 0;
    virtual int AbsorbDamage(int damage) = 0;
    virtual int OnTurnEnd() = 0;
    virtual bool IsExpired() const = 0;
};