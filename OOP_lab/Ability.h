#pragma once
#include "AbilityType.h"
#include "Position.h"

class Robot;
class Field;

class Ability {
public:
    virtual AbilityType GetType() const = 0;
    virtual int GetEnergyCost() const = 0;
    virtual int GetRange() const = 0;
    virtual bool NeedsTarget() const = 0;
    virtual bool Use() = 0;
    virtual void Upgrade() = 0;
};