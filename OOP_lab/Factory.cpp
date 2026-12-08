#include "Factory.h"
#include <stdexcept>

namespace {
    const int FactorySize = 2;
}

Factory::Factory(const Position& position, int period, int max_health, int max_energy, int attack, int speed)
    : position_(position), period_(period), turns_left_(period), enemy_max_health_(max_health),
      enemy_max_energy_(max_energy), enemy_attack_(attack), enemy_speed_(speed) {
    if (period <= 0) {
        throw std::invalid_argument("Factory period must be positive");
    }
}

bool Factory::Tick() {
    turns_left_ -= 1;
    if (turns_left_ > 0) {
        return false;
    }
    turns_left_ = period_;
    return true;
}

std::vector<Position> Factory::GetCells() const {
    std::vector<Position> result;
    for (int dy = 0; dy < FactorySize; dy++) {
        for (int dx = 0; dx < FactorySize; dx++) {
            result.push_back(Position(position_.GetPosX() + dx, position_.GetPosY() + dy));
        }
    }
    return result;
}

std::vector<Position> Factory::GetNeighborPositions() const {
    std::vector<Position> result;
    for (int dy = -1; dy <= FactorySize; dy++) {
        for (int dx = -1; dx <= FactorySize; dx++) {
            bool inside_factory = dx >= 0 && dx < FactorySize && dy >= 0 && dy < FactorySize;
            if (inside_factory) {
                continue;
            }
            result.push_back(Position(position_.GetPosX() + dx, position_.GetPosY() + dy));
        }
    }
    return result;
}

void Factory::RestoreTimer(int turns_left) {
    if (turns_left < 1 || turns_left > period_) {
        throw std::invalid_argument("Invalid factory timer");
    }
    turns_left_ = turns_left;
}

int Factory::GetPeriod() const {
    return period_;
}

int Factory::GetTurnsLeft() const {
    return turns_left_;
}

const Position& Factory::GetPosition() const {
    return position_;
}

int Factory::GetEnemyMaxHealth() const {
    return enemy_max_health_;
}

int Factory::GetEnemyMaxEnergy() const {
    return enemy_max_energy_;
}

int Factory::GetEnemyAttack() const {
    return enemy_attack_;
}

int Factory::GetEnemySpeed() const {
    return enemy_speed_;
}