#pragma once
#include "Game.h"
#include <memory>
#include <utility>

enum class SessionResult {
    Won,
    Lost,
    Quit
};

template <typename LevelSource>
class GameSession {
private:
    int width_;
    int height_;
    std::unique_ptr<Game> game_;
    LevelSource levels_;

    template <typename PlayLevel>
    SessionResult RunLevels(int start_index, PlayLevel& play_level) {
        int level_count = levels_.GetLevelCount();
        for (int level_index = start_index; level_count == 0 || level_index < level_count; level_index++) {
            if (game_ == nullptr || level_index != start_index) {
                std::unique_ptr<Game> next_game = std::make_unique<Game>(width_, height_);
                levels_.Build(*next_game, level_index);
                if (game_ != nullptr) {
                    next_game->CarryPlayerFrom(*game_);
                }
                game_ = std::move(next_game);
            }

            if (!play_level(*game_, level_index)) {
                return SessionResult::Quit;
            }
            if (game_->PlayerDead()) {
                return SessionResult::Lost;
            }
            if (!game_->LevelCompleted()) {
                return SessionResult::Quit;
            }
        }
        return SessionResult::Won;
    }

public:
    GameSession(int width, int height) : width_(width), height_(height) {
    }

    template <typename PlayLevel>
    SessionResult Run(PlayLevel play_level) {
        game_.reset();
        return RunLevels(0, play_level);
    }

    template <typename PlayLevel>
    SessionResult Resume(std::unique_ptr<Game> game, int level_index, PlayLevel play_level) {
        game_ = std::move(game);
        return RunLevels(level_index, play_level);
    }
};