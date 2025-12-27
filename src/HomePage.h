#pragma once

#include <SDL3/SDL.h>
#include <vector>
#include <string>

// 定义难度级别
enum Difficulty {
    EASY,
    NORMAL,
    HARD
};

class HomePage {
public:
    HomePage(SDL_Renderer* renderer, int windowWidth, int windowHeight);
    ~HomePage();
    void handleEvents(SDL_Event& event);
    void update();
    void render();
    bool quitRequested() const;
    int getSelectedLevel() const;

private:
    SDL_Renderer* m_renderer;
    int m_windowWidth;
    int m_windowHeight;
    bool m_quit;
    int m_selectedLevel;
    int m_offsetX = 0; // 视角水平偏移量
    std::vector<std::pair<int, int>> m_hexPositions; // 逻辑坐标
    std::vector<int> m_records;

    // 绘制六边形
    void drawHexagon(SDL_Renderer* renderer, int centerX, int centerY, int radius, SDL_Color color) const;
    // 绘制锁定标志
    void drawLockSymbol(SDL_Renderer* renderer, int centerX, int centerY);
    // 创建六边形位置
    void generateHexagonPositions();
    // 加载通关记录
    void loadRecords();
    // 将逻辑坐标转换为屏幕坐标
    std::pair<int, int> convertToScreenCoordinates(int x, int y) const;
    // 检测点是否在六边形内
    bool isPointInHexagon(int centerX, int centerY, int radius, int x, int y) const;
};