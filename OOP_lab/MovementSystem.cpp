#include "MovementSystem.h"

MovementSystem::MovementSystem(Field& field_value) : field_(field_value) {
}

Position MovementSystem::GetTargetPosition(const Position& from, Direction direction) const{
    int new_x = from.GetPosX();
    int new_y = from.GetPosY();

    switch (direction) {
        case Direction::Up:
            new_y -= 1;
            break;
        case Direction::Down:
            new_y += 1;
            break;
        case Direction::Left:
            new_x -= 1;
            break;
        case Direction::Right:
            new_x += 1;
            break;
    }

    return Position(new_x, new_y);
}

MoveResult MovementSystem::Move(Robot& robot, Direction direction){
    if (robot.GetMovementLeft() == 0) {
        return MoveResult::Blocked;
    }
    Position current = field_.GetPosition(robot);
    Position target = GetTargetPosition(current, direction);

    if (field_.CanStand(target) == false){
        return MoveResult::Blocked;
    }
    Robot* other = field_.GetRobotAt(target);
    if (other != nullptr) {
        robot.Interact(*other);
        robot.SpendAllMovement();
        return MoveResult::Interacted;
    }
    int cost = field_.GetCell(target).GetMoveCost();
    if (!robot.HasEnoughMovement(cost)) {
        return MoveResult::Blocked;
    }
    robot.SpendMovement(cost);
    field_.ChangePosition(robot, target);
    return MoveResult::Moved;
}
