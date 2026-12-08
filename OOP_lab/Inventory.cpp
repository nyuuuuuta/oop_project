#include "Inventory.h"
#include <stdexcept>

Inventory::Inventory() : counts_(ItemTypeCount, 0) {
}

void Inventory::Add(ItemType type) {
    counts_[static_cast<int>(type)] += 1;
}

void Inventory::Remove(ItemType type) {
    if (Count(type) == 0) {
        throw std::logic_error("Inventory has no such item");
    }
    counts_[static_cast<int>(type)] -= 1;
}

int Inventory::Count(ItemType type) const {
    return counts_[static_cast<int>(type)];
}

bool Inventory::IsEmpty() const {
    for (int i = 0; i < counts_.size(); i++) {
        if (counts_[i] > 0) {
            return false;
        }
    }
    return true;
}

std::vector<ItemType> Inventory::GetAvailableTypes() const {
    std::vector<ItemType> available;
    for (int i = 0; i < ItemTypeCount; i++) {
        ItemType type = static_cast<ItemType>(i);
        if (Count(type) > 0) {
            available.push_back(type);
        }
    }
    return available;
}

void Inventory::RestoreCount(ItemType type, int count) {
    int index = static_cast<int>(type);
    if (index < 0 || index >= ItemTypeCount || count < 0) {
        throw std::invalid_argument("Invalid inventory item or count");
    }
    counts_[index] = count;
}