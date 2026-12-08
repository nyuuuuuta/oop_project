#include "EnemyController.h"

EnemyController::EnemyController(Field& field_value, MovementSystem& movement_value) : field_(field_value), movement_(movement_value){
}

Direction EnemyController::ChooseDirection(const Position& from, const Position& to, bool primary) const {
    int dx = to.GetPosX() - from.GetPosX();
    int dy = to.GetPosY() - from.GetPosY();
    int abs_dx = dx < 0 ? -dx : dx;
    int abs_dy = dy < 0 ? -dy : dy;
    bool use_x = abs_dx > abs_dy;

    if (primary == false){
        use_x = !use_x;
    }
    if (use_x == true){
        return dx > 0 ? Direction::Right : Direction::Left;
    } else {
        return dy > 0 ? Direction::Down : Direction::Up;
    }
}

MoveResult EnemyController::TryMove(Robot& enemy, const Position& from, Direction direction) {
    if (!field_.CanStand(movement_.GetTargetPosition(from, direction))) {
        return MoveResult::Blocked;
    }
    return movement_.Move(enemy, direction);
}

MoveResult EnemyController::TakeTurn(Robot& enemy, const Robot& target) {
    Position from = field_.GetPosition(enemy);
    Position to = field_.GetPosition(target);
    int dx = to.GetPosX() - from.GetPosX();
    int dy = to.GetPosY() - from.GetPosY();

    MoveResult result = TryMove(enemy, from, ChooseDirection(from, to, true));
    if (result != MoveResult::Blocked) {
        return result;
    }
    if (dx != 0 && dy != 0) {
        return TryMove(enemy, from, ChooseDirection(from, to, false));
    }
    Direction first_side = (dy == 0) ? Direction::Up : Direction::Left;
    Direction second_side = (dy == 0) ? Direction::Down : Direction::Right;
    result = TryMove(enemy, from, first_side);
    if (result != MoveResult::Blocked) {
        return result;
    }
    return TryMove(enemy, from, second_side);
}

