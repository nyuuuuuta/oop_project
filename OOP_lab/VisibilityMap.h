#pragma once

#include <vector>

#include "Field.h"
#include "Position.h"

class VisibilityMap {
private:
    std::vector<std::vector<bool>> known_walls_;
    bool Inside(const Position& position) const;

public:
    VisibilityMap(int width_value, int height_value);

    void Update(const Field& field, const Position& center, int radius);
    void RememberWall(const Position& position);
    bool InRadius(const Position& center, int radius, const Position& position) const;
    bool KnownWall(const Position& position) const;
};