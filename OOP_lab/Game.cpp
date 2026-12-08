#include <stdexcept>
#include <cstdlib>
#include <utility>
#include "Game.h"
#include "Burning.h"
#include "Overload.h"
#include "Shield.h"
#include "Slowdown.h"


namespace {
    const int ExperienceForKill = 100;
    const int MinTeleportGain = 3;
    const int CellSlowdownTurns = 1;
    const int CellBurningTurns = 3;
    const int CellShieldAmount = 15;
    const int HealthPotionHeal = 40;
    const int EnergyCellRestore = 30;
    const int AttackBoostBonus = 10;
    const int AttackBoostTurns = 3;
}

Game::Game(int width_value, int height_value) : field_(width_value, height_value), movement_(field_), controller_(field_, movement_), visibility_(width_value, height_value){
    player_ = nullptr;
    turn_number_ = 1;
}

Robot& Game::AddRobot(int max_health, int max_energy, int attack, int speed, const Position& position, Team team){
    if (team == Team::Player && player_ != nullptr) {
        throw std::logic_error("Such a player already exists");
    }

    std::unique_ptr<Robot> robot = std::make_unique<Robot>(max_health, max_energy, attack, speed, team);
    field_.PlaceRobot(*robot, position);
    Robot& result = *robot;
    robots_.push_back(std::move(robot));

    if (team == Team::Player) {
        player_ = &result;
    }
    return result;
}

Robot& Game::AddPlayer(int max_health, int max_energy, int attack, int speed, const Position& position){
    Robot& robot = AddRobot(max_health, max_energy, attack, speed, position, Team::Player);
    UpdateVisibility();
    return robot;
}

Robot& Game::AddEnemy(int max_health, int max_energy, int attack, int speed, const Position& position){
    Robot& enemy = AddRobot(max_health, max_energy, attack, speed, position, Team::Enemy);
    AbilityType type = (std::rand() % 2 == 0) ? AbilityType::Healing : AbilityType::Teleportation;
    enemy.AddAbility(type);
    return enemy;
}

int Game::GetTurnNumber() const {
    return turn_number_;
}

const Field& Game::GetField() const {
    return field_;
}

Robot* Game::GetPlayer() const {
    return player_;
}

const std::vector<std::unique_ptr<Robot>>& Game::GetRobots() const {
    return robots_;
}

bool Game::PlayerDead() const {
    if (player_ != nullptr and player_->GetCurrentHealth() == 0){
        return true;
    } else {
        return false;
    }
}

bool Game::PlayerCanMove() const {
    if (player_ == nullptr || player_->GetMovementLeft() == 0) {
        return false;
    }
    Position from = field_.GetPosition(*player_);
    Direction directions[4] = {Direction::Up, Direction::Down, Direction::Left, Direction::Right};
    for (int i = 0; i < 4; i++) {
        Position target = movement_.GetTargetPosition(from, directions[i]);
        if (!field_.CanStand(target)) {
            continue;
        }
        if (field_.Occupied(target)) {
            return true;
        }
        if (player_->HasEnoughMovement(field_.GetCell(target).GetMoveCost())) {
            return true;
        }
    }
    return false;
}

bool Game::LevelCompleted() const {
    for (int i = 0; i < robots_.size(); i++){
        if (robots_[i]->GetTeam() == Team::Enemy){
            return false;
        }
    }
    return true;
}

void Game::RemoveDeadRobots() {
    for (int i = robots_.size() - 1; i >= 0; i--) {
        if (robots_[i]->GetCurrentHealth() != 0 or robots_[i].get() == player_) {
            continue;
        }
        if (robots_[i]->GetTeam() == Team::Enemy && player_ != nullptr && !PlayerDead()) {
            player_->GainExperience(ExperienceForKill);
        }
        field_.RemoveRobot(*robots_[i]);
        robots_.erase(robots_.begin() + i);
    }
}

MoveResult Game::PlayerMove(Direction direction) {
    if (player_ == nullptr or PlayerDead()){
        throw std::logic_error("There is no one to make a move");
    }
    MoveResult result = movement_.Move(*player_, direction);
    if (result == MoveResult::Moved) {
        ApplyCellStatuses(*player_);
    }
    RemoveDeadRobots();
    UpdateVisibility();
    return result;
}

void Game::EnemiesTurn() {
    if (player_ == nullptr or PlayerDead()){
        return;
    }
    for (int i = 0; i < robots_.size(); i++){
        if (robots_[i]->GetTeam() != Team::Enemy){
            continue;
        }
        Robot* wound = FindWoundAlly(*robots_[i]);
        Robot* target = player_;
        if (wound != nullptr and robots_[i]->CanHeal() == true){
            target = wound;
        }
        UseEnemyAbilities(*robots_[i], *target);
        while (robots_[i]->GetMovementLeft() > 0) {
            MoveResult result = controller_.TakeTurn(*robots_[i], *target);
            if (result == MoveResult::Blocked) {
                break;
            }
            if (result == MoveResult::Moved) {
                ApplyCellStatuses(*robots_[i]);
            }
        }
    }
}

