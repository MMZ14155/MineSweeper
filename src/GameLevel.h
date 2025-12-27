#pragma once

#include <SDL3/SDL.h>
#include <vector>
#include <string>
#include <random>
#include <iostream>

enum class CellState {
    EMPTY,
    MINE,
};

struct Cell {
    CellState state;
    int number;
    bool isRevealed;
    bool isPlayerMarked;
    bool isHintMarked;
};

class GameLevel {
public:
    GameLevel(SDL_Renderer* renderer, int windowWidth, int windowHeight, int levelIndex, Difficulty difficulty);
    ~GameLevel();
    void handleEvents(SDL_Event& event);
    void update();
    void render();
    bool quitRequested() const;
    std::vector<int> m_records;
    void loadRecords();
    void saveRecords();
    void updateRecords(Difficulty difficulty);

private:
    SDL_Renderer* m_renderer;
    int m_windowWidth;
    int m_windowHeight;
    bool m_quit;
    int m_levelIndex;
    int m_offsetX = 0; // 视角水平偏移量
    int m_offsetY = 0; // 视角竖直偏移量
    Difficulty m_difficulty;
    std::vector<Cell> m_grid; // 六边形网格
    std::vector<std::pair<int, int>> m_hexPositions; // 六边形位置
    bool m_showStartIcon = true; // 控制是否显示开始图标
    bool m_devMode = false; // 标志是否处于开发者模式
    int m_hintsRemaining = 0; // 剩余提示次数

    void drawHexagon(SDL_Renderer* renderer, int centerX, int centerY, int radius, SDL_Color color) const;
    void drawRightTriangle(SDL_Renderer* renderer, int centerX, int centerY, int size, SDL_Color color) const;
    void drawUpwardTriangle(SDL_Renderer* renderer, int centerX, int centerY, int size, SDL_Color color) const;
    void drawCircle(SDL_Renderer* renderer, int x, int y, int radius);
    void drawRomanNumeral(SDL_Renderer* renderer, int centerX, int centerY, int number) const;
    void drawFixedIcon();
    void drawVictoryIcon(SDL_Renderer* renderer);
    void drawDefeatIcon(SDL_Renderer* renderer);
    void drawHintIcon(SDL_Renderer* renderer);
    void generateRandomHexagonPositions();
    void initializeBackground();
    void initializeGrid();
    void placeRandomMines();
    void calculateNumbers(size_t index);
    bool isAllRevealed();
    bool isAllMarked();
    bool isDefeated();
    std::pair<int, int> convertToScreenCoordinates(int x, int y) const;
    bool isPointInHexagon(int centerX, int centerY, int radius, int x, int y) const;
    void generateRandomLevel();
    void setHintCount();
    void useHint();
    void revealAdjacentCells(size_t index);
    void revealAllCells();
    void checkGameStatus();
};