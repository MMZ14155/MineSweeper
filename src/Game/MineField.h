#pragma once

#include <memory>
#include <random>
#include <vector>

#include "Cell.h"
#include "Core/HexMath.h"
#include "Game/difficulty.h"

class MineField {
public:
    MineField(Difficulty difficulty);
    ~MineField() = default;
    
    // 生成与初始化
    void generate(int windowWidth, int windowHeight);
    
    // 基本查询
    size_t getCellCount() const { return m_grid.size(); }
    Cell& getCell(size_t index) { return m_grid[index]; }
    const Cell& getCell(size_t index) const { return m_grid[index]; }
    const HexMath::Coord& getCoord(size_t index) const { return m_hexPositions[index]; }
    
    // 坐标转换
    size_t findIndexByCoord(const HexMath::Coord& coord) const;
    std::vector<size_t> getAdjacentIndices(size_t index) const;
    
    // 游戏操作
    void revealCell(size_t index); // 揭开格子+自动连锁
    void togglePlayerMark(size_t index); // 切换玩家标记
    void setHintMark(size_t index); // 设置提示标记
    
    // 批量操作
    void revealAll(); // 揭开所有
    void revealSafeCells(); // 揭开所有非雷
    
    // 状态检查
    bool isDefeated() const;
    bool isAllRevealed() const; // 是否全部揭开
    bool isAllMarked() const; // 是否全部标记正确
    
    // 提示系统辅助
    std::vector<size_t> getHiddenSafeCells() const; // 获取未揭开的非雷格子
    std::vector<size_t> getHiddenMines() const; // 获取未标记的地雷
    std::vector<size_t> getWronglyMarkedCells() const; // 获取被错误标记的非雷
    
    // 开发者模式辅助
    const std::vector<HexMath::Coord>& getAllCoords() const { return m_hexPositions; }
    
private:
    Difficulty m_difficulty;
    std::vector<Cell> m_grid;
    std::vector<HexMath::Coord> m_hexPositions;
    
    // 生成子步骤
    void generateHexagonPositions(int windowWidth, int windowHeight);
    void initializeGrid();
    void placeMines();
    void calculateAllNumbers();
    void calculateNumberForCell(size_t index);
    
    // 连锁揭示递归辅助
    void revealChainRecursive(size_t index);
    
    // 随机数生成器（保持确定性）
    std::mt19937 m_rng;
};