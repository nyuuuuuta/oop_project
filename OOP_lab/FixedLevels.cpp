#include "FixedLevels.h"
#include "Game.h"
#include <fstream>
#include <stdexcept>

namespace {
    const int PlayerHealth = 100;
    const int PlayerEnergy = 50;
    const int PlayerAttack = 20;
    const int PlayerSpeed = 3;
    const int EnemyHealth = 60;
    const int EnemyEnergy = 50;
    const int EnemyAttack = 20;
    const int EnemySpeed = 2;
}

FixedLevels::FixedLevels() : paths_{"level1.txt", "level2.txt"} {
}

int FixedLevels::GetLevelCount() const {
    return static_cast<int>(paths_.size());
}

void FixedLevels::Build(Game& game, int level_index) const {
    if (level_index < 0 || level_index >= GetLevelCount()) {
        throw std::out_of_range("Level index is out of range");
    }
    const std::string& path = paths_[level_index];
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Cannot open level: " + path);
    }

    int width = game.GetField().GetWidth();
    int height = game.GetField().GetHeight();
    std::vector<std::string> rows;
    std::string row;
    while (std::getline(file, row)) {
        if (!row.empty() && row.back() == '\r') {
            row.pop_back();
        }
        if (row.size() != static_cast<std::size_t>(width) ||
            rows.size() >= static_cast<std::size_t>(height)) {
            throw std::runtime_error("Wrong level size: " + path);
        }
        rows.push_back(row);
    }
    if (!file.eof() || rows.size() != static_cast<std::size_t>(height)) {
        throw std::runtime_error("Cannot read the full level: " + path);
    }

    int player_count = 0;
    Position player_start(0, 0);
    std::vector<Position> enemies;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            char cell = rows[y][x];
            if (cell == 'P') {
                player_start = Position(x, y);
                player_count += 1;
            } else if (cell == 'E') {
                enemies.push_back(Position(x, y));
            } else if (cell != '.' && cell != '#' && cell != '~') {
                throw std::runtime_error("Unknown symbol in level: " + path);
            }
        }
    }
    if (player_count != 1 || enemies.empty()) {
        throw std::runtime_error("A level needs one player and at least one enemy: " + path);
    }

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (rows[y][x] == '#') {
                game.SetCellType(Position(x, y), CellType::Wall);
            } else if (rows[y][x] == '~') {
                game.SetCellType(Position(x, y), CellType::Swamp);
            }
        }
    }
    game.AddPlayer(PlayerHealth, PlayerEnergy, PlayerAttack, PlayerSpeed, player_start);
    for (const Position& position : enemies) {
        game.AddEnemy(EnemyHealth, EnemyEnergy, EnemyAttack, EnemySpeed, position);
    }
}