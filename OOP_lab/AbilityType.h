#pragma once
#include <stdexcept>

enum class AbilityType {
    AreaStrike,
    RangedStrike,
    Healing,
    Teleportation
};

const int AbilityTypeCount = 4;

struct LearnedAbility {
    AbilityType type;
    int upgrades;
};

inline int AbilityEnergyCost(AbilityType type, int upgrades) {
    switch (type) {
        case AbilityType::AreaStrike:
            return 20;
        case AbilityType::RangedStrike:
            return 25;
        case AbilityType::Healing:
            return 15;
        case AbilityType::Teleportation:
            if (upgrades >= 3) {
                return 5;
            }
            return 20 - 5 * upgrades;
    }
    throw std::invalid_argument("Unknown ability type");
}

inline int AbilityRange(AbilityType type, int upgrades) {
    switch (type) {
        case AbilityType::AreaStrike:
            return 1 + upgrades;
        case AbilityType::RangedStrike:
            return 3;
        case AbilityType::Healing:
            return 0;
        case AbilityType::Teleportation:
            return 5;
    }
    throw std::invalid_argument("Unknown ability type");
}

inline bool AbilityNeedsTarget(AbilityType type) {
    return type == AbilityType::RangedStrike || type == AbilityType::Teleportation;
}