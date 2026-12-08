#pragma once
#include "Game.h"
#include "GameMode.h"
#include <iosfwd>
#include <memory>
#include <string>

class SaveSystem {
private:
    void WriteGame(std::ostream& out, const Game& game, GameMode mode, int level_index) const;
    void WriteRobot(std::ostream& out, const Game& game, const Robot& robot) const;

    void ReadCells(std::istream& in, Game& game) const;
    void ReadRobot(std::istream& in, Game& game) const;
    void ReadFactories(std::istream& in, Game& game) const;

public:
    struct LoadedGame {
        std::unique_ptr<Game> game;
        GameMode mode;
        int level_index;
    };

    LoadedGame Load(const std::string& path) const;
    void Save(const std::string& path, const Game& game, GameMode mode, int level_index) const;
};