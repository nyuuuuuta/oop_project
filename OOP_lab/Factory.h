#pragma once
#include <vector>
#include "Position.h"

class Factory {
private:
    Position position_;
    int period_;
    int turns_left_;
    int enemy_max_health_;
    int enemy_max_energy_;
    int enemy_attack_;
    int enemy_speed_;

public:
    Factory(const Position& position, int period, int max_health, int max_energy, int attack, int speed);

    bool Tick();
    std::vector<Position> GetCells() const;
    std::vector<Position> GetNeighborPositions() const;

    const Position& GetPosition() const;
    void RestoreTimer(int turns_left);
    int GetPeriod() const;
    int GetTurnsLeft() const;
    int GetEnemyMaxHealth() const;
    int GetEnemyMaxEnergy() const;
    int GetEnemyAttack() const;
    int GetEnemySpeed() const;
};