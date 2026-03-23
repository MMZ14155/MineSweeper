#pragma once

#include <iostream>
#include <random>
#include <string>
#include <vector>

#include <SDL3/SDL.h>

#include "Core/HexMath.h"
#include "Game/Cell.h"
#include "Game/Difficulty.h"
#include "Game/MineField.h"
#include "UI/Components/Camera.h"
#include "Utils/Record.h"


class GamePage {
public:
    GamePage(SDL_Renderer* renderer, int windowWidth, int windowHeight, int levelIndex, Difficulty difficulty);
    ~GamePage();
    void handleEvents(SDL_Event& event);
    void update();
    void render();
    bool quitRequested() const;

    void updateRecords();

private:
    SDL_Renderer* m_renderer;
    int m_windowWidth;
    int m_windowHeight;
    bool m_quit;
    int m_levelIndex;
    Difficulty m_difficulty;

    std::unique_ptr<MineField> m_mineField;
    std::unique_ptr<Camera> m_camera;

    std::vector<int> m_records;

    bool m_showStartIcon = true; // 控制是否显示开始图标
    bool m_devMode = false; // 标志是否处于开发者模式
    int m_hintsRemaining = 0; // 剩余提示次数

    // 辅助方法
    void initialize();
    void drawFixedIcon();
    void setHintCount();
    void useHint();
    void checkGameStatus();
    
    // 渲染辅助
    void renderGrid();
    void initializeBackground();
    
    // 提示系统辅助
    bool isAllRevealed() const { return m_mineField ? m_mineField->isAllRevealed() : false; }
    bool isAllMarked() const { return m_mineField ? m_mineField->isAllMarked() : false; }
    bool isDefeated() const { return m_mineField ? m_mineField->isDefeated() : false; }
};