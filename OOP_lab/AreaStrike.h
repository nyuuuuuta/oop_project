#pragma once
#include "Ability.h"

class Robot;
class Field;

class AreaStrike : public Ability {
private:
    Robot& user_;
    Field& field_;
    int upgrades_;

public:
    AreaStrike(Robot& user, Field& field, int upgrades);

    AbilityType GetType() const override;
    int GetEnergyCost() const override;
    int GetRange() const override;
    bool NeedsTarget() const override;
    bool Use() override;
    void Upgrade() override;
};
