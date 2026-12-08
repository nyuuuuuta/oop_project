#include "Overload.h"

Overload::Overload() : active_(true) {
}

StatusType Overload::GetType() const {
    return StatusType::Overload;
}

int Overload::GetAmount() const {
    return 1;
}

void Overload::Increase(int amount) {
}

bool Overload::BlocksMovement() const {
    return false;
}

bool Overload::TryBlockAbility() {
    if (!active_) {
        return false;
    }
    active_ = false;
    return true;
}

int Overload::AbsorbDamage(int damage) {
    return damage;
}

int Overload::OnTurnEnd() {
    return 0;
}

bool Overload::IsExpired() const {
    return !active_;
}