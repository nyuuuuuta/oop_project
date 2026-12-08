#include "RobotPlace.h"

RobotPlace::RobotPlace(Robot* robot_value, const Position& position_value) : robot_(robot_value), position_(position_value) {
}

Robot* RobotPlace::GetRobot() const {
    return robot_;
}

const Position& RobotPlace::GetPosition() const {
    return position_;
}

void RobotPlace::SetPosition(const Position& position_value){
    position_ = position_value;
}