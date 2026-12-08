#include "InputHandler.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <termios.h>
#include <unistd.h>

namespace {
    struct Control {
        Command command;
        char key;
        const char* name;
    };

    const Control DefaultControls[] = {
        {Command::MoveUp, 'w', "move_up"},
        {Command::MoveDown, 's', "move_down"},
        {Command::MoveLeft, 'a', "move_left"},
        {Command::MoveRight, 'd', "move_right"},
        {Command::UseAbility, 'u', "use_ability"},
        {Command::UseItem, 'i', "use_item"},
        {Command::EndTurn, 'e', "end_turn"},
        {Command::SwitchView, 'v', "switch_view"},
        {Command::Quit, 'q', "quit"},
        {Command::LoadGame, 'l', "load_game"},
        {Command::SaveGame, 'k', "save_game"}
    };

    char NormalizeKey(char key) {
        return static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
    }
}

InputHandler::InputHandler() {
    ResetBindings();
}

void InputHandler::ResetBindings() {
    bindings_.clear();
    for (const Control& control : DefaultControls) {
        bindings_[control.command] = control.key;
    }
}

bool InputHandler::LoadBindings(const std::string& path) {
    ResetBindings();
    std::ifstream file(path);
    if (!file) {
        return false;
    }

    std::map<Command, char> loaded;
    std::set<char> keys;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream row(line);
        std::string key_text;
        if (!(row >> key_text)) {
            continue;
        }

        std::string name;
        std::string extra;
        if (key_text.size() != 1 || !(row >> name) || row >> extra) {
            return false;
        }
        char key = NormalizeKey(key_text[0]);

        Command command = Command::Unknown;
        for (const Control& control : DefaultControls) {
            if (name == control.name) {
                command = control.command;
                break;
            }
        }
        if (command == Command::Unknown || loaded.count(command) != 0 || !keys.insert(key).second) {
            return false;
        }

        loaded[command] = key;
    }

    if (!file.eof() || loaded.size() != bindings_.size()) {
        return false;
    }

    bindings_.swap(loaded);
    return true;
}

const std::map<Command, char>& InputHandler::GetBindings() const {
    return bindings_;
}

Command InputHandler::ConvertSymbol(char symbol) const {
    char key = NormalizeKey(symbol);
    for (const auto& binding : bindings_) {
        if (binding.second == key) {
            return binding.first;
        }
    }
    return Command::Unknown;
}

Command InputHandler::ReadCommand() const {
    termios original{};
    bool changed = false;
    if (tcgetattr(STDIN_FILENO, &original) == 0) {
        termios command_mode = original;
        command_mode.c_lflag &= ~(ICANON | ECHO | ISIG);
        command_mode.c_cc[VMIN] = 1;
        command_mode.c_cc[VTIME] = 0;
        changed = tcsetattr(STDIN_FILENO, TCSANOW, &command_mode) == 0;
    }

    char symbol = 0;
    bool read = static_cast<bool>(std::cin >> symbol);

    if (changed) {
        tcsetattr(STDIN_FILENO, TCSANOW, &original);
    }
    if (!read || symbol == '\x03' || symbol == '\x04') {
        return Command::Quit;
    }
    return ConvertSymbol(symbol);
}

bool InputHandler::ReadNumber(int& value) const {
    if (std::cin >> value) {
        return true;
    }
    if (std::cin.eof()) {
        return false;
    }
    std::cin.clear();
    std::string rest;
    std::getline(std::cin, rest);
    return false;
}

bool InputHandler::IsClosed() const {
    return std::cin.eof();
}