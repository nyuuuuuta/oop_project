#include "RangedStrike.h"
#include "Burning.h"
#include "Field.h"
#include "Robot.h"
#include <memory>

namespace {
    const int RangedStrikeStartDamage = 30;
    const int RangedStrikeDamageStep = 10;
    const int RangedStrikeBurningTurns = 3;
}

RangedStrike::RangedStrike(Robot& user, Field& field, const Position& target, int upgrades)
    : user_(user), field_(field), target_(target), upgrades_(upgrades) {
}

AbilityType RangedStrike::GetType() const {
    return AbilityType::RangedStrike;
}

int RangedStrike::GetEnergyCost() const {
    return AbilityEnergyCost(GetType(), upgrades_);
}

int RangedStrike::GetRange() const {
    return AbilityRange(GetType(), upgrades_);
}

bool RangedStrike::NeedsTarget() const {
    return AbilityNeedsTarget(GetType());
}

bool RangedStrike::Use() {
    Position from = field_.GetPosition(user_);
    if (!field_.Inside(target_) || !from.WithinRadius(target_, GetRange())) {
        return false;
    }
    Robot* victim = field_.GetRobotAt(target_);
    if (victim == nullptr || victim == &user_) {
        return false;
    }
    int damage = RangedStrikeStartDamage + RangedStrikeDamageStep * upgrades_;
    victim->ReduceHealth(damage);
    victim->AddStatus(std::make_unique<Burning>(RangedStrikeBurningTurns));
    return true;
}

void RangedStrike::Upgrade() {
    upgrades_ += 1;
}