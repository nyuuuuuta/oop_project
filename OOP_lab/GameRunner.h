#pragma once

#include "AbilityType.h"
#include "Command.h"
#include "ConsoleRenderer.h"
#include "Direction.h"
#include "Game.h"
#include "InputHandler.h"
#include "SaveSystem.h"
#include "LevelResult.h"

class GameRunner {
private:
    Game& game_;
    ConsoleRenderer& renderer_;
    InputHandler& input_;

    Direction ConvertToDirection(Command command) const;
    int ReadMenuChoice(int count);
    bool ResolveRankUp();
    bool MoveCommand(Command command) const;
    bool ChooseStartAbility();
    void UseAbilityCommand();
    void UseItemCommand();
    void ReportNewItems(const Inventory& before);

public:
    GameRunner(Game& game_value, ConsoleRenderer& renderer_value, InputHandler& input_value);
    LevelResult Run(GameMode mode, int level_index);
};