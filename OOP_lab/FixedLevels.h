#pragma once
#include <string>
#include <vector>
#include "GameMode.h"

class Game;

class FixedLevels {
private:
    std::vector<std::string> paths_;

public:
    FixedLevels();
    int GetLevelCount() const;
    void Build(Game& game, int level_index = 0) const;
    static constexpr GameMode Mode = GameMode::Fixed;
};