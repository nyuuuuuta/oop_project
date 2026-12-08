#include "Burning.h"
#include <stdexcept>

namespace {
    const int BurningDamage = 5;
}

Burning::Burning(int turns_value) : turns_(turns_value) {
    if (turns_value <= 0) {
        throw std::invalid_argument("Burning duration must be positive");
    }
}

StatusType Burning::GetType() const {
    return StatusType::Burning;
}

int Burning::GetAmount() const {
    return turns_;
}

void Burning::Increase(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Amount must not be negative");
    }
    turns_ += amount;
}

bool Burning::BlocksMovement() const {
    return false;
}

bool Burning::TryBlockAbility() {
    return false;
}

int Burning::AbsorbDamage(int damage) {
    return damage;
}

int Burning::OnTurnEnd() {
    turns_ -= 1;
    return BurningDamage;
}

bool Burning::IsExpired() const {
    return turns_ <= 0;
}