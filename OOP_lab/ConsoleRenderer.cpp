#include "ConsoleRenderer.h"
#include <iostream>
#include <string>

namespace {
    const std::string ResetColor = "\033[0m";
}

ConsoleRenderer::ConsoleRenderer() : mode_(DisplayMode::Standard) {
}

ConsoleRenderer::ConsoleRenderer(const RenderStyle& style)
    : mode_(DisplayMode::Standard), style_(style) {
}

void ConsoleRenderer::NextViewMode() {
    mode_ = static_cast<DisplayMode>((static_cast<int>(mode_) + 1) % DisplayModeCount);
}

std::string ConsoleRenderer::GetCellEntity(const Game& game, const Position& position) const {
    if (!game.Visible(position)) {
        return game.KnownWall(position) ? "wall" : "hidden";
    }

    const Field& field = game.GetField();
    const Cell& cell = field.GetCell(position);
    Robot* robot = field.GetRobotAt(position);
    std::string entity;
    if (robot != nullptr) {
        entity = robot->GetTeam() == Team::Player ? "player" : "enemy";
    } else if (cell.GetType() == CellType::Wall) {
        return "wall";
    } else if (cell.GetType() == CellType::Factory) {
        return "factory";
    } else if (cell.GetType() == CellType::Swamp) {
        entity = "swamp";
    } else {
        entity = "floor";
    }

    if (mode_ == DisplayMode::StatusCells && !cell.GetStatuses().empty()) {
        return "status_" + entity;
    }
    return entity;
}

void ConsoleRenderer::RenderField(const Game& game) const {
    for (int y = 0; y < game.GetField().GetHeight(); y++) {
        for (int x = 0; x < game.GetField().GetWidth(); x++) {
            Position position(x, y);
            const RenderStyle::Appearance& appearance = style_.Get(mode_, GetCellEntity(game, position));
            if (appearance.color.empty()) {
                std::cout << appearance.symbol;
            } else {
                std::cout << appearance.color << appearance.symbol << ResetColor;
            }
        }
        std::cout << std::endl;
    }
}

void ConsoleRenderer::RenderStatus(const Game& game) const {
    std::cout << "Turn: " << game.GetTurnNumber() << std::endl;
    Robot* player = game.GetPlayer();
    if (player == nullptr) {
        return;
    }
    std::cout << "Health: " << player->GetCurrentHealth() << "/" << player->GetMaxHealth() << std::endl;
    std::cout << "Energy: " << player->GetCurrentEnergy() << "/" << player->GetMaxEnergy() << std::endl;
    std::cout << "Movement: " << player->GetMovementLeft() << "/" << player->GetSpeed() << std::endl;
    std::cout << "Rank: " << player->GetRank() << " (exp " << player->GetCurrentExperience() << "/" << player->GetExperienceToNextRank() << ")" << std::endl;
    RenderStatuses(*player);
    RenderAbilities(*player);
    RenderInventory(game.GetInventory());
}

void ConsoleRenderer::Render(const Game& game, const std::map<Command, char>& bindings) const {
    std::cout << std::endl;
    RenderField(game);
    RenderViewMode();
    RenderStatus(game);
    std::cout << "Commands: "
              << bindings.at(Command::MoveUp) << "/" << bindings.at(Command::MoveLeft) << "/"
              << bindings.at(Command::MoveDown) << "/" << bindings.at(Command::MoveRight)
              << " - move, " << bindings.at(Command::UseAbility) << " - use ability, "
              << bindings.at(Command::UseItem) << " - use item, "
              << bindings.at(Command::EndTurn) << " - end turn, "
              << bindings.at(Command::SwitchView) << " - switch view, "
              << bindings.at(Command::SaveGame) << " - save, "
              << bindings.at(Command::LoadGame) << " - load, "
              << bindings.at(Command::Quit) << " - quit" << std::endl;
}

void ConsoleRenderer::RenderMessage(const std::string& text) const {
    std::cout << text << std::endl;
}

std::string ConsoleRenderer::GetAbilityName(AbilityType type) const {
    if (type == AbilityType::AreaStrike) {
        return "Area strike";
    }
    if (type == AbilityType::RangedStrike) {
        return "Ranged strike";
    }
    if (type == AbilityType::Healing) {
        return "Healing";
    }
    if (type == AbilityType::Teleportation) {
        return "Teleportation";
    }
    return "Unknown";
}

std::string ConsoleRenderer::GetAbilityDescription(AbilityType type) const {
    if (type == AbilityType::AreaStrike) {
        return "damages and overloads all robots around you";
    }
    if (type == AbilityType::RangedStrike) {
        return "damages one chosen robot and sets it on fire";
    }
    if (type == AbilityType::Healing) {
        return "restores your health, extra healing becomes a shield";
    }
    if (type == AbilityType::Teleportation) {
        return "moves you to a chosen free cell";
    }
    return "";
}

void ConsoleRenderer::RenderAbilities(const Robot& player) const {
    std::cout << "Abilities:" << std::endl;
    for (int i = 0; i < player.GetAbilityCount(); i++) {
        const LearnedAbility& ability = player.GetAbility(i);
        std::cout << "  " << i + 1 << ") " << DescribeAbility(ability);
        if (!player.CanUseAbility(i)) {
            std::cout << " - not enough energy";
        }
        std::cout << std::endl;
    }
}