void Game::EndTurn() {
    EnemiesTurn();
    for (int i = 0; i < robots_.size(); i++) {
        robots_[i]->ProcessStatusesAtTurnEnd();
    }
    RemoveDeadRobots();
    FactoriesTurn();
    for (int i = 0; i < robots_.size(); i++){
        robots_[i]->RestoreEnergyAtTurnEnd();
        robots_[i]->RestoreMovement();
    }
    turn_number_ += 1;
}

void Game::SetCellType(const Position& position, CellType type) {
    field_.SetCellType(position, type);
}

Robot* Game::FindWoundAlly(const Robot& enemy) const{
    for (int i = 0; i < robots_.size(); i++){
        if (robots_[i]->GetTeam() == Team::Enemy and robots_[i].get() != &enemy and robots_[i]->HealthLow()){
            return robots_[i].get();
        }
    }
    return nullptr;
}

void Game::UpdateVisibility() {
    if (player_ == nullptr) {
        return;
    }
    visibility_.Update(field_, field_.GetPosition(*player_), player_->GetVisionRadius());
}

bool Game::Visible(const Position& position) const {
    if (player_ == nullptr) {
        return true;
    }
    return visibility_.InRadius(field_.GetPosition(*player_), player_->GetVisionRadius(), position);
}

bool Game::KnownWall(const Position& position) const {
    return visibility_.KnownWall(position);
}

void Game::AddFactory(const Factory& factory) {
    std::vector<Position> cells = factory.GetCells();
    for (int i = 0; i < cells.size(); i++) {
        if (!field_.Inside(cells[i])) {
            throw std::invalid_argument("Factory must be inside the field");
        }
        if (field_.Occupied(cells[i])) {
            throw std::invalid_argument("Factory cannot stand on a robot");
        }
    }
    for (int i = 0; i < cells.size(); i++) {
        field_.SetCellType(cells[i], CellType::Factory);
    }
    factories_.push_back(factory);
}

void Game::FactoriesTurn() {
    for (int i = 0; i < factories_.size(); i++) {
        if (factories_[i].Tick()) {
            SpawnEnemy(factories_[i]);
        }
    }
}

void Game::SpawnEnemy(const Factory& factory) {
    std::vector<Position> candidates = factory.GetNeighborPositions();
    for (int i = 0; i < candidates.size(); i++) {
        if (field_.Inside(candidates[i]) && field_.CanStand(candidates[i]) && !field_.Occupied(candidates[i])) {
            AddEnemy(factory.GetEnemyMaxHealth(), factory.GetEnemyMaxEnergy(),
                     factory.GetEnemyAttack(), factory.GetEnemySpeed(), candidates[i]);
            return;
        }
    }
}

void Game::GivePlayerAbility(AbilityType type) {
    if (player_ == nullptr) {
        throw std::logic_error("There is no player to give an ability");
    }
    player_->AddAbility(type);
}

bool Game::PlayerUseAbility(int index) {
    if (player_ == nullptr || PlayerDead()) {
        throw std::logic_error("There is no one to use an ability");
    }
    if (player_->GetAbility(index).type == AbilityType::AreaStrike) {
        return FinishPlayerAbility(player_->UseAreaStrike(index, field_));
    }
    return FinishPlayerAbility(player_->UseAbility(index));
}

bool Game::PlayerUseAbilityAt(int index, const Position& target) {
    if (player_ == nullptr || PlayerDead()) {
        throw std::logic_error("There is no one to use an ability");
    }
    return FinishPlayerAbility(UseAbilityOf(*player_, index, target));
}

bool Game::FinishPlayerAbility(bool used) {
    if (used) {
        RemoveDeadRobots();
        UpdateVisibility();
    }
    return used;
}

Position Game::FindTeleportCell(const Robot& enemy, int range, const Position& goal) const {
    Position from = field_.GetPosition(enemy);
    Position best = from;
    for (int dy = -range; dy <= range; dy++) {
        for (int dx = -range; dx <= range; dx++) {
            Position candidate(from.GetPosX() + dx, from.GetPosY() + dy);
            if (!field_.Inside(candidate) || !field_.CanStand(candidate) || field_.Occupied(candidate)) {
                continue;
            }
            if (candidate.DistanceTo(goal) < best.DistanceTo(goal)) {
                best = candidate;
            }
        }
    }
    return best;
}

