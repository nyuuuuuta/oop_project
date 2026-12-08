#pragma once
#include "MovementSystem.h"
#include "Robot.h"
#include <memory>
#include "EnemyController.h"
#include "VisibilityMap.h"
#include "Factory.h"
#include "AbilityType.h"
#include "Inventory.h"

class Game{
private:
    Field field_;
    MovementSystem movement_;
    EnemyController controller_;
    VisibilityMap visibility_;
    std::vector<std::unique_ptr<Robot>> robots_;
    Robot* player_;
    Inventory inventory_;
    int turn_number_;
    std::vector<Factory> factories_;
    std::unique_ptr<Status> MakeStatus(StatusType type) const;
    Position FindTeleportCell(const Robot& enemy, int range, const Position& goal) const;

    void RemoveDeadRobots();
    void UseEnemyAbilities(Robot& enemy, const Robot& target);
    void EnemiesTurn();
    void UpdateVisibility();
    void FactoriesTurn();
    void ApplyCellStatuses(Robot& robot);
    void SpawnEnemy(const Factory& factory);
    bool UseAbilityOf(Robot& robot, int index, const Position& target);
    bool FinishPlayerAbility(bool used);

public:
    Game(int width_value, int height_value);

    Robot& AddPlayer(int max_health, int max_energy, int attack, int speed, const Position&);
    Robot& AddEnemy(int max_health, int max_energy, int attack, int speed, const Position&);
    Robot& AddRobot(int max_health, int max_energy, int attack, int speed, const Position& position, Team team);
    MoveResult PlayerMove(Direction direction);

    void EndTurn();
    void CarryPlayerFrom(Game& previous);
    void SetCellType(const Position& position, CellType type);
    void AddFactory(const Factory& factory);
    void GivePlayerAbility(AbilityType type);
    void PlayerLearnAbility(AbilityType type);
    void PlayerUpgradeAbility(int index);
    void AddCellStatus(const Position& position, StatusType type);
    void GivePlayerItem(ItemType type);
    void RestoreTurnNumber(int turn);
    void RestoreItemCount(ItemType type, int count);
    void RememberWall(const Position& position);

    bool PlayerUseItem(ItemType type);
    bool PlayerUseAbility(int index);
    bool PlayerUseAbilityAt(int index, const Position& target);
    bool LevelCompleted() const;
    bool PlayerDead() const;
    bool PlayerCanMove() const;
    bool Visible(const Position& position) const;
    bool KnownWall(const Position& position) const;
    bool PlayerCanAct() const;
    bool PlayerHasPendingChoice() const;

    int GetTurnNumber() const;
    const Field& GetField() const;
    const std::vector<std::unique_ptr<Robot>>& GetRobots() const;
    const std::vector<Factory>& GetFactories() const;
    const Inventory& GetInventory() const;
    Robot* GetPlayer() const;
    Robot* FindWoundAlly(const Robot& enemy) const;
};