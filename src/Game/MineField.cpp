#include <algorithm>
#include <cmath>

#include "MineField.h"
#include "Utils/Logger.h"

MineField::MineField(Difficulty difficulty) 
    : m_difficulty(difficulty), m_rng(std::random_device{}()) {}

void MineField::generate(int windowWidth, int windowHeight) {
    generateHexagonPositions(windowWidth, windowHeight);
    initializeGrid();
    placeMines();
    calculateAllNumbers();
    
    LOG_INFO("MineField generated: " + std::to_string(m_grid.size()) + " cells");
}

void MineField::generateHexagonPositions(int windowWidth, int windowHeight) {
    m_hexPositions.clear();
    m_hexPositions.emplace_back(0, 0);

    int targetHexagons;
    switch (m_difficulty) {
        case Difficulty::EASY: targetHexagons = 40; break;
        case Difficulty::NORMAL: targetHexagons = 80; break;
        case Difficulty::HARD: targetHexagons = 200; break;
        default: targetHexagons = 40;
    }

    const double deviationPercentage = 0.05;
    const int deviation = static_cast<int>(targetHexagons * deviationPercentage);
    const int minHexagons = targetHexagons - deviation;
    const int maxHexagons = targetHexagons + deviation;

    std::vector<HexMath::Coord> availablePositions = {HexMath::Coord(0, 0)};

    while (m_hexPositions.size() < static_cast<size_t>(maxHexagons)) {
        std::uniform_int_distribution<> dist(0, availablePositions.size() - 1);
        int index = dist(m_rng);
        HexMath::Coord current = availablePositions[index];

        auto dirs = HexMath::Directions;
        std::shuffle(dirs.begin(), dirs.end(), m_rng);

        bool addedNewHex = false;
        for (const auto& dir : dirs) {
            HexMath::Coord newCoord(current.x + dir.x, current.y + dir.y);

            // 检查是否已存在
            bool exists = false;
            for (const auto& pos : m_hexPositions) {
                if (pos.x == newCoord.x && pos.y == newCoord.y) {
                    exists = true;
                    break;
                }
            }

            if (!exists) {
                m_hexPositions.push_back(newCoord);
                availablePositions.push_back(newCoord);
                addedNewHex = true;
                
                if (m_hexPositions.size() >= static_cast<size_t>(minHexagons)) {
                    break;
                }
            }
            if (m_hexPositions.size() >= static_cast<size_t>(maxHexagons)) {
                break;
            }
        }

        if (!addedNewHex) {
            std::shuffle(availablePositions.begin(), availablePositions.end(), m_rng);
        }
    }
}

void MineField::initializeGrid() {
    m_grid.resize(m_hexPositions.size());
    for (size_t i = 0; i < m_grid.size(); ++i) {
        m_grid[i] = Cell();  // 默认构造
    }
}

void MineField::placeMines() {
    std::vector<size_t> indices;
    for (size_t i = 0; i < m_hexPositions.size(); ++i) {
        // 避开中心 (0,0)
        if (m_hexPositions[i].x != 0 || m_hexPositions[i].y != 0) {
            indices.push_back(i);
        }
    }

    double minePercentage;
    switch (m_difficulty) {
        case Difficulty::EASY: minePercentage = 0.20; break;
        case Difficulty::NORMAL: minePercentage = 0.25; break;
        case Difficulty::HARD: minePercentage = 0.30; break;
        default: minePercentage = 0.25;
    }

    int mineCount = static_cast<int>(indices.size() * minePercentage + 0.5);
    std::shuffle(indices.begin(), indices.end(), m_rng);

    for (int i = 0; i < mineCount && i < static_cast<int>(indices.size()); ++i) {
        m_grid[indices[i]].state = CellState::MINE;
    }
    
    LOG_INFO("Placed " + std::to_string(mineCount) + " mines");
}

void MineField::calculateAllNumbers() {
    for (size_t i = 0; i < m_grid.size(); ++i) {
        if (m_grid[i].state == CellState::EMPTY) {
            calculateNumberForCell(i);
        }
    }
}

void MineField::calculateNumberForCell(size_t index) {
    int mineCount = 0;
    HexMath::Coord current = m_hexPositions[index];
    
    for (const auto& offset : HexMath::Directions) {
        HexMath::Coord adjacent(current.x + offset.x, current.y + offset.y);
        
        for (size_t j = 0; j < m_hexPositions.size(); ++j) {
            if (m_hexPositions[j].x == adjacent.x && m_hexPositions[j].y == adjacent.y) {
                if (m_grid[j].state == CellState::MINE) {
                    mineCount++;
                }
                break;
            }
        }
    }
    
    m_grid[index].number = mineCount;
}

std::vector<size_t> MineField::getAdjacentIndices(size_t index) const {
    std::vector<size_t> result;
    HexMath::Coord current = m_hexPositions[index];
    
    for (const auto& offset : HexMath::Directions) {
        HexMath::Coord adjacent(current.x + offset.x, current.y + offset.y);
        for (size_t j = 0; j < m_hexPositions.size(); ++j) {
            if (m_hexPositions[j].x == adjacent.x && m_hexPositions[j].y == adjacent.y) {
                result.push_back(j);
                break;
            }
        }
    }
    return result;
}

