#pragma once
#include "LevelBuilder.h"
#include "GameMode.h"

template <int LevelCount>
class RandomLevels : public LevelBuilder {
public:
    static_assert(LevelCount >= 0, "Level count must not be negative");

    static constexpr int GetLevelCount() {
        return LevelCount;
    }

    static constexpr GameMode Mode = LevelCount == 0 ? GameMode::Endless : GameMode::Random;
};