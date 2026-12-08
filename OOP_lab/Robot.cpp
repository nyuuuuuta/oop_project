#include "Robot.h"
#include "AreaStrike.h"
#include "Healing.h"
#include "RangedStrike.h"
#include "Teleportation.h"
#include <stdexcept>
#include <utility>

namespace {
    const int MinAttackPower = 5;
    const int HealPercentOfAttack = 50;
    const int HealEnergyCost = 10;
    const int ExperienceToRankUp = 100;
    const int RankUpExperienceStep = 50;
    const int HealthBonusRank = 20;
    const int EnergyBonusRank = 10;
    const int AttackDamageBonusRank = 5;
    const int EnergyRestorePercent = 10;
    const int MinEnergyRestore = 5;
    const int LowHealthPercent = 50;
    const int SpeedGrowthPerRank = 1;
    const int StartVisionRadius = 5;
    const int VisionGrowthPerRank = 1;
}

void Robot::CheckPositive(int value, const char* message) const {
    if (value <= 0){
        throw std::invalid_argument(message);
    }
}

void Robot::CheckNotNegative(int value, const char* message) const {
    if (value < 0) {
        throw std::invalid_argument(message);
    }
}

Robot::Robot(int max_health_value, int max_energy_value, int attack_power_value,  int speed_value, Team team_value) {
    CheckPositive(max_health_value, "Maximum health must be positive");
    CheckPositive(max_energy_value, "Maximum energy must be positive");
    CheckPositive(speed_value, "Speed must be positive");
    if (attack_power_value < MinAttackPower) {
        throw std::invalid_argument("Attack power is below the minimum");
    }
    max_health_ = max_health_value;
    current_health_ = max_health_;
    max_energy_ = max_energy_value;
    current_energy_ = max_energy_;
    attack_power_ = attack_power_value;
    speed_ = speed_value;
    movement_left_ = speed_;
    team_ = team_value;
    rank_ = 1;
    current_experience_ = 0;
    pending_choices_ = 0;
    attack_bonus_ = 0;
    attack_bonus_turns_ = 0;
    experience_to_next_rank_ = ExperienceToRankUp;
    vision_radius_ = StartVisionRadius;
}

int Robot::GetCurrentHealth() const {
    return current_health_;
}

int Robot::GetMaxHealth() const {
    return max_health_;
}

int Robot::GetCurrentEnergy() const {
    return current_energy_;
}

int Robot::GetMaxEnergy() const {
    return max_energy_;
}

int Robot::GetAttackPower() const {
    return attack_power_ + attack_bonus_;
}

int Robot::GetRank() const {
    return rank_;
}

int Robot::GetCurrentExperience() const {
    return current_experience_;
}

int Robot::GetExperienceToNextRank() const {
    return experience_to_next_rank_;
}

Team Robot::GetTeam() const {
    return team_;
}

int Robot::GetSpeed() const {
    return speed_;
}

int Robot::GetMovementLeft() const {
    return movement_left_;
}

int Robot::GetVisionRadius() const {
    return vision_radius_;
}

int Robot::GetAbilityCount() const {
    return abilities_.size();
}

int Robot::GetStatusCount() const {
    return statuses_.size();
}

int Robot::GetPendingChoices() const {
    return pending_choices_;
}

int Robot::FindStatusIndex(StatusType type) const {
    for (int i = 0; i < statuses_.size(); i++) {
        if (statuses_[i]->GetType() == type) {
            return i;
        }
    }
    return -1;
}

int Robot::AbsorbByStatuses(int damage) {
    int remaining = damage;
    for (int i = 0; i < statuses_.size(); i++) {
        remaining = statuses_[i]->AbsorbDamage(remaining);
    }
    RemoveExpiredStatuses();
    return remaining;
}

void Robot::ReduceHealth(int damage){
    CheckNotNegative(damage, "Damage must not be negative");
    int remaining = AbsorbByStatuses(damage);
    current_health_ -= remaining;
    if (current_health_ < 0){
        current_health_ = 0;
    }
}

void Robot::RestoreHealth(int heal){
    CheckNotNegative(heal, "Heal must not be negative");
    current_health_ += heal;
    if (current_health_ > max_health_){
        current_health_ = max_health_;
    }
}

void Robot::ReduceEnergy(int expend_energy){
    CheckNotNegative(expend_energy, "Energy must not be negative");
    if (current_energy_ < expend_energy){
        throw std::logic_error("There is not enough energy for this action");
    }
    current_energy_ -= expend_energy;
}

void Robot::RestoreEnergy(int add_energy){
    CheckNotNegative(add_energy, "Energy must not be negative");
    current_energy_ += add_energy;
    if (current_energy_ > max_energy_){
        current_energy_ = max_energy_;
    }
}

