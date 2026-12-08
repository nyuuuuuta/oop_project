#pragma once
#include "SaveSystem.h"
#include <optional>

class ConsoleRenderer;
class InputHandler;

class GameMenu {
private:
    using SavedGame = std::optional<SaveSystem::LoadedGame>;

    ConsoleRenderer& renderer_;
    InputHandler& input_;

    SavedGame TryLoad();
    void PlayMode(GameMode mode, SavedGame saved = std::nullopt);

    template <typename LevelSource>
    SavedGame PlayGame(SavedGame saved);

public:
    GameMenu(ConsoleRenderer& renderer, InputHandler& input);
    void Run();
};