#pragma once
#include "DisplayMode.h"
#include <map>
#include <string>
#include <utility>

class RenderStyle {
public:
    struct Appearance {
        char symbol;
        std::string color;
    };

private:
    using Key = std::pair<DisplayMode, std::string>;
    std::map<Key, Appearance> appearances_;

public:
    RenderStyle();
    const Appearance& Get(DisplayMode mode, const std::string& entity) const;
    void Load(const std::string& path);
};