void Robot::RankUp(){
    rank_ += 1;
    pending_choices_ += 1;
    experience_to_next_rank_ += RankUpExperienceStep;
    max_health_ += HealthBonusRank;
    current_health_ = max_health_;
    max_energy_ += EnergyBonusRank;
    current_energy_ = max_energy_;
    attack_power_ += AttackDamageBonusRank;
    speed_ += SpeedGrowthPerRank;
    vision_radius_ += VisionGrowthPerRank;
}

void Robot::GainExperience(int experience){
    if (experience < 0){
        throw std::invalid_argument("Experience must not be negative");
    }
    current_experience_ += experience;
    while (current_experience_ >= experience_to_next_rank_){
        current_experience_ -= experience_to_next_rank_;
        RankUp();
    }
}

void Robot::RestoreEnergyAtTurnEnd(){
    int restore_value = max_energy_ * EnergyRestorePercent / 100;
    if (restore_value < MinEnergyRestore){
        restore_value = MinEnergyRestore;
    }
    RestoreEnergy(restore_value);
}

void Robot::SpendMovement(int movement_value) {
    CheckNotNegative(movement_value, "Movement must not be negative");
    if (movement_left_ < movement_value) {
        throw std::logic_error("There is not enough movement for this action");
    }
    movement_left_ -= movement_value;
}

void Robot::SpendAllMovement() {
    movement_left_ = 0;
}

void Robot::RestoreMovement() {
    movement_left_ = IsMovementBlocked() ? 0 : speed_;
}

void Robot::CheckAbilityIndex(int index) const {
    if (index < 0 || index >= abilities_.size()) {
        throw std::out_of_range("Ability index is out of range");
    }
}

void Robot::AddAbility(AbilityType type, int upgrades) {
    CheckNotNegative(upgrades, "Ability upgrades must not be negative");
    int value = static_cast<int>(type);
    if (value < 0 || value >= AbilityTypeCount) {
        throw std::invalid_argument("Unknown ability type");
    }
    if (HasAbility(type)) {
        throw std::logic_error("Robot already has this ability");
    }
    abilities_.push_back({type, upgrades});
}

void Robot::UpgradeAbility(int index) {
    CheckAbilityIndex(index);
    abilities_[index].upgrades += 1;
}

void Robot::SpendPendingChoice() {
    if (pending_choices_ == 0) {
        throw std::logic_error("There is no pending choice");
    }
    pending_choices_ -= 1;
}

void Robot::AddStatus(std::unique_ptr<Status> status) {
    if (status == nullptr) {
        throw std::invalid_argument("Status must not be null");
    }
    int index = FindStatusIndex(status->GetType());
    if (index >= 0) {
        statuses_[index]->Increase(status->GetAmount());
    } else {
        statuses_.push_back(std::move(status));
    }
    if (IsMovementBlocked()) {
        SpendAllMovement();
    }
}

void Robot::RemoveExpiredStatuses() {
    int i = 0;
    while (i < statuses_.size()) {
        if (statuses_[i]->IsExpired()) {
            statuses_.erase(statuses_.begin() + i);
        } else {
            i++;
        }
    }
}

void Robot::ProcessStatusesAtTurnEnd() {
    if (attack_bonus_turns_ > 0) {
        attack_bonus_turns_ -= 1;
        if (attack_bonus_turns_ == 0) {
            attack_bonus_ = 0;
        }
    }
    int damage = 0;
    for (int i = 0; i < statuses_.size(); i++) {
        damage += statuses_[i]->OnTurnEnd();
    }
    RemoveExpiredStatuses();
    if (damage > 0) {
        ReduceHealth(damage);
    }
}

bool Robot::HasEnoughEnergy(int energy) const {
    if (current_energy_ >= energy) {
        return true;
    } else {
        return false;
    }
}

bool Robot::Interact(Robot& other){
    if (&other == this){
        throw std::invalid_argument("Robot cannot interact with itself");
    }
    if (other.GetTeam() != team_){
        other.ReduceHealth(GetAttackPower());
        return true;
    }
    if (CanHeal() == false){
        return false;
    }
    ReduceEnergy(HealEnergyCost);
    other.RestoreHealth(attack_power_ * HealPercentOfAttack / 100);
    return true;
}

bool Robot::HealthLow() const {
    if (current_health_ < max_health_ * LowHealthPercent / 100){
        return true;
    } else {
        return false;
    }
}

bool Robot::CanHeal() const {
    return HasEnoughEnergy(HealEnergyCost);
}

bool Robot::HasEnoughMovement(int movement_value) const {
    return movement_left_ >= movement_value;
}

bool Robot::HasAbility(AbilityType type) const {
    for (int i = 0; i < abilities_.size(); i++) {
        if (abilities_[i].type == type) {
            return true;
        }
    }
    return false;
}

