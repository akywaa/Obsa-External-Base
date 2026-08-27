#pragma once
#include "Math.h"
#include <vector>
#include <string>
#include <shared_mutex>

struct PlayerEntity {
    std::string name;
    Vector3 rootPos{};
    Vector3 headPos{};
    float health{ 100.0f };
    float maxHealth{ 100.0f };
    bool hasHead{ false };
};

struct GameSnapshot {
    std::vector<PlayerEntity> entities;
    std::vector<std::string> playerNames;
    Vector3 localPos{};
    Matrix4 viewMatrix{};
    bool isLoaded{ false };
};

class GameState {
public:
    static GameState& Get() {
        static GameState instance;
        return instance;
    }

    void Update(GameSnapshot&& newSnapshot) {
        std::unique_lock lock(m_mutex);
        m_snapshot = std::move(newSnapshot);
    }

    GameSnapshot GetSnapshot() const {
        std::shared_lock lock(m_mutex);
        return m_snapshot;
    }

private:
    GameState() = default;
    mutable std::shared_mutex m_mutex;
    GameSnapshot m_snapshot;
};