size_t MineField::findIndexByCoord(const HexMath::Coord& coord) const {
    for (size_t i = 0; i < m_hexPositions.size(); ++i) {
        if (m_hexPositions[i].x == coord.x && m_hexPositions[i].y == coord.y) {
            return i;
        }
    }
    return static_cast<size_t>(-1);  // 未找到
}

void MineField::revealCell(size_t index) {
    if (index >= m_grid.size()) return;
    
    Cell& cell = m_grid[index];
    if (cell.isRevealed || cell.isPlayerMarked || cell.isHintMarked) {
        return;
    }
    
    cell.isRevealed = true;
    
    // 如果是空格且周围无雷，连锁揭示
    if (cell.state == CellState::EMPTY && cell.number == 0) {
        revealChainRecursive(index);
    }
}

void MineField::revealChainRecursive(size_t index) {
    auto neighbors = getAdjacentIndices(index);
    
    for (size_t neighborIdx : neighbors) {
        Cell& neighbor = m_grid[neighborIdx];
        
        if (!neighbor.isRevealed && !neighbor.isPlayerMarked && !neighbor.isHintMarked) {
            neighbor.isRevealed = true;
            
            // 递归揭示
            if (neighbor.state == CellState::EMPTY && neighbor.number == 0) {
                revealChainRecursive(neighborIdx);
            }
            
            LOG_DEBUG("Revealed adjacent cell " + std::to_string(neighborIdx));
        }
    }
}

void MineField::togglePlayerMark(size_t index) {
    if (index >= m_grid.size()) return;
    Cell& cell = m_grid[index];
    if (!cell.isRevealed && !cell.isHintMarked) {
        cell.isPlayerMarked = !cell.isPlayerMarked;
    }
}

void MineField::setHintMark(size_t index) {
    if (index >= m_grid.size()) return;
    Cell& cell = m_grid[index];
    if (!cell.isRevealed && !cell.isPlayerMarked) {
        cell.isHintMarked = true;
    }
}

void MineField::revealAll() {
    for (size_t i = 0; i < m_grid.size(); ++i) {
        if (m_grid[i].state == CellState::MINE) {
            if (!m_grid[i].isPlayerMarked) {
                m_grid[i].isPlayerMarked = true;  // 自动标记未标记的地雷
            }
        } else {
            if (!m_grid[i].isRevealed) {
                m_grid[i].isRevealed = true;
            }
        }
    }
}

void MineField::revealSafeCells() {
    for (size_t i = 0; i < m_grid.size(); ++i) {
        if (m_grid[i].state == CellState::EMPTY && !m_grid[i].isRevealed) {
            m_grid[i].isRevealed = true;
        }
    }
}

bool MineField::isDefeated() const {
    for (const auto& cell : m_grid) {
        if (cell.state == CellState::MINE && cell.isRevealed) {
            return true;
        }
    }
    return false;
}

bool MineField::isAllRevealed() const {
    for (const auto& cell : m_grid) {
        if (cell.state == CellState::EMPTY && !cell.isRevealed) {
            return false;
        }
    }
    return true;
}

bool MineField::isAllMarked() const {
    // 所有地雷都被标记（玩家或提示）
    for (const auto& cell : m_grid) {
        if (cell.state == CellState::MINE && !cell.isPlayerMarked && !cell.isHintMarked) {
            return false;
        }
    }
    // 所有非雷都未被错误标记
    for (const auto& cell : m_grid) {
        if (cell.state == CellState::EMPTY && cell.isPlayerMarked && !cell.isHintMarked) {
            return false;
        }
    }
    return true;
}

std::vector<size_t> MineField::getHiddenSafeCells() const {
    std::vector<size_t> result;
    for (size_t i = 0; i < m_grid.size(); ++i) {
        const auto& cell = m_grid[i];
        if (cell.state == CellState::EMPTY && !cell.isRevealed && 
            !cell.isPlayerMarked && !cell.isHintMarked) {
            result.push_back(i);
        }
    }
    return result;
}

std::vector<size_t> MineField::getHiddenMines() const {
    std::vector<size_t> result;
    for (size_t i = 0; i < m_grid.size(); ++i) {
        const auto& cell = m_grid[i];
        if (cell.state == CellState::MINE && !cell.isPlayerMarked && !cell.isHintMarked) {
            result.push_back(i);
        }
    }
    return result;
}

std::vector<size_t> MineField::getWronglyMarkedCells() const {
    std::vector<size_t> result;
    for (size_t i = 0; i < m_grid.size(); ++i) {
        const auto& cell = m_grid[i];
        if (cell.state == CellState::EMPTY && cell.isPlayerMarked) {
            result.push_back(i);
        }
    }
    return result;
}