bool Robot::CanUseAbility(int index) const {
    const LearnedAbility& learned = GetAbility(index);
    return HasEnoughEnergy(AbilityEnergyCost(learned.type, learned.upgrades));
}

bool Robot::ApplyAbility(Ability& ability) {
    int cost = ability.GetEnergyCost();
    if (!HasEnoughEnergy(cost)) {
        return false;
    }
    if (AbilityBlockedByStatus()) {
        ReduceEnergy(cost);
        return false;
    }
    if (!ability.Use()) {
        return false;
    }
    ReduceEnergy(cost);
    return true;
}

bool Robot::UseAbility(int index) {
    const LearnedAbility& learned = GetAbility(index);
    if (learned.type != AbilityType::Healing) {
        return false;
    }
    Healing ability(*this, learned.upgrades);
    return ApplyAbility(ability);
}

bool Robot::UseAreaStrike(int index, Field& field) {
    const LearnedAbility& learned = GetAbility(index);
    if (learned.type != AbilityType::AreaStrike) {
        return false;
    }
    AreaStrike ability(*this, field, learned.upgrades);
    return ApplyAbility(ability);
}

bool Robot::UseAbilityAt(int index, Field& field, const Position& target) {
    const LearnedAbility& learned = GetAbility(index);
    if (learned.type == AbilityType::RangedStrike) {
        RangedStrike ability(*this, field, target, learned.upgrades);
        return ApplyAbility(ability);
    }
    if (learned.type == AbilityType::Teleportation) {
        Teleportation ability(*this, field, target, learned.upgrades);
        return ApplyAbility(ability);
    }
    return false;
}

bool Robot::AbilityBlockedByStatus() {
    bool blocked = false;
    for (int i = 0; i < statuses_.size(); i++) {
        if (statuses_[i]->TryBlockAbility()) {
            blocked = true;
        }
    }
    RemoveExpiredStatuses();
    return blocked;
}

bool Robot::HasStatus(StatusType type) const {
    return FindStatusIndex(type) >= 0;
}

bool Robot::IsMovementBlocked() const {
    for (int i = 0; i < statuses_.size(); i++) {
        if (statuses_[i]->BlocksMovement()) {
            return true;
        }
    }
    return false;
}

const LearnedAbility& Robot::GetAbility(int index) const {
    CheckAbilityIndex(index);
    return abilities_[index];
}

std::vector<AbilityType> Robot::GetMissingAbilityTypes() const {
    std::vector<AbilityType> missing;
    for (int i = 0; i < AbilityTypeCount; i++) {
        AbilityType type = static_cast<AbilityType>(i);
        if (!HasAbility(type)) {
            missing.push_back(type);
        }
    }
    return missing;
}

const Status& Robot::GetStatus(int index) const {
    if (index < 0 || index >= statuses_.size()) {
        throw std::out_of_range("Status index is out of range");
    }
    return *statuses_[index];
}

int Robot::GetAttackBonus() const {
    return attack_bonus_;
}

int Robot::GetAttackBonusTurns() const {
    return attack_bonus_turns_;
}

void Robot::AddAttackBonus(int bonus, int turns) {
    CheckPositive(bonus, "Attack bonus must be positive");
    CheckPositive(turns, "Attack bonus duration must be positive");
    attack_bonus_ = bonus;
    attack_bonus_turns_ = turns;
}

void Robot::PrepareForNextLevel() {
    current_energy_ = max_energy_;
    statuses_.clear();
    attack_bonus_ = 0;
    attack_bonus_turns_ = 0;
    RestoreMovement();
}

void Robot::RestoreVitals(int health, int energy, int movement) {
    CheckNotNegative(health, "Health must not be negative");
    CheckNotNegative(energy, "Energy must not be negative");
    CheckNotNegative(movement, "Movement must not be negative");

    if (health > max_health_ || energy > max_energy_ || movement > speed_) {
        throw std::invalid_argument("Robot values exceed their limits");
    }
    if (movement != 0 && IsMovementBlocked()) {
        throw std::invalid_argument("Blocked robot has remaining movement");
    }

    current_health_ = health;
    current_energy_ = energy;
    movement_left_ = movement;
}

void Robot::RestoreProgress(int rank, int experience, int next_rank_experience, int vision, int pending_choices) {
    CheckPositive(rank, "Rank must be positive");
    CheckPositive(next_rank_experience, "Next rank experience must be positive");
    CheckPositive(vision, "Vision radius must be positive");
    CheckNotNegative(experience, "Experience must not be negative");
    CheckNotNegative(pending_choices, "Pending choices must not be negative");

    if (experience >= next_rank_experience || pending_choices >= rank) {
        throw std::invalid_argument("Invalid robot progress");
    }

    rank_ = rank;
    current_experience_ = experience;
    experience_to_next_rank_ = next_rank_experience;
    vision_radius_ = vision;
    pending_choices_ = pending_choices;
}