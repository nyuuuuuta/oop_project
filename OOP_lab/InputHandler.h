#pragma once

#include <map>
#include <string>
#include "Command.h"

class InputHandler {
private:
    std::map<Command, char> bindings_;

    void ResetBindings();
    Command ConvertSymbol(char symbol) const;

public:
    InputHandler();

    bool LoadBindings(const std::string& path);
    const std::map<Command, char>& GetBindings() const;
    Command ReadCommand() const;
    bool ReadNumber(int& value) const;
    bool IsClosed() const;
};