#pragma once

#include <string>
#include <map>
#include <stdexcept>
#include "RenderStyle.h"
#include "Command.h"
#include "DisplayMode.h"
#include "Field.h"
#include "Game.h"
#include "Position.h"
#include "AbilityType.h"

class ConsoleRenderer {
private:
    DisplayMode mode_;
    RenderStyle style_;
    std::string GetCellEntity(const Game& game, const Position& position) const;
    explicit ConsoleRenderer(const RenderStyle& style);
    void RenderField(const Game&) const;
    void RenderStatus(const Game&) const;
    void RenderAbilities(const Robot& player) const;
    void RenderStatuses(const Robot& player) const;
    void RenderViewMode() const;
    void RenderInventory(const Inventory& inventory) const;
    std::string GetStatusName(StatusType type) const;
    std::string GetAbilityName(AbilityType type) const;
    std::string GetAbilityDescription(AbilityType type) const;
    std::string DescribeAbility(const LearnedAbility& ability) const;
    std::string GetUpgradeDescription(AbilityType type) const;
    std::string GetStatusDescription(StatusType type) const;
    std::string GetHighlight(const Game&, const Position&) const;
    std::string GetViewModeName() const;
    std::string GetItemName(ItemType type) const;
    std::string GetItemDescription(ItemType type) const;

public:
    ConsoleRenderer();

    template <typename StyleSource>
    static ConsoleRenderer Create() {
        try {
            return ConsoleRenderer(StyleSource().Create());
        } catch (const std::runtime_error& error) {
            ConsoleRenderer renderer;
            renderer.RenderMessage(std::string(error.what()) + ". Default style is used.");
            return renderer;
        }
    }

    void NextViewMode();
    void Render(const Game& game, const std::map<Command, char>& bindings) const;
    void RenderMessage(const std::string& text) const;
    void RenderAbilityChoices(const std::vector<AbilityType>& types) const;
    void RenderRankUpChoices(const std::vector<AbilityType>& missing, const Robot& player) const;
    void RenderItemFound(ItemType type) const;
};