void Game::UseEnemyAbilities(Robot& enemy, const Robot& target) {
    for (int i = 0; i < enemy.GetAbilityCount(); i++) {
        const LearnedAbility& ability = enemy.GetAbility(i);
        AbilityType type = ability.type;
        if (type == AbilityType::Healing) {
            while (enemy.HealthLow() && enemy.CanUseAbility(i)) {
                enemy.UseAbility(i);
            }
        }
        if (type == AbilityType::Teleportation && enemy.CanUseAbility(i)) {
            Position goal = field_.GetPosition(target);
            Position best = FindTeleportCell(enemy, AbilityRange(type, ability.upgrades), goal);
            if (field_.GetPosition(enemy).DistanceTo(goal) - best.DistanceTo(goal) >= MinTeleportGain) {
                UseAbilityOf(enemy, i, best);
            }
        }
    }
}

bool Game::PlayerCanAct() const {
    if (player_ == nullptr) {
        return false;
    }
    if (PlayerCanMove()) {
        return true;
    }
    for (int i = 0; i < player_->GetAbilityCount(); i++) {
        if (player_->CanUseAbility(i)) {
            return true;
        }
    }
    return false;
}

bool Game::PlayerHasPendingChoice() const {
    return player_ != nullptr && player_->GetPendingChoices() > 0;
}

void Game::PlayerLearnAbility(AbilityType type) {
    if (!PlayerHasPendingChoice()) {
        throw std::logic_error("Player has no pending choice");
    }
    GivePlayerAbility(type);
    player_->SpendPendingChoice();
}

void Game::PlayerUpgradeAbility(int index) {
    if (!PlayerHasPendingChoice()) {
        throw std::logic_error("Player has no pending choice");
    }
    player_->UpgradeAbility(index);
    player_->SpendPendingChoice();
}

std::unique_ptr<Status> Game::MakeStatus(StatusType type) const {
    if (type == StatusType::Slowdown) {
        return std::make_unique<Slowdown>(CellSlowdownTurns);
    }
    if (type == StatusType::Overload) {
        return std::make_unique<Overload>();
    }
    if (type == StatusType::Burning) {
        return std::make_unique<Burning>(CellBurningTurns);
    }
    if (type == StatusType::Shield) {
        return std::make_unique<Shield>(CellShieldAmount);
    }
    throw std::invalid_argument("Unknown status type");
}

void Game::AddCellStatus(const Position& position, StatusType type) {
    field_.AddCellStatus(position, type);
}

void Game::ApplyCellStatuses(Robot& robot) {
    Position position = field_.GetPosition(robot);
    std::vector<StatusType> statuses = field_.GetCell(position).GetStatuses();
    std::vector<int> triggered;
    for (int i = 0; i < statuses.size(); i++) {
        if (statuses[i] == StatusType::ItemPickup) {
            if (robot.GetTeam() != Team::Player) {
                continue;
            }
            GivePlayerItem(static_cast<ItemType>(std::rand() % ItemTypeCount));
        } else {
            robot.AddStatus(MakeStatus(statuses[i]));
        }
        triggered.push_back(i);
    }
    if (triggered.empty()) {
        return;
    }
    field_.RemoveCellStatus(position, triggered[std::rand() % triggered.size()]);
}

bool Game::UseAbilityOf(Robot& robot, int index, const Position& target) {
    Position before = field_.GetPosition(robot);
    bool used = robot.UseAbilityAt(index, field_, target);
    if (used && !before.Comparison(field_.GetPosition(robot))) {
        ApplyCellStatuses(robot);
    }
    return used;
}

void Game::GivePlayerItem(ItemType type) {
    if (player_ == nullptr) {
        throw std::logic_error("There is no player to give an item");
    }
    inventory_.Add(type);
}

bool Game::PlayerUseItem(ItemType type) {
    if (player_ == nullptr || PlayerDead()) {
        throw std::logic_error("There is no one to use an item");
    }
    if (inventory_.Count(type) == 0) {
        return false;
    }
    if (type == ItemType::HealthPotion) {
        player_->RestoreHealth(HealthPotionHeal);
    } else if (type == ItemType::EnergyCell) {
        player_->RestoreEnergy(EnergyCellRestore);
    } else if (type == ItemType::AttackBooster) {
        player_->AddAttackBonus(AttackBoostBonus, AttackBoostTurns);
    } else {
        throw std::invalid_argument("Unknown item type");
    }
    inventory_.Remove(type);
    return true;
}

const Inventory& Game::GetInventory() const {
    return inventory_;
}

void Game::CarryPlayerFrom(Game& previous) {
    if (player_ == nullptr || previous.player_ == nullptr) {
        throw std::logic_error("Cannot carry a missing player");
    }
    *player_ = std::move(*previous.player_);
    inventory_ = std::move(previous.inventory_);
    player_->PrepareForNextLevel();
    UpdateVisibility();
}

void Game::RestoreTurnNumber(int turn) {
    if (turn < 1) {
        throw std::invalid_argument("Turn number must be positive");
    }
    turn_number_ = turn;
}

void Game::RestoreItemCount(ItemType type, int count) {
    inventory_.RestoreCount(type, count);
}

void Game::RememberWall(const Position& position) {
    visibility_.RememberWall(position);
}

const std::vector<Factory>& Game::GetFactories() const {
    return factories_;
}