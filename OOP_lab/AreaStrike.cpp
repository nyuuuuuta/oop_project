#include "AreaStrike.h"
#include "Field.h"
#include "Overload.h"
#include "Robot.h"
#include <memory>

namespace {
    const int AreaStrikeDamage = 15;
}

AreaStrike::AreaStrike(Robot& user, Field& field, int upgrades)
    : user_(user), field_(field), upgrades_(upgrades) {
}

AbilityType AreaStrike::GetType() const {
    return AbilityType::AreaStrike;
}

int AreaStrike::GetEnergyCost() const {
    return AbilityEnergyCost(GetType(), upgrades_);
}

int AreaStrike::GetRange() const {
    return AbilityRange(GetType(), upgrades_);
}

bool AreaStrike::NeedsTarget() const {
    return AbilityNeedsTarget(GetType());
}

bool AreaStrike::Use() {
    Position center = field_.GetPosition(user_);
    int radius = GetRange();
    bool hit = false;
    for (int dy = -radius; dy <= radius; dy++) {
        for (int dx = -radius; dx <= radius; dx++) {
            Position position(center.GetPosX() + dx, center.GetPosY() + dy);
            if (!field_.Inside(position)) {
                continue;
            }
            Robot* other = field_.GetRobotAt(position);
            if (other != nullptr && other != &user_) {
                other->ReduceHealth(AreaStrikeDamage);
                other->AddStatus(std::make_unique<Overload>());
                hit = true;
            }
        }
    }
    return hit;
}

void AreaStrike::Upgrade() {
    upgrades_ += 1;
}