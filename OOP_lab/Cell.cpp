#include "Cell.h"
#include <stdexcept>

namespace {
    const int FloorCost = 1;
    const int SwampCost = 2;
}

Cell::Cell(CellType type_value){
    type_ = type_value;
}

CellType Cell::GetType() const {
    return type_;
}

bool Cell::Passable() const {
    return type_ != CellType::Wall && type_ != CellType::Factory;
}

int Cell::GetMoveCost() const {
    if (Passable() == false) {
        throw std::logic_error("Wall cannot be entered, so it has no move cost");
    }
    if (type_ == CellType::Swamp) {
        return SwampCost;
    }
    return FloorCost;
}

const std::vector<StatusType>& Cell::GetStatuses() const {
    return statuses_;
}

void Cell::AddStatus(StatusType type) {
    if (!Passable()) {
        throw std::logic_error("Impassable cell cannot have statuses");
    }
    if (statuses_.size() >= MaxCellStatuses) {
        throw std::logic_error("Cell already has the maximum number of statuses");
    }
    statuses_.push_back(type);
}

void Cell::RemoveStatus(int index) {
    if (index < 0 || index >= statuses_.size()) {
        throw std::out_of_range("Status index is out of range");
    }
    statuses_.erase(statuses_.begin() + index);
}