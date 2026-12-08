#pragma once
#include "Game.h"
#include "Position.h"

class LevelBuilder {
private:
    void PlaceWalls(Game& game);
    void ClearCorner(Game& game, const Position& corner);
    void PlaceStatuses(Game& game, int level_index);

public:
    LevelBuilder();

    void Build(Game& game, int level_index = 0);
};