void ConsoleRenderer::RenderAbilityChoices(const std::vector<AbilityType>& types) const {
    for (int i = 0; i < types.size(); i++) {
        std::cout << i + 1 << ") " << GetAbilityName(types[i]) << " - " << GetAbilityDescription(types[i]) << std::endl;
    }
}

std::string ConsoleRenderer::DescribeAbility(const LearnedAbility& ability) const {
    int cost = AbilityEnergyCost(ability.type, ability.upgrades);
    int range = AbilityRange(ability.type, ability.upgrades);
    std::string text = GetAbilityName(ability.type) + " (cost " + std::to_string(cost);
    if (range > 0) {
        text += ", range " + std::to_string(range);
    }
    return text + ")";
}

std::string ConsoleRenderer::GetUpgradeDescription(AbilityType type) const {
    if (type == AbilityType::AreaStrike) {
        return "bigger radius";
    }
    if (type == AbilityType::RangedStrike) {
        return "more damage";
    }
    if (type == AbilityType::Healing) {
        return "stronger healing";
    }
    if (type == AbilityType::Teleportation) {
        return "lower energy cost";
    }
    return "";
}

void ConsoleRenderer::RenderRankUpChoices(const std::vector<AbilityType>& missing, const Robot& player) const {
    std::cout << "Rank up! Choose a reward:" << std::endl;
    int number = 1;
    if (!missing.empty()) {
        std::cout << "Learn a new ability:" << std::endl;
        for (int i = 0; i < missing.size(); i++) {
            std::cout << "  " << number << ") " << GetAbilityName(missing[i]) << " - " << GetAbilityDescription(missing[i]) << std::endl;
            number++;
        }
    }
    std::cout << "Upgrade an ability:" << std::endl;
    for (int i = 0; i < player.GetAbilityCount(); i++) {
        const LearnedAbility& ability = player.GetAbility(i);
        std::cout << "  " << number << ") " << DescribeAbility(ability) << " - " << GetUpgradeDescription(ability.type) << std::endl;
        number++;
    }
}

std::string ConsoleRenderer::GetStatusName(StatusType type) const {
    if (type == StatusType::Slowdown) {
        return "Slowdown";
    }
    if (type == StatusType::Overload) {
        return "Overload";
    }
    if (type == StatusType::Burning) {
        return "Burning";
    }
    if (type == StatusType::Shield) {
        return "Shield";
    }
    return "Unknown";
}

std::string ConsoleRenderer::GetStatusDescription(StatusType type) const {
    if (type == StatusType::Slowdown) { return "you cannot move"; }
    if (type == StatusType::Overload) { return "your next ability will not activate"; }
    if (type == StatusType::Burning)  { return "you take damage at the end of every turn"; }
    if (type == StatusType::Shield)   { return "absorbs incoming damage"; }
    return "";
}

void ConsoleRenderer::RenderStatuses(const Robot& player) const {
    if (player.GetStatusCount() == 0) {
        std::cout << "Statuses: none" << std::endl;
        return;
    }
    std::cout << "Statuses:" << std::endl;
    for (int i = 0; i < player.GetStatusCount(); i++) {
        const Status& status = player.GetStatus(i);
        std::cout << "  " << GetStatusName(status.GetType());
        if (status.GetType() != StatusType::Overload) {
            std::cout << " (" << status.GetAmount() << ")";
        }
        std::cout << " - " << GetStatusDescription(status.GetType()) << std::endl;
    }
}

std::string ConsoleRenderer::GetViewModeName() const {
    if (mode_ == DisplayMode::Enemies) {
        return "Enemies";
    }
    if (mode_ == DisplayMode::Impassable) {
        return "Impassable cells";
    }
    if (mode_ == DisplayMode::StatusCells) {
        return "Status cells";
    }
    return "Standard";
}

void ConsoleRenderer::RenderViewMode() const {
    std::cout << "View: " << GetViewModeName() << std::endl;
}

std::string ConsoleRenderer::GetItemName(ItemType type) const {
    if (type == ItemType::HealthPotion) { return "Health potion"; }
    if (type == ItemType::EnergyCell) { return "Energy cell"; }
    if (type == ItemType::AttackBooster) { return "Attack booster"; }
    return "Unknown";
}

std::string ConsoleRenderer::GetItemDescription(ItemType type) const {
    if (type == ItemType::HealthPotion) { return "restores health"; }
    if (type == ItemType::EnergyCell) { return "restores energy"; }
    if (type == ItemType::AttackBooster) { return "raises your attack for a few turns"; }
    return "";
}

void ConsoleRenderer::RenderInventory(const Inventory& inventory) const {
    std::vector<ItemType> available = inventory.GetAvailableTypes();
    if (available.empty()) {
        std::cout << "Inventory: empty" << std::endl;
        return;
    }
    std::cout << "Inventory:" << std::endl;
    for (int i = 0; i < available.size(); i++) {
        std::cout << "  " << i + 1 << ") " << GetItemName(available[i]) << " x" << inventory.Count(available[i]) << " - " << GetItemDescription(available[i]) << std::endl;
    }
}

void ConsoleRenderer::RenderItemFound(ItemType type) const {
    std::cout << "You found an item: " << GetItemName(type) << std::endl;
}