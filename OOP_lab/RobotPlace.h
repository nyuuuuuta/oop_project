#pragma once
#include "Position.h"
#include "Robot.h"

class RobotPlace{
private:
    Robot* robot_;
    Position position_;

public:
    RobotPlace(Robot* robot_value, const Position& position_value);
    
    Robot* GetRobot() const;
    const Position& GetPosition() const;
    void SetPosition(const Position& position_value);
};