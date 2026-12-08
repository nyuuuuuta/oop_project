#pragma once
#include <memory>
#include <vector>
#include "Team.h"
#include "Ability.h"
#include "Status.h"
#include "AbilityType.h"

class Field; 
class Position;

class Robot {
private:
    std::vector<LearnedAbility> abilities_;
    std::vector<std::unique_ptr<Status>> statuses_;

    void CheckNotNegative(int value, const char* message) const;
    void CheckPositive(int value, const char* message) const;
    void RankUp();
    void CheckAbilityIndex(int index) const;
    void RemoveExpiredStatuses();

    int current_health_; 
    int max_health_; 
    int current_energy_;
    int max_energy_;
    int attack_power_;
    int rank_;
    int current_experience_;
    int experience_to_next_rank_;
    int speed_;
    int movement_left_;
    int vision_radius_;
    int pending_choices_;
    int attack_bonus_;
    int attack_bonus_turns_;

    int FindStatusIndex(StatusType type) const;
    int AbsorbByStatuses(int damage);

    bool AbilityBlockedByStatus();
    bool ApplyAbility(Ability& ability);

    Team team_;

public:
    Robot(int max_health_value, int max_energy_value, int attack_power_value, int speed_value, Team team_value);

    int GetCurrentHealth() const; 
    int GetMaxHealth() const; 
    int GetCurrentEnergy() const;
    int GetMaxEnergy() const;
    int GetAttackPower() const;
    int GetRank() const;
    int GetCurrentExperience() const;
    int GetExperienceToNextRank() const;
    int GetSpeed() const;
    int GetMovementLeft() const;
    int GetVisionRadius() const;
    int GetAbilityCount() const;
    int GetPendingChoices() const;
    int GetStatusCount() const;
    int GetAttackBonus() const;
    int GetAttackBonusTurns() const;

    void ReduceHealth(int damage); 
    void RestoreHealth(int heal); 
    void ReduceEnergy(int expend_energy);
    void RestoreEnergy(int add_energy);
    void GainExperience(int experience);
    void RestoreEnergyAtTurnEnd();
    void SpendMovement(int movement_value);
    void SpendAllMovement();
    void RestoreMovement();
    void PrepareForNextLevel();
    void RestoreVitals(int health, int energy, int movement);
    void RestoreProgress(int rank, int experience, int next_rank_experience, int vision, int pending_choices);
    void AddAbility(AbilityType type, int upgrades = 0);
    void UpgradeAbility(int index);
    void SpendPendingChoice();
    void AddStatus(std::unique_ptr<Status> status);
    void ProcessStatusesAtTurnEnd();
    void AddAttackBonus(int bonus, int turns);

    bool HasEnoughEnergy(int energy) const;
    bool HasEnoughMovement(int movement_value) const;
    bool Interact(Robot& other);
    bool HealthLow() const;
    bool CanHeal() const;
    bool HasAbility(AbilityType type) const;
    bool CanUseAbility(int index) const;
    bool UseAbility(int index);
    bool UseAreaStrike(int index, Field& field);
    bool UseAbilityAt(int index, Field& field, const Position& target);
    bool HasStatus(StatusType type) const;
    bool IsMovementBlocked() const;

    Team GetTeam() const;

    const Status& GetStatus(int index) const;
    const LearnedAbility& GetAbility(int index) const;
    std::vector<AbilityType> GetMissingAbilityTypes() const;
};