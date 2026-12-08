#include "GameRunner.h"
#include "MoveResult.h"
#include <stdexcept>
#include <vector>
#include <string>

GameRunner::GameRunner(Game& game_value, ConsoleRenderer& renderer_value, InputHandler& input_value) : game_(game_value), renderer_(renderer_value), input_(input_value) {
}

bool GameRunner::MoveCommand(Command command) const {
    return command == Command::MoveUp or command == Command::MoveDown or command == Command::MoveLeft or command == Command::MoveRight;
}

Direction GameRunner::ConvertToDirection(Command command) const {
    if (command == Command::MoveUp) {
        return Direction::Up;
    }
    if (command == Command::MoveDown) {
        return Direction::Down;
    }
    if (command == Command::MoveLeft) {
        return Direction::Left;
    }
    if (command == Command::MoveRight) {
        return Direction::Right;
    }
    throw std::invalid_argument("Command is not a move command");
}

void GameRunner::UseAbilityCommand() {
    Robot* player = game_.GetPlayer();
    if (player->GetAbilityCount() == 0) {
        renderer_.RenderMessage("You have no abilities");
        return;
    }
    renderer_.RenderMessage("Enter ability number:");
    int number = 0;
    if (!input_.ReadNumber(number) || number < 1 || number > player->GetAbilityCount()) {
        renderer_.RenderMessage("Cancelled");
        return;
    }
    int index = number - 1;
    if (!player->CanUseAbility(index)) {
        renderer_.RenderMessage("Not enough energy");
        return;
    }

    const LearnedAbility& ability = player->GetAbility(index);
    AbilityType type = ability.type;
    bool overloaded = player->HasStatus(StatusType::Overload);
    bool used;

    if (AbilityNeedsTarget(type)) {
        renderer_.RenderMessage("Enter target offset dx dy (right and down are positive):");
        int dx = 0;
        int dy = 0;
        if (!input_.ReadNumber(dx) || !input_.ReadNumber(dy)) {
            renderer_.RenderMessage("Cancelled");
            return;
        }

        Position from = game_.GetField().GetPosition(*player);
        Position target(from.GetPosX() + dx, from.GetPosY() + dy);
        if (!game_.GetField().Inside(target)) {
            renderer_.RenderMessage("Target is outside the field");
            return;
        }

        int range = AbilityRange(type, ability.upgrades);
        if (!from.WithinRadius(target, range)) {
            renderer_.RenderMessage("Target is too far: distance " + std::to_string(from.DistanceTo(target)) + ", range " + std::to_string(range));
            return;
        }

        used = game_.PlayerUseAbilityAt(index, target);
    } else {
        used = game_.PlayerUseAbility(index);
    }

    if (used) {
        renderer_.RenderMessage("Ability used");
    } else if (overloaded) {
        renderer_.RenderMessage("Overloaded: the ability did not activate");
    } else if (type == AbilityType::Teleportation) {
        renderer_.RenderMessage("The target cell must be passable and free, energy was not spent");
    } else if (type == AbilityType::RangedStrike) {
        renderer_.RenderMessage("There is no robot at the target cell, energy was not spent");
    } else if (type == AbilityType::AreaStrike) {
        renderer_.RenderMessage("There are no robots around you, energy was not spent");
    } else {
        renderer_.RenderMessage("Ability had no effect, energy was not spent");
    }
}

int GameRunner::ReadMenuChoice(int count) {
    int choice = 0;
    bool chosen = false;
    while (!chosen) {
        bool read = input_.ReadNumber(choice);
        if (!read && input_.IsClosed()) {
            return 0;
        }
        if (read && choice >= 1 && choice <= count) {
            chosen = true;
        } else {
            renderer_.RenderMessage("Enter a number from the list:");
        }
    }
    return choice;
}

