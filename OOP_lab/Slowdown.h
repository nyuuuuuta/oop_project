#pragma once
#include "Status.h"

class Slowdown : public Status {
private:
    int turns_;

public:
    Slowdown(int turns_value);

    StatusType GetType() const override;
    int GetAmount() const override;
    void Increase(int amount) override;
    bool BlocksMovement() const override;
    bool TryBlockAbility() override;
    int AbsorbDamage(int damage) override;
    int OnTurnEnd() override;
    bool IsExpired() const override;
};