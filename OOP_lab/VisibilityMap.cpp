#include "VisibilityMap.h"
#include <stdexcept>

VisibilityMap::VisibilityMap(int width_value, int height_value) : known_walls_(height_value, std::vector<bool>(width_value, false)) {
}

bool VisibilityMap::InRadius(const Position& center, int radius, const Position& position) const {
    return center.WithinRadius(position, radius);
}

void VisibilityMap::Update(const Field& field, const Position& center, int radius) {
    for (int y = 0; y < field.GetHeight(); y++) {
        for (int x = 0; x < field.GetWidth(); x++) {
            Position position(x, y);
            if (InRadius(center, radius, position) &&
                field.GetCell(position).GetType() == CellType::Wall) {
                known_walls_[y][x] = true;
            }
        }
    }
}

bool VisibilityMap::Inside(const Position& position) const {
    int x = position.GetPosX();
    int y = position.GetPosY();
    return y >= 0 && y < static_cast<int>(known_walls_.size()) &&
           x >= 0 && x < static_cast<int>(known_walls_[y].size());
}

bool VisibilityMap::KnownWall(const Position& position) const {
    return Inside(position) && known_walls_[position.GetPosY()][position.GetPosX()];
}

void VisibilityMap::RememberWall(const Position& position) {
    if (!Inside(position)) {
        throw std::out_of_range("Known wall is outside the field");
    }
    known_walls_[position.GetPosY()][position.GetPosX()] = true;
}