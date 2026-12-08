#include "SaveSystem.h"
#include "Game.h"
#include "Burning.h"
#include "Overload.h"
#include "Shield.h"
#include "Slowdown.h"
#include <set>
#include <utility>
#include <filesystem>
#include <fstream>
#include <stdexcept>

void SaveSystem::Save(const std::string& path, const Game& game, GameMode mode, int level_index) const {
    std::string temporary_path = path + ".tmp";
    std::ofstream out(temporary_path);
    if (!out) {
        throw std::runtime_error("Cannot open save file");
    }

    try {
        WriteGame(out, game, mode, level_index);
        out.close();
        if (!out) {
            throw std::runtime_error("Cannot write save file");
        }
        std::filesystem::rename(temporary_path, path);
    } catch (...) {
        if (out.is_open()) {
            out.close();
        }
        std::error_code error;
        std::filesystem::remove(temporary_path, error);
        throw;
    }
}

void SaveSystem::WriteGame(std::ostream& out, const Game& game, GameMode mode, int level_index) const {
    const Field& field = game.GetField();
    out << "OOP_LAB_SAVE 1\n";
    out << "session " << static_cast<int>(mode) << ' ' << level_index << ' '
        << game.GetTurnNumber() << ' ' << field.GetWidth() << ' ' << field.GetHeight() << '\n';

    out << "cells\n";
    for (int y = 0; y < field.GetHeight(); y++) {
        for (int x = 0; x < field.GetWidth(); x++) {
            Position position(x, y);
            const Cell& cell = field.GetCell(position);
            out << "cell " << static_cast<int>(cell.GetType()) << ' ' << game.KnownWall(position)
                << ' ' << cell.GetStatuses().size();

            for (StatusType status : cell.GetStatuses()) {
                out << ' ' << static_cast<int>(status);
            }
            out << '\n';
        }
    }

    out << "robots " << game.GetRobots().size() << '\n';
    for (const std::unique_ptr<Robot>& robot : game.GetRobots()) {
        WriteRobot(out, game, *robot);
    }

    out << "factories " << game.GetFactories().size() << '\n';
    for (const Factory& factory : game.GetFactories()) {
        const Position& position = factory.GetPosition();
        out << "factory " << position.GetPosX() << ' ' << position.GetPosY() << ' '
            << factory.GetPeriod() << ' ' << factory.GetTurnsLeft() << ' '
            << factory.GetEnemyMaxHealth() << ' ' << factory.GetEnemyMaxEnergy() << ' '
            << factory.GetEnemyAttack() << ' ' << factory.GetEnemySpeed() << '\n';
    }

    out << "inventory";
    for (int i = 0; i < ItemTypeCount; i++) {
        out << ' ' << game.GetInventory().Count(static_cast<ItemType>(i));
    }
    out << "\nend\n";
}

void SaveSystem::WriteRobot(std::ostream& out, const Game& game, const Robot& robot) const {
    const Position& position = game.GetField().GetPosition(robot);
    int base_attack = robot.GetAttackPower() - robot.GetAttackBonus();
    out << "robot " << static_cast<int>(robot.GetTeam()) << ' '
        << position.GetPosX() << ' ' << position.GetPosY() << ' '
        << robot.GetMaxHealth() << ' ' << robot.GetCurrentHealth() << ' '
        << robot.GetMaxEnergy() << ' ' << robot.GetCurrentEnergy() << ' '
        << base_attack << ' ' << robot.GetSpeed() << ' ' << robot.GetMovementLeft() << ' '
        << robot.GetRank() << ' ' << robot.GetCurrentExperience() << ' '
        << robot.GetExperienceToNextRank() << ' ' << robot.GetVisionRadius() << ' '
        << robot.GetPendingChoices() << ' ' << robot.GetAttackBonus() << ' '
        << robot.GetAttackBonusTurns() << '\n';

    out << "abilities " << robot.GetAbilityCount() << '\n';
    for (int i = 0; i < robot.GetAbilityCount(); i++) {
        const LearnedAbility& ability = robot.GetAbility(i);
        out << "ability " << static_cast<int>(ability.type) << ' ' << ability.upgrades << '\n';
    }

    out << "statuses " << robot.GetStatusCount() << '\n';
    for (int i = 0; i < robot.GetStatusCount(); i++) {
        const Status& status = robot.GetStatus(i);
        out << "status " << static_cast<int>(status.GetType()) << ' ' << status.GetAmount() << '\n';
    }
}