bool GameRunner::ChooseStartAbility() {
    std::vector<AbilityType> types;
    for (int i = 0; i < AbilityTypeCount; i++) {
        types.push_back(static_cast<AbilityType>(i));
    }
    renderer_.RenderMessage("Choose your starting ability:");
    renderer_.RenderAbilityChoices(types);

    int choice = ReadMenuChoice(static_cast<int>(types.size()));
    if (choice == 0) {
        return false;
    }
    game_.GivePlayerAbility(types[choice - 1]);
    return true;
}

bool GameRunner::ResolveRankUp() {
    while (!game_.PlayerDead() && game_.PlayerHasPendingChoice()) {
        Robot* player = game_.GetPlayer();
        std::vector<AbilityType> missing = player->GetMissingAbilityTypes();
        int learn_count = static_cast<int>(missing.size());
        renderer_.RenderRankUpChoices(missing, *player);

        int choice = ReadMenuChoice(learn_count + player->GetAbilityCount());
        if (choice == 0) {
            return false;
        }
        if (choice <= learn_count) {
            game_.PlayerLearnAbility(missing[choice - 1]);
        } else {
            game_.PlayerUpgradeAbility(choice - learn_count - 1);
        }
    }
    return true;
}

void GameRunner::UseItemCommand() {
    std::vector<ItemType> available = game_.GetInventory().GetAvailableTypes();
    if (available.empty()) {
        renderer_.RenderMessage("Inventory is empty");
        return;
    }
    renderer_.RenderMessage("Enter item number:");
    int number = 0;
    if (!input_.ReadNumber(number) || number < 1 || number > available.size()) {
        renderer_.RenderMessage("Cancelled");
        return;
    }
    if (game_.PlayerUseItem(available[number - 1])) {
        renderer_.RenderMessage("Item used");
    } else {
        renderer_.RenderMessage("Cannot use this item");
    }
}

void GameRunner::ReportNewItems(const Inventory& before) {
    for (int i = 0; i < ItemTypeCount; i++) {
        ItemType type = static_cast<ItemType>(i);
        if (game_.GetInventory().Count(type) > before.Count(type)) {
            renderer_.RenderItemFound(type);
        }
    }
}

LevelResult GameRunner::Run(GameMode mode, int level_index) {
    if (game_.GetPlayer()->GetAbilityCount() == 0 && !ChooseStartAbility()) {
        return LevelResult::Quit;
    }

    bool quit_requested = false;
    while (!quit_requested && !game_.PlayerDead() && !game_.LevelCompleted()) {
        if (!ResolveRankUp()) {
            quit_requested = true;
            continue;
        }

        renderer_.Render(game_, input_.GetBindings());
        Command command = input_.ReadCommand();

        if (command == Command::Quit) {
            quit_requested = true;
            continue;
        }
        if (command == Command::LoadGame) {
            return LevelResult::LoadRequested;
        }
        if (command == Command::SaveGame) {
            try {
                SaveSystem saves;
                saves.Save("save.txt", game_, mode, level_index);
                renderer_.RenderMessage("Game saved");
            } catch (const std::runtime_error& error) {
                renderer_.RenderMessage(std::string("Cannot save: ") + error.what());
            }
            continue;
        }
        if (command == Command::EndTurn) {
            game_.EndTurn();
            continue;
        }
        if (command == Command::SwitchView) {
            renderer_.NextViewMode();
            continue;
        }

        Inventory before = game_.GetInventory();
        if (command == Command::UseAbility) {
            UseAbilityCommand();
        } else if (command == Command::UseItem) {
            UseItemCommand();
        } else if (MoveCommand(command)) {
            MoveResult result = game_.PlayerMove(ConvertToDirection(command));
            if (result == MoveResult::Blocked) {
                continue;
            }
            if (result == MoveResult::Interacted) {
                game_.EndTurn();
                continue;
            }
        } else {
            continue;
        }

        ReportNewItems(before);
        if (!game_.PlayerCanAct()) {
            game_.EndTurn();
        }
    }

    if (!quit_requested) {
        renderer_.Render(game_, input_.GetBindings());
    }
    return quit_requested ? LevelResult::Quit : LevelResult::Finished;
}