#pragma once
#include "Ability.h"
#include "Position.h"

class Robot;
class Field;

class Teleportation : public Ability {
private:
    Robot& user_;
    Field& field_;
    Position target_;
    int upgrades_;

public:
    Teleportation(Robot& user, Field& field, const Position& target, int upgrades);

    AbilityType GetType() const override;
    int GetEnergyCost() const override;
    int GetRange() const override;
    bool NeedsTarget() const override;
    bool Use() override;
    void Upgrade() override;
};