namespace {
    const int MaxSavedValue = 1000000;

    void Expect(std::istream& in, const char* expected) {
        std::string token;
        if (!(in >> token) || token != expected) {
            throw std::runtime_error(std::string("Expected ") + expected + " in save file");
        }
    }

    int ReadInt(std::istream& in, int min, int max, const char* name) {
        int value;
        if (!(in >> value) || value < min || value > max) {
            throw std::runtime_error(std::string("Invalid ") + name + " in save file");
        }
        return value;
    }

    std::unique_ptr<Status> ReadStatus(std::istream& in) {
        Expect(in, "status");
        int type = ReadInt(in, 0, static_cast<int>(StatusType::Shield), "robot status type");
        int amount = ReadInt(in, 1, MaxSavedValue, "robot status amount");

        switch (static_cast<StatusType>(type)) {
            case StatusType::Slowdown:
                return std::make_unique<Slowdown>(amount);
            case StatusType::Overload:
                if (amount == 1) {
                    return std::make_unique<Overload>();
                }
                break;
            case StatusType::Burning:
                return std::make_unique<Burning>(amount);
            case StatusType::Shield:
                return std::make_unique<Shield>(amount);
            default:
                break;
        }
        throw std::runtime_error("Invalid robot status in save file");
    }
}

SaveSystem::LoadedGame SaveSystem::Load(const std::string& path) const {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("Cannot open save file");
    }

    Expect(in, "OOP_LAB_SAVE");
    ReadInt(in, 1, 1, "save version");
    Expect(in, "session");
    GameMode mode = static_cast<GameMode>(ReadInt(in, 1, 3, "game mode"));
    int level_index = ReadInt(in, 0, MaxSavedValue, "level index");
    int turn = ReadInt(in, 1, MaxSavedValue, "turn number");
    int width = ReadInt(in, 5, 50, "field width");
    int height = ReadInt(in, 5, 50, "field height");

    std::unique_ptr<Game> game = std::make_unique<Game>(width, height);
    game->RestoreTurnNumber(turn);
    ReadCells(in, *game);

    Expect(in, "robots");
    int robot_count = ReadInt(in, 2, width * height, "robot count");
    for (int i = 0; i < robot_count; i++) {
        ReadRobot(in, *game);
    }
    if (game->GetPlayer() == nullptr) {
        throw std::runtime_error("Save file has no player");
    }

    ReadFactories(in, *game);
    Expect(in, "inventory");
    for (int i = 0; i < ItemTypeCount; i++) {
        int count = ReadInt(in, 0, MaxSavedValue, "item count");
        game->RestoreItemCount(static_cast<ItemType>(i), count);
    }

    Expect(in, "end");
    in >> std::ws;
    if (!in.eof() || in.bad()) {
        throw std::runtime_error("Unexpected data after save file");
    }
    return {std::move(game), mode, level_index};
}

void SaveSystem::ReadCells(std::istream& in, Game& game) const {
    Expect(in, "cells");
    const Field& field = game.GetField();
    for (int y = 0; y < field.GetHeight(); y++) {
        for (int x = 0; x < field.GetWidth(); x++) {
            Expect(in, "cell");
            CellType type = static_cast<CellType>(
                ReadInt(in, 0, static_cast<int>(CellType::Factory), "cell type"));
            int known_wall = ReadInt(in, 0, 1, "wall visibility");
            int count = ReadInt(in, 0, MaxCellStatuses, "cell status count");

            Position position(x, y);
            game.SetCellType(position, type);
            if (known_wall != 0) {
                game.RememberWall(position);
            }

            if (count != 0 && !field.CanStand(position)) {
                throw std::runtime_error("Impassable cell has statuses");
            }
            for (int i = 0; i < count; i++) {
                int status = ReadInt(in, 0, StatusTypeCount - 1, "cell status type");
                game.AddCellStatus(position, static_cast<StatusType>(status));
            }
        }
    }
}

