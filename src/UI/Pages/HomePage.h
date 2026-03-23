#pragma once

#include <memory>
#include <string>
#include <vector>

#include <SDL3/SDL.h>

#include "Core/HexMath.h"
#include "Game/Difficulty.h"
#include "UI/Components/Camera.h"
#include "Utils/Logger.h"
#include "Utils/Record.h"

class HomePage {
public:
    HomePage(SDL_Renderer* renderer, int windowWidth, int windowHeight);
    ~HomePage();
    void handleEvents(SDL_Event& event);
    void update();
    void render();
    bool quitRequested() const;
    int getSelectedLevel() const;

    const std::vector<int>& getRecords() const { return m_records; }

private:
    SDL_Renderer* m_renderer;
    int m_windowWidth;
    int m_windowHeight;
    bool m_quit;
    int m_selectedLevel;
    std::unique_ptr<Camera> m_camera;
    std::vector<HexMath::Coord> m_hexPositions; // 逻辑坐标
    std::vector<int> m_records;

    // 创建六边形位置
    void generateHexagonPositions();
};