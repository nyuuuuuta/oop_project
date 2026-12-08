#pragma once
#include <vector>
#include "Position.h"
#include "Cell.h"
#include "RobotPlace.h"

class Field {
private:
    int width_;
    int height_;
    std::vector<std::vector<Cell>> cells_;
    std::vector<RobotPlace> placements_;

    int FindPlacementIndex(const Robot&) const;
    void CheckCanPlace(const Position&) const;
    void CheckRobot(const Robot&) const;

public:
    Field(int width_value, int height_value);

    int GetWidth() const;
    int GetHeight() const;
    const Cell& GetCell(const Position&) const;
    const Position& GetPosition(const Robot&) const;
    Robot* GetRobotAt(const Position&) const;

    bool Inside(const Position&) const;
    bool CanStand(const Position&) const;
    bool Occupied(const Position&) const;
   
    void PlaceRobot(Robot&, const Position&);  
    void RemoveRobot(const Robot&);
    void SetCellType(const Position&, CellType);
    void ChangePosition(const Robot&, const Position&);
    void AddCellStatus(const Position&, StatusType);
    void RemoveCellStatus(const Position&, int index);
};