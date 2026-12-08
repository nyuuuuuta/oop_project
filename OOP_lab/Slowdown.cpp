#include "Slowdown.h"
#include <stdexcept>

Slowdown::Slowdown(int turns_value) : turns_(turns_value) {
    if (turns_value <= 0) {
        throw std::invalid_argument("Slowdown duration must be positive");
    }
}

StatusType Slowdown::GetType() const {
    return StatusType::Slowdown;
}

int Slowdown::GetAmount() const {
    return turns_;
}

void Slowdown::Increase(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Amount must not be negative");
    }
    turns_ += amount;
}

bool Slowdown::BlocksMovement() const {
    return turns_ > 0;
}

bool Slowdown::TryBlockAbility() {
    return false;
}

int Slowdown::AbsorbDamage(int damage) {
    return damage;
}

int Slowdown::OnTurnEnd() {
    turns_ -= 1;
    return 0;
}

bool Slowdown::IsExpired() const {
    return turns_ <= 0;
}