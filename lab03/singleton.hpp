#pragma once

class GameSettings {
    int volume_ = 100;

    GameSettings() = default;

public:
    GameSettings(const GameSettings&) = delete;
    GameSettings& operator=(const GameSettings&) = delete;

    static GameSettings& getInstance() {
        static GameSettings instance;
        return instance;
    }

    int getVolume() const {
        return volume_;
    }

    void setVolume(int volume) {
        volume_ = volume;
    }
};

