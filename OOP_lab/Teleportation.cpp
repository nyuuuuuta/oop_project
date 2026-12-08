#include "Teleportation.h"
#include "Field.h"
#include "Robot.h"

Teleportation::Teleportation(Robot& user, Field& field, const Position& target, int upgrades)
    : user_(user), field_(field), target_(target), upgrades_(upgrades) {
}

AbilityType Teleportation::GetType() const {
    return AbilityType::Teleportation;
}

int Teleportation::GetEnergyCost() const {
    return AbilityEnergyCost(GetType(), upgrades_);
}

int Teleportation::GetRange() const {
    return AbilityRange(GetType(), upgrades_);
}

bool Teleportation::NeedsTarget() const {
    return AbilityNeedsTarget(GetType());
}

bool Teleportation::Use() {
    Position from = field_.GetPosition(user_);
    if (!field_.Inside(target_) || !from.WithinRadius(target_, GetRange())) {
        return false;
    }
    if (!field_.CanStand(target_) || field_.Occupied(target_)) {
        return false;
    }
    field_.ChangePosition(user_, target_);
    return true;
}

void Teleportation::Upgrade() {
    upgrades_ += 1;
}