#pragma once
#include "Ability.h"

class Robot;

class Healing : public Ability {
private:
    Robot& user_;
    int upgrades_;

public:
    Healing(Robot& user, int upgrades);

    AbilityType GetType() const override;
    int GetEnergyCost() const override;
    int GetRange() const override;
    bool NeedsTarget() const override;
    bool Use() override;
    void Upgrade() override;
};