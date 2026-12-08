#pragma once
#include <vector>
#include "ItemType.h"

class Inventory {
private:
    std::vector<int> counts_;

public:
    Inventory();

    void Add(ItemType type);
    void Remove(ItemType type);
    void RestoreCount(ItemType type, int count);
    int Count(ItemType type) const;
    bool IsEmpty() const;
    std::vector<ItemType> GetAvailableTypes() const;
};