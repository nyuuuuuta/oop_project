#pragma once
#include "Status.h"

class Overload : public Status {
private:
    bool active_;

public:
    Overload();

    StatusType GetType() const override;
    int GetAmount() const override;
    void Increase(int amount) override;
    bool BlocksMovement() const override;
    bool TryBlockAbility() override;
    int AbsorbDamage(int damage) override;
    int OnTurnEnd() override;
    bool IsExpired() const override;
};