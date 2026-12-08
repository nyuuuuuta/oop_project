#pragma once
#include "Field.h"
#include "Robot.h"
#include "Position.h"
#include "Direction.h"
#include "MoveResult.h"

class MovementSystem{
private:
    Field& field_;

public:
    MovementSystem(Field& field_value);
    
    Position GetTargetPosition(const Position& from, Direction direction) const;
    MoveResult Move(Robot& robot, Direction direction);
};