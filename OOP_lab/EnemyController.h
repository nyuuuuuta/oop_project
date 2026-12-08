#pragma once
#include "Field.h"
#include "MoveResult.h"
#include "MovementSystem.h"

class EnemyController{
private:
    Field& field_;
    MovementSystem& movement_;

    Direction ChooseDirection(const Position& from, const Position& to, bool primary) const;

public:
    EnemyController(Field& field_value, MovementSystem& movement_value);
    
    MoveResult TryMove(Robot& enemy, const Position& from, Direction direction);
    MoveResult TakeTurn(Robot& enemy, const Robot& target);
};