#include "RenderStyle.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {
    const std::map<std::string, DisplayMode> ModeNames = {
        {"standard", DisplayMode::Standard},
        {"enemies", DisplayMode::Enemies},
        {"impassable", DisplayMode::Impassable},
        {"status", DisplayMode::StatusCells}
    };

    const std::map<std::string, std::string> Colors = {
        {"none", ""},
        {"green", "\033[32m"},
        {"cyan", "\033[36m"},
        {"red_bg", "\033[97;41m"},
        {"blue_bg", "\033[97;44m"},
        {"yellow_bg", "\033[30;43m"}
    };
}

RenderStyle::RenderStyle() {
    for (int i = 0; i < DisplayModeCount; i++) {
        DisplayMode mode = static_cast<DisplayMode>(i);
        appearances_[{mode, "hidden"}] = {' ', ""};
        appearances_[{mode, "floor"}] = {'.', ""};
        appearances_[{mode, "wall"}] = {'#', ""};
        appearances_[{mode, "swamp"}] = {'~', ""};
        appearances_[{mode, "factory"}] = {'F', ""};
        appearances_[{mode, "player"}] = {'P', ""};
        appearances_[{mode, "enemy"}] = {'E', ""};
    }

    appearances_.at({DisplayMode::Enemies, "enemy"}).color = Colors.at("red_bg");
    appearances_.at({DisplayMode::Impassable, "wall"}).color = Colors.at("blue_bg");
    appearances_.at({DisplayMode::Impassable, "factory"}).color = Colors.at("blue_bg");
    appearances_[{DisplayMode::StatusCells, "status_floor"}] = {'.', Colors.at("yellow_bg")};
    appearances_[{DisplayMode::StatusCells, "status_swamp"}] = {'~', Colors.at("yellow_bg")};
    appearances_[{DisplayMode::StatusCells, "status_player"}] = {'P', Colors.at("yellow_bg")};
    appearances_[{DisplayMode::StatusCells, "status_enemy"}] = {'E', Colors.at("yellow_bg")};
}

const RenderStyle::Appearance& RenderStyle::Get(DisplayMode mode, const std::string& entity) const {
    return appearances_.at({mode, entity});
}

void RenderStyle::Load(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Cannot open " + path);
    }

    std::map<Key, Appearance> loaded;
    std::string line;
    int line_number = 0;
    while (std::getline(file, line)) {
        line_number += 1;
        std::istringstream row(line);
        std::string mode_name;
        if (!(row >> mode_name)) {
            continue;
        }

        std::string entity;
        std::string symbol;
        std::string color_name;
        std::string extra;
        std::string location = path + ", line " + std::to_string(line_number);
        if (!(row >> entity >> symbol >> color_name) || row >> extra ||
            (symbol != "space" && (symbol.size() != 1 || symbol[0] < '!' || symbol[0] > '~'))) {
            throw std::runtime_error("Invalid style entry in " + location);
        }

        auto mode = ModeNames.find(mode_name);
        auto color = Colors.find(color_name);
        if (mode == ModeNames.end() || color == Colors.end()) {
            throw std::runtime_error("Unknown mode or color in " + location);
        }

        Key key(mode->second, entity);
        if (appearances_.count(key) == 0) {
            throw std::runtime_error("Unknown entity for the mode in " + location);
        }

        char glyph = symbol == "space" ? ' ' : symbol[0];
        if (!loaded.emplace(key, Appearance{glyph, color->second}).second) {
            throw std::runtime_error("Duplicate style entry in " + location);
        }
    }

    if (!file.eof() || file.bad() || loaded.size() != appearances_.size()) {
        throw std::runtime_error("Incomplete style in " + path);
    }

    appearances_.swap(loaded);
}