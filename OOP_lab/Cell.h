#pragma once
#include "CellType.h"
#include <vector>
#include "StatusType.h"

const int MaxCellStatuses = 2;

class Cell {
private:
    CellType type_;
    std::vector<StatusType> statuses_;

public:
    Cell(CellType type_value);

    CellType GetType() const;
    bool Passable() const;
    int GetMoveCost() const;
    const std::vector<StatusType>& GetStatuses() const;
    void AddStatus(StatusType type);
    void RemoveStatus(int index);
};