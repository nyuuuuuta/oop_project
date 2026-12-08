#pragma once

class Position {
private:
    int x_;
    int y_;

public:
    Position(int x_value, int y_value);

    int GetPosX() const;
    int GetPosY() const;
    int DistanceTo(const Position& other) const;
    
    bool WithinRadius(const Position& other, int radius) const;
    bool Comparison(const Position& other) const;
};