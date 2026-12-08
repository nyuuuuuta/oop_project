#include "Position.h"

Position::Position(int x_value, int y_value){
    x_ = x_value;
    y_ = y_value;
}

int Position::GetPosX() const {
    return x_;
}

int Position::GetPosY() const {
    return y_;
}

int Position::DistanceTo(const Position& other) const {
    int dx = other.GetPosX() - x_;
    int dy = other.GetPosY() - y_;
    int abs_dx = dx < 0 ? -dx : dx;
    int abs_dy = dy < 0 ? -dy : dy;
    return abs_dx > abs_dy ? abs_dx : abs_dy;
}

bool Position::WithinRadius(const Position& other, int radius) const {
    return DistanceTo(other) <= radius;
}

bool Position::Comparison(const Position& other) const {
    if (GetPosX() == other.GetPosX() and GetPosY() == other.GetPosY()){
        return true;
    } else {
        return false;
    }
}