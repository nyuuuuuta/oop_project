#include "GameMenu.h"
#include "ConsoleRenderer.h"
#include "FixedLevels.h"
#include "GameRunner.h"
#include "GameSession.h"
#include "InputHandler.h"
#include "RandomLevels.h"
#include <stdexcept>
#include <string>
#include <utility>

namespace {
    const int GameWidth = 20;
    const int GameHeight = 10;
    using FiniteRandomLevels = RandomLevels<3>;
}

GameMenu::GameMenu(ConsoleRenderer& renderer, InputHandler& input)
    : renderer_(renderer), input_(input) {
}

GameMenu::SavedGame GameMenu::TryLoad() {
    try {
        SaveSystem saves;
        SaveSystem::LoadedGame loaded = saves.Load("save.txt");
        const Field& field = loaded.game->GetField();
        if (field.GetWidth() != GameWidth || field.GetHeight() != GameHeight) {
            throw std::runtime_error("Wrong field size for this game");
        }

        int level_count = 0;
        if (loaded.mode == GameMode::Fixed) {
            level_count = FixedLevels().GetLevelCount();
        } else if (loaded.mode == GameMode::Random) {
            level_count = FiniteRandomLevels::GetLevelCount();
        }
        if (level_count != 0 && loaded.level_index >= level_count) {
            throw std::runtime_error("Level index is out of range for this mode");
        }

        renderer_.RenderMessage("Game loaded");
        return loaded;
    } catch (const std::exception& error) {
        renderer_.RenderMessage(std::string("Cannot load: ") + error.what());
        return std::nullopt;
    }
}

template <typename LevelSource>
GameMenu::SavedGame GameMenu::PlayGame(SavedGame saved) {
    GameSession<LevelSource> session(GameWidth, GameHeight);
    SavedGame next_save;

    auto play_level = [&](Game& game, int level_index) {
        GameRunner runner(game, renderer_, input_);
        LevelResult result = runner.Run(LevelSource::Mode, level_index);
        while (result == LevelResult::LoadRequested) {
            next_save = TryLoad();
            if (next_save.has_value()) {
                return false;
            }
            result = runner.Run(LevelSource::Mode, level_index);
        }
        return result == LevelResult::Finished;
    };

    SessionResult result = SessionResult::Quit;
    if (saved.has_value()) {
        result = session.Resume(std::move(saved->game), saved->level_index, play_level);
    } else {
        result = session.Run(play_level);
    }

    if (result == SessionResult::Won) {
        renderer_.RenderMessage("Level completed!");
    } else if (result == SessionResult::Lost) {
        renderer_.RenderMessage("You died!");
    }
    return next_save;
}

void GameMenu::PlayMode(GameMode mode, SavedGame saved) {
    bool continue_playing = true;
    while (continue_playing) {
        switch (mode) {
            case GameMode::Fixed:
                saved = PlayGame<FixedLevels>(std::move(saved));
                break;
            case GameMode::Random:
                saved = PlayGame<FiniteRandomLevels>(std::move(saved));
                break;
            case GameMode::Endless:
                saved = PlayGame<RandomLevels<0>>(std::move(saved));
                break;
        }
        continue_playing = saved.has_value();
        if (continue_playing) {
            mode = saved->mode;
        }
    }
}

void GameMenu::Run() {
    if (!input_.LoadBindings("controls.txt")) {
        renderer_.RenderMessage("Cannot load controls.txt. Default controls are used.");
    }

    bool exit_requested = false;
    while (!exit_requested && !input_.IsClosed()) {
        renderer_.RenderMessage("Main menu");
        renderer_.RenderMessage("1) Fixed levels");
        renderer_.RenderMessage("2) Random levels");
        renderer_.RenderMessage("3) Endless mode");
        renderer_.RenderMessage("4) Load game");
        renderer_.RenderMessage("0) Exit");

        int choice = 0;
        if (!input_.ReadNumber(choice)) {
            if (!input_.IsClosed()) {
                renderer_.RenderMessage("Enter a number from the list");
            }
            continue;
        }

        try {
            switch (choice) {
                case 0:
                    exit_requested = true;
                    break;
                case 1:
                    PlayMode(GameMode::Fixed);
                    break;
                case 2:
                    PlayMode(GameMode::Random);
                    break;
                case 3:
                    PlayMode(GameMode::Endless);
                    break;
                case 4: {
                    SavedGame saved = TryLoad();
                    if (saved.has_value()) {
                        GameMode mode = saved->mode;
                        PlayMode(mode, std::move(saved));
                    }
                    break;
                }
                default:
                    renderer_.RenderMessage("Enter a number from the list");
                    break;
            }
        } catch (const std::runtime_error& error) {
            renderer_.RenderMessage(std::string("Cannot play: ") + error.what());
        }
    }
}