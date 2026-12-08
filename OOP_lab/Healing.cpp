#include "Healing.h"
#include "Robot.h"
#include "Shield.h"
#include <memory>

namespace {
    const int HealingStartAmount = 30;
    const int HealingAmountStep = 10;
}

Healing::Healing(Robot& user, int upgrades)
    : user_(user), upgrades_(upgrades) {
}

AbilityType Healing::GetType() const {
    return AbilityType::Healing;
}

int Healing::GetEnergyCost() const {
    return AbilityEnergyCost(GetType(), upgrades_);
}

int Healing::GetRange() const {
    return AbilityRange(GetType(), upgrades_);
}

bool Healing::NeedsTarget() const {
    return AbilityNeedsTarget(GetType());
}

bool Healing::Use() {
    int heal = HealingStartAmount + HealingAmountStep * upgrades_;
    int missing = user_.GetMaxHealth() - user_.GetCurrentHealth();
    user_.RestoreHealth(heal);
    int overheal = heal - missing;
    if (overheal > 0) {
        user_.AddStatus(std::make_unique<Shield>(overheal));
    }
    return true;
}

void Healing::Upgrade() {
    upgrades_ += 1;
}