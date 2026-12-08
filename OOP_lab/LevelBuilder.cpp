#include "LevelBuilder.h"
#include "Factory.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <vector>

namespace {
    const int WallPercent = 15;
    const int PlayerHealth = 100;
    const int PlayerEnergy = 50;
    const int PlayerAttack = 20;
    const int EnemyHealth = 60;
    const int EnemyEnergy = 50;
    const int EnemyAttack = 20;
    const int PlayerSpeed = 3;
    const int EnemySpeed = 2;
    const int SwampPercent = 10;
    const int FactoryX = 4;
    const int FactoryY = 3;
    const int FactoryPeriod = 5;
    const int StartStatusPercent = 16;
    const int StatusPercentStep = 4;
    const int StatusGrowthLevels = 6;

    StatusType RandomStatusType() {
        return static_cast<StatusType>(std::rand() % StatusTypeCount);
    }
}

LevelBuilder::LevelBuilder() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void LevelBuilder::PlaceWalls(Game& game) {
    for (int y = 0; y < game.GetField().GetHeight(); y++) {
        for (int x = 0; x < game.GetField().GetWidth(); x++) {
            int roll = std::rand() % 100;
            if (roll < WallPercent) {
                game.SetCellType(Position(x, y), CellType::Wall);
            } else if (roll < WallPercent + SwampPercent) {
                game.SetCellType(Position(x, y), CellType::Swamp);
            }
        }
    }
}

void LevelBuilder::ClearCorner(Game& game, const Position& corner) {
    int step_x = (corner.GetPosX() == 0) ? 1 : -1;
    int step_y = (corner.GetPosY() == 0) ? 1 : -1;
    game.SetCellType(corner, CellType::Floor);
    game.SetCellType(Position(corner.GetPosX() + step_x, corner.GetPosY()), CellType::Floor);
    game.SetCellType(Position(corner.GetPosX(), corner.GetPosY() + step_y), CellType::Floor);
    game.SetCellType(Position(corner.GetPosX() + step_x, corner.GetPosY() + step_y), CellType::Floor);
}

void LevelBuilder::Build(Game& game, int level_index) {
    int last_x = game.GetField().GetWidth() - 1;
    int last_y = game.GetField().GetHeight() - 1;
    Position player_start(0, 0);
    Position first_enemy_start(last_x, 0);
    Position second_enemy_start(last_x, last_y);

    PlaceWalls(game);
    for (int x = 0; x <= last_x; x++) {
        game.SetCellType(Position(x, 0), CellType::Floor);
    }
    for (int y = 0; y <= last_y; y++) {
        game.SetCellType(Position(last_x, y), CellType::Floor);
    }
    ClearCorner(game, player_start);
    ClearCorner(game, first_enemy_start);
    ClearCorner(game, second_enemy_start);

    game.AddPlayer(PlayerHealth, PlayerEnergy, PlayerAttack, PlayerSpeed, player_start);
    Robot& first_enemy = game.AddEnemy(EnemyHealth, EnemyEnergy, EnemyAttack, EnemySpeed, first_enemy_start);
    Robot& second_enemy = game.AddEnemy(EnemyHealth, EnemyEnergy, EnemyAttack, EnemySpeed, second_enemy_start);

    for (int i = 0; i < level_index; i++) {
        first_enemy.GainExperience(first_enemy.GetExperienceToNextRank());
        second_enemy.GainExperience(second_enemy.GetExperienceToNextRank());
    }

    game.AddFactory(Factory(Position(FactoryX, FactoryY), FactoryPeriod, EnemyHealth, EnemyEnergy, EnemyAttack, EnemySpeed));
    PlaceStatuses(game, level_index);
}

void LevelBuilder::PlaceStatuses(Game& game, int level_index) {
    const Field& field = game.GetField();
    std::vector<Position> candidates;
    for (int y = 0; y < field.GetHeight(); y++) {
        for (int x = 0; x < field.GetWidth(); x++) {
            Position position(x, y);
            if (field.CanStand(position) && !field.Occupied(position)) {
                candidates.push_back(position);
            }
        }
    }

    int percent = StartStatusPercent + StatusPercentStep * std::min(level_index, StatusGrowthLevels);
    int count = field.GetWidth() * field.GetHeight() * percent / 100;
    count = std::min(count, static_cast<int>(candidates.size()));

    for (int i = 0; i < count; i++) {
        int index = std::rand() % candidates.size();
        Position position = candidates[index];
        candidates[index] = candidates.back();
        candidates.pop_back();

        game.AddCellStatus(position, RandomStatusType());
        if (std::rand() % 4 == 0) {
            game.AddCellStatus(position, RandomStatusType());
        }
    }
}