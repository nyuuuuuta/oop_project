#include "Shield.h"
#include <stdexcept>

Shield::Shield(int amount_value) : amount_(amount_value) {
    if (amount_value <= 0) {
        throw std::invalid_argument("Shield amount must be positive");
    }
}

StatusType Shield::GetType() const {
    return StatusType::Shield;
}

int Shield::GetAmount() const {
    return amount_;
}

void Shield::Increase(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Amount must not be negative");
    }
    amount_ += amount;
}

bool Shield::BlocksMovement() const {
    return false;
}

bool Shield::TryBlockAbility() {
    return false;
}

int Shield::AbsorbDamage(int damage) {
    if (damage >= amount_) {
        int passed = damage - amount_;
        amount_ = 0;
        return passed;
    }
    amount_ -= damage;
    return 0;
}

int Shield::OnTurnEnd() {
    return 0;
}

bool Shield::IsExpired() const {
    return amount_ <= 0;
}