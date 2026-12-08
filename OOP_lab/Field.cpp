#include <vector>
#include <stdexcept>
#include "Field.h"

namespace{
    const int MinFieldSize = 5;
    const int MaxFieldSize = 50;
}

Field::Field(int width_value, int height_value){
    if (width_value < MinFieldSize or width_value > MaxFieldSize or height_value < MinFieldSize or height_value > MaxFieldSize){
        throw std::invalid_argument("Incorrect field parameters");
    }
    width_ = width_value;
    height_ = height_value;
    cells_ = std::vector<std::vector<Cell>>(height_, std::vector<Cell>(width_, Cell(CellType::Floor)));
}

int Field::GetWidth() const {
    return width_;
}

int Field::GetHeight() const {
    return height_;
}

bool Field::Inside(const Position& position) const {
    if (0 <= position.GetPosX() and position.GetPosX() < width_ and 0 <= position.GetPosY() and position.GetPosY() < height_){
        return true;
    } else {
        return false;
    }
}

const Cell& Field::GetCell(const Position& position) const {
    if (Inside(position) == false){
        throw std::out_of_range("The cell is outside the field");
    }
    return cells_[position.GetPosY()][position.GetPosX()];
}

bool Field::CanStand(const Position& position) const {
    if (Inside(position) == false){
        return false;
    } else {
        return cells_[position.GetPosY()][position.GetPosX()].Passable();
    }
}

void Field::SetCellType(const Position& position, CellType type){
    if (Inside(position) == false){
        throw std::out_of_range("The cell is outside the field");
    }
    cells_[position.GetPosY()][position.GetPosX()] = Cell(type);
}

int Field::FindPlacementIndex(const Robot& robot) const {
    for (int i = 0; i < placements_.size(); i++){
        if (placements_[i].GetRobot() == &robot){
            return i;
        }
    }
    return -1;
}

Robot* Field::GetRobotAt(const Position& position) const {
    for (int i = 0; i < placements_.size(); i++){
        if (placements_[i].GetPosition().Comparison(position) == true){
            return placements_[i].GetRobot();
        } 
    }
    return nullptr;
}

bool Field::Occupied(const Position& position) const {
    if (GetRobotAt(position) != nullptr){
        return true;
    } else {
        return false;
    }
}

void Field::CheckCanPlace(const Position& position) const{
     if (Inside(position) == false){
        throw std::out_of_range("The cell is outside the field");
    }
    if (CanStand(position) == false){
        throw std::invalid_argument("It's a wall, so the cell is impassable");
    }
    if (Occupied(position) == true){
        throw std::invalid_argument("It's impossible to get up here, this cell is already occupied");        
    }
}

void Field::CheckRobot(const Robot& robot) const {
    int index = FindPlacementIndex(robot);
    if (index == -1){
        throw std::invalid_argument("There is no such robot on the field");
    }
}

void Field::PlaceRobot(Robot& robot, const Position& position) {
    CheckCanPlace(position);
    if (FindPlacementIndex(robot) != -1){
        throw std::logic_error("This robot has already been placed on the field");
    }
    placements_.push_back(RobotPlace(&robot, position));
}

void Field::ChangePosition(const Robot& robot, const Position& new_position){
    CheckRobot(robot);
    CheckCanPlace(new_position);
    int index = FindPlacementIndex(robot);
    placements_[index].SetPosition(new_position);
}

const Position& Field::GetPosition(const Robot& robot) const {
    CheckRobot(robot);
    int index = FindPlacementIndex(robot);
    return placements_[index].GetPosition();
}

void Field::RemoveRobot(const Robot& robot){
    CheckRobot(robot);
    int index = FindPlacementIndex(robot);
    placements_.erase(placements_.begin() + index);
}

void Field::AddCellStatus(const Position& position, StatusType type) {
    if (Inside(position) == false){
        throw std::out_of_range("The cell is outside the field");
    }
    cells_[position.GetPosY()][position.GetPosX()].AddStatus(type);
}

void Field::RemoveCellStatus(const Position& position, int index) {
    if (Inside(position) == false){
        throw std::out_of_range("The cell is outside the field");
    }
    cells_[position.GetPosY()][position.GetPosX()].RemoveStatus(index);
}