void SaveSystem::ReadRobot(std::istream& in, Game& game) const {
    Expect(in, "robot");
    Team team = static_cast<Team>(ReadInt(in, 0, 1, "robot team"));
    const Field& field = game.GetField();
    int x = ReadInt(in, 0, field.GetWidth() - 1, "robot x");
    int y = ReadInt(in, 0, field.GetHeight() - 1, "robot y");

    int max_health, health, max_energy, energy, attack, speed, movement;
    int rank, experience, next_rank_experience, vision, pending_choices;
    int attack_bonus, attack_bonus_turns;
    if (!(in >> max_health >> health >> max_energy >> energy >> attack >> speed >> movement
             >> rank >> experience >> next_rank_experience >> vision >> pending_choices
             >> attack_bonus >> attack_bonus_turns)) {
        throw std::runtime_error("Cannot read robot values");
    }
    if (health == 0) {
        throw std::runtime_error("Active game contains a dead robot");
    }

    try {
        Robot& robot = game.AddRobot(max_health, max_energy, attack, speed, Position(x, y), team);
        robot.RestoreProgress(rank, experience, next_rank_experience, vision, pending_choices);
        if (attack_bonus != 0 || attack_bonus_turns != 0) {
            robot.AddAttackBonus(attack_bonus, attack_bonus_turns);
        }

        Expect(in, "abilities");
        int ability_count = ReadInt(in, 0, AbilityTypeCount, "ability count");
        for (int i = 0; i < ability_count; i++) {
            Expect(in, "ability");
            AbilityType type = static_cast<AbilityType>(
                ReadInt(in, 0, AbilityTypeCount - 1, "ability type"));
            int upgrades = ReadInt(in, 0, MaxSavedValue, "ability upgrades");
            robot.AddAbility(type, upgrades);
        }

        Expect(in, "statuses");
        int status_count = ReadInt(in, 0, StatusTypeCount - 1, "robot status count");
        for (int i = 0; i < status_count; i++) {
            std::unique_ptr<Status> status = ReadStatus(in);
            if (robot.HasStatus(status->GetType())) {
                throw std::runtime_error("Duplicate robot status in save file");
            }
            robot.AddStatus(std::move(status));
        }
        robot.RestoreVitals(health, energy, movement);
    } catch (const std::logic_error& error) {
        throw std::runtime_error(error.what());
    }
}

void SaveSystem::ReadFactories(std::istream& in, Game& game) const {
    Expect(in, "factories");
    const Field& field = game.GetField();
    int factory_cell_count = 0;
    for (int y = 0; y < field.GetHeight(); y++) {
        for (int x = 0; x < field.GetWidth(); x++) {
            if (field.GetCell(Position(x, y)).GetType() == CellType::Factory) {
                factory_cell_count += 1;
            }
        }
    }

    int count = ReadInt(in, 0, factory_cell_count / 4, "factory count");
    std::set<std::pair<int, int>> used_cells;
    for (int i = 0; i < count; i++) {
        Expect(in, "factory");
        int x = ReadInt(in, 0, field.GetWidth() - 2, "factory x");
        int y = ReadInt(in, 0, field.GetHeight() - 2, "factory y");
        int period = ReadInt(in, 1, MaxSavedValue, "factory period");
        int turns_left = ReadInt(in, 1, period, "factory timer");
        int health = ReadInt(in, 1, MaxSavedValue, "factory enemy health");
        int energy = ReadInt(in, 1, MaxSavedValue, "factory enemy energy");
        int attack = ReadInt(in, 5, MaxSavedValue, "factory enemy attack");
        int speed = ReadInt(in, 1, MaxSavedValue, "factory enemy speed");

        Factory factory(Position(x, y), period, health, energy, attack, speed);
        for (const Position& cell : factory.GetCells()) {
            if (field.GetCell(cell).GetType() != CellType::Factory ||
                !used_cells.emplace(cell.GetPosX(), cell.GetPosY()).second) {
                throw std::runtime_error("Invalid factory placement in save file");
            }
        }
        factory.RestoreTimer(turns_left);
        game.AddFactory(factory);
    }

    if (used_cells.size() != static_cast<std::size_t>(factory_cell_count)) {
        throw std::runtime_error("Unmatched factory cells in save file");
    }
}