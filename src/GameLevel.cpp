#include "HomePage.h"
#include "GameLevel.h"
#include <random>
#include <algorithm>
#include <vector>
#include <cmath>
#include <iostream>
#include <fstream>
#include <sstream>

void GameLevel::loadRecords() {
    std::ifstream file("records.txt");
    if (!file.is_open()) {
        std::cerr << "Failed to open records.txt" << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        size_t colonPos = line.find(':'); // 查找冒号位置
        if (colonPos != std::string::npos) {
            std::string difficultyStr = line.substr(0, colonPos);
            std::string countStr = line.substr(colonPos + 1);
            try {
                int count = std::stoi(countStr);
                if (difficultyStr == "EASY") {
                    m_records[0] = count;
                } else if (difficultyStr == "NORMAL") {
                    m_records[1] = count;
                } else if (difficultyStr == "HARD") {
                    m_records[2] = count;
                }
            } catch (const std::exception& e) {
                std::cerr << "Error parsing line: " << line << std::endl;
            }
        }
    }
    file.close();

    // 调试信息
    std::cout << "Records loaded successfully:" << std::endl;
    std::cout << "EASY: " << m_records[0] << ", NORMAL: " << m_records[1] << ", HARD: " << m_records[2] << std::endl;
}

void GameLevel::saveRecords() {
    // 清空文件并写入更新后的内容
    std::ofstream writeFile("records.txt", std::ios::out); // 以写入模式打开文件，这会清空现有内容
    if (!writeFile.is_open()) {
        std::cerr << "Failed to open records.txt for writing" << std::endl;
        return;
    }

    // 写入所有难度的记录
    writeFile << "EASY:" << m_records[0] << std::endl;
    writeFile << "NORMAL:" << m_records[1] << std::endl;
    writeFile << "HARD:" << m_records[2] << std::endl;

    writeFile.close();
}

void GameLevel::updateRecords(Difficulty difficulty) {
    int index = static_cast<int>(difficulty);
    if (index >= 0 && index < m_records.size()) {
        m_records[index]++;
        std::cout << "Updating records for difficulty " << static_cast<int>(difficulty) << ". New counts:" << std::endl;
        std::cout << "EASY: " << m_records[0] << ", NORMAL: " << m_records[1] << ", HARD: " << m_records[2] << std::endl;
        saveRecords();
    }
}

GameLevel::GameLevel(SDL_Renderer* renderer, int windowWidth, int windowHeight, int levelIndex, Difficulty difficulty)
    : m_renderer(renderer), m_windowWidth(windowWidth), m_windowHeight(windowHeight), m_quit(false), m_levelIndex(levelIndex), m_difficulty(difficulty) {
    std::cout << "Entering level " << m_levelIndex << std::endl;

    m_records.resize(3, 0);
    loadRecords();

    initializeBackground();
    generateRandomLevel();
    setHintCount();
    render();
}

GameLevel::~GameLevel() {
    // 释放资源
}

void GameLevel::initializeBackground() {
    // 设置背景颜色为灰色
    SDL_SetRenderDrawColor(m_renderer, 200, 200, 200, 255);
    SDL_RenderClear(m_renderer);
}

void GameLevel::generateRandomLevel() {
    generateRandomHexagonPositions();
    initializeGrid();
    placeRandomMines();
}

void GameLevel::initializeGrid() {
    m_grid.resize(m_hexPositions.size());
    for (size_t i = 0; i < m_hexPositions.size(); ++i) {
        m_grid[i] = {CellState::EMPTY, 0, false, false};
    }
}

void GameLevel::handleEvents(SDL_Event& event) {
    if (event.type == SDL_EVENT_QUIT) {
        m_quit = true;
    } else if (event.type == SDL_EVENT_KEY_DOWN) {
        switch (event.key.key) {
            case SDLK_W:
                m_offsetY += 40; // 向下移动
            break;
            case SDLK_A:
                m_offsetX += 40; // 向右移动
            break;
            case SDLK_S:
                m_offsetY -= 40; // 向上移动
            break;
            case SDLK_D:
                m_offsetX -= 40; // 向左移动
            break;
            case SDLK_O:
                m_devMode = !m_devMode; // 切换开发者模式状态
            if (m_devMode) {
                std::cout << "DEVELOPER MODE ACTIVATED!" << std::endl;
            } else {
                std::cout << "DEVELOPER MODE DEACTIVATED!" << std::endl;
            }
            break;
            case SDLK_ESCAPE:
                m_quit = true;
        }
    } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (isAllRevealed() || isAllMarked() || isDefeated()) {
            return;
        }

        // 提示功能
        if (event.button.button == SDL_BUTTON_MIDDLE) {
            if (m_hintsRemaining > 0) {
                useHint();
                checkGameStatus();
            }
            return;
        }

        float mouseX, mouseY;
        SDL_GetMouseState(&mouseX, &mouseY);

        for (size_t i = 0; i < m_hexPositions.size(); ++i) {
            auto [screenX, screenY] = convertToScreenCoordinates(m_hexPositions[i].first, m_hexPositions[i].second);
            if (isPointInHexagon(screenX, screenY, 40, mouseX, mouseY)) {
                // 处理格子点击逻辑
                if (event.button.button == SDL_BUTTON_LEFT) {
                    if (!m_grid[i].isRevealed && !m_grid[i].isPlayerMarked && !m_grid[i].isHintMarked) {
                        m_grid[i].isRevealed = true;
                        std::cout << "Left clicked on cell " << i << ", state: " << static_cast<int>(m_grid[i].state) << std::endl;
                        if (m_grid[i].state == CellState::EMPTY) {
                            calculateNumbers(i);
                            // 如果点击格子周围无地雷则尝试调用连锁揭示
                            if (m_grid[i].number == 0) {
                                revealAdjacentCells(i);
                            }
                        }
                    }
                } else if (event.button.button == SDL_BUTTON_RIGHT) {
                    if (!m_grid[i].isRevealed && !m_grid[i].isHintMarked) {
                        m_grid[i].isPlayerMarked = !m_grid[i].isPlayerMarked;
                        std::cout << "Right clicked on cell " << i << ", now marked: " << m_grid[i].isPlayerMarked << std::endl;
                    }
                }

                // 检查是否点击了中心格子
                if (m_hexPositions[i].first == 0 && m_hexPositions[i].second == 0) {
                    m_showStartIcon = false; // 设置标志位，表示不再显示开始图标
                }

                checkGameStatus();

                break;
            }
        }
    } else if (event.type == SDL_EVENT_WINDOW_EXPOSED) {
        // 窗口暴露事件，重新渲染
        render();
    }
}

void GameLevel::update() {
    // 更新游戏逻辑
}

void GameLevel::render() {
    // 设置背景颜色为白色
    SDL_SetRenderDrawColor(m_renderer, 255, 255, 255, 255);
    SDL_RenderClear(m_renderer);

    // 绘制六边形网格
    for (size_t i = 0; i < m_hexPositions.size(); ++i) {
        auto [screenX, screenY] = convertToScreenCoordinates(m_hexPositions[i].first, m_hexPositions[i].second);
        Cell& cell = m_grid[i];

        SDL_Color color;
        if (cell.isPlayerMarked || cell.isHintMarked) {
            color = {200, 200, 200, 255}; // 标记视为空白
        } else if (cell.isRevealed) {
            if (cell.state == CellState::MINE) {
                color = {255, 0, 0, 255}; // 红色地雷
            } else {
                color = {200, 200, 200, 255}; // 空白格子
            }
        } else {
            color = {100, 100, 100, 255}; // 未揭开的格子
        }

        drawHexagon(m_renderer, screenX, screenY, 40, color);

        if (cell.isPlayerMarked) {
            drawUpwardTriangle(m_renderer, screenX, screenY, 20, {255, 0, 0, 255});
        } else if (cell.isHintMarked) {
            drawUpwardTriangle(m_renderer, screenX, screenY, 20, {39, 129, 189, 255});
        } else if (cell.isRevealed) {
            if (cell.state == CellState::EMPTY) {
                int num = cell.number;
                drawRomanNumeral(m_renderer, screenX, screenY, num);
            }
        }

        // 在失败后显示所有地雷的红三角图标
        if (isDefeated() && cell.state == CellState::MINE && !cell.isPlayerMarked && !cell.isHintMarked) {
            drawUpwardTriangle(m_renderer, screenX, screenY, 20, {255, 0, 0, 255});
        }

        // 在开发者模式下显示所有地雷的位置
        if (m_devMode && cell.state == CellState::MINE) {
            SDL_SetRenderDrawColor(m_renderer, 255, 0, 0, 100); // 半透明红色
            drawCircle(m_renderer, screenX, screenY, 30); // 填充圆形（需要自定义函数）
        }
    }

    // 绘制初始六边形的绿色向右三角形标志
    if (m_showStartIcon) {
        auto [centerScreenX, centerScreenY] = convertToScreenCoordinates(0, 0);
        drawRightTriangle(m_renderer, centerScreenX, centerScreenY, 20, {0, 255, 0, 255});
    }

    // 绘制所有提示图标
    drawFixedIcon();

    SDL_RenderPresent(m_renderer);
}

bool GameLevel::quitRequested() const {
    return m_quit;
}

void GameLevel::drawHexagon(SDL_Renderer* renderer, int centerX, int centerY, int radius, SDL_Color color) const {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    std::vector<SDL_FPoint> vertices;
    for (int i = 0; i < 6; ++i) {
        double angle = M_PI / 3 * i;
        float x = static_cast<float>(centerX + radius * cos(angle));
        float y = static_cast<float>(centerY + radius * sin(angle));
        vertices.push_back({x, y});
    }

    SDL_RenderLines(renderer, vertices.data(), vertices.size());
    SDL_RenderLine(renderer, vertices.back().x, vertices.back().y, vertices[0].x, vertices[0].y);
}

void GameLevel::drawRightTriangle(SDL_Renderer* renderer, int centerX, int centerY, int size, SDL_Color color) const {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    std::vector<SDL_FPoint> vertices;
    vertices.push_back({static_cast<float>(centerX + size), static_cast<float>(centerY)});
    vertices.push_back({static_cast<float>(centerX - size), static_cast<float>(centerY + size)});
    vertices.push_back({static_cast<float>(centerX - size), static_cast<float>(centerY - size)});
    vertices.push_back({static_cast<float>(centerX + size), static_cast<float>(centerY)});

    SDL_RenderLines(renderer, vertices.data(), vertices.size());
}

void GameLevel::drawUpwardTriangle(SDL_Renderer* renderer, int centerX, int centerY, int size, SDL_Color color) const {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    std::vector<SDL_FPoint> vertices;
    vertices.push_back({static_cast<float>(centerX), static_cast<float>(centerY - size)});
    vertices.push_back({static_cast<float>(centerX - size), static_cast<float>(centerY + size)});
    vertices.push_back({static_cast<float>(centerX + size), static_cast<float>(centerY + size)});
    vertices.push_back({static_cast<float>(centerX), static_cast<float>(centerY - size)});

    SDL_RenderLines(renderer, vertices.data(), vertices.size());
}

void GameLevel::drawCircle(SDL_Renderer* renderer, int x, int y, int radius) {
    for (int angle = 0; angle < 360; angle++) {
        float radians = angle * M_PI / 180;
        int dx = static_cast<int>(radius * cos(radians));
        int dy = static_cast<int>(radius * sin(radians));
        SDL_RenderLine(renderer, x, y, x + dx, y + dy);
    }
}

void GameLevel::drawRomanNumeral(SDL_Renderer* renderer, int centerX, int centerY, int number) const {
    SDL_SetRenderDrawColor(renderer, 39, 129, 189, 255); // 设置为亮蓝色

    switch (number) {
        case 0:
            // 绘制 'X' 表示 0
            SDL_RenderLine(renderer, centerX - 15, centerY - 15, centerX + 15, centerY + 15);
            SDL_RenderLine(renderer, centerX + 15, centerY - 15, centerX - 15, centerY + 15);
            break;
        case 1:
            // 绘制 'I' 表示 1
            SDL_RenderLine(renderer, centerX, centerY - 10, centerX, centerY + 10);
            break;
        case 2:
            // 绘制 'II' 表示 2
            SDL_RenderLine(renderer, centerX - 5, centerY - 10, centerX - 5, centerY + 10);
            SDL_RenderLine(renderer, centerX + 5, centerY - 10, centerX + 5, centerY + 10);
            break;
        case 3:
            // 绘制 'III' 表示 3
            SDL_RenderLine(renderer, centerX - 10, centerY - 10, centerX - 10, centerY + 10);
            SDL_RenderLine(renderer, centerX, centerY - 10, centerX, centerY + 10);
            SDL_RenderLine(renderer, centerX + 10, centerY - 10, centerX + 10, centerY + 10);
            break;
        case 4:
            // 绘制 'IV' 表示 4
            SDL_RenderLine(renderer, centerX - 12.5, centerY - 10, centerX - 12.5, centerY + 10);
            SDL_RenderLine(renderer, centerX - 7.5, centerY - 10, centerX + 2.5, centerY + 10);
            SDL_RenderLine(renderer, centerX + 12.5, centerY - 10, centerX + 2.5, centerY + 10);
            break;
        case 5:
            // 绘制 'V' 表示 5
            SDL_RenderLine(renderer, centerX - 10, centerY - 10, centerX, centerY + 10);
            SDL_RenderLine(renderer, centerX + 10, centerY - 10, centerX, centerY + 10);
            break;
        case 6:
            // 绘制 'VI' 表示 6
            SDL_RenderLine(renderer, centerX - 12.5, centerY - 10, centerX - 2.5, centerY + 10);
            SDL_RenderLine(renderer, centerX + 7.5, centerY - 10, centerX - 2.5, centerY + 10);
            SDL_RenderLine(renderer, centerX + 12.5, centerY - 10, centerX + 12.5, centerY + 10);
            break;
        default:
            break;
    }
}

void GameLevel::drawFixedIcon() {
    if (isAllRevealed() || isAllMarked()) {
        drawVictoryIcon(m_renderer);
    } else if (isDefeated()) {
        drawDefeatIcon(m_renderer);
    } else {
        if (m_hintsRemaining > 0) {
            drawHintIcon(m_renderer);
        }
    }
}

void GameLevel::drawVictoryIcon(SDL_Renderer* renderer) {
    SDL_Color color = {0, 150, 0, 255}; // 绿色
    const int radius = 20; // 半径为20，直径为40
    int x = m_windowWidth - radius - 10; // 距离右边缘10像素
    int y = radius + 10; // 距离上边缘10像素

    // 绘制绿色对勾
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderLine(renderer, x - 40, y + 10, x - 30, y + 40);
    SDL_RenderLine(renderer, x, y, x - 30, y + 40);
}

void GameLevel::drawDefeatIcon(SDL_Renderer* renderer) {
    SDL_Color color = {255, 0, 0, 255}; // 红色
    const int radius = 20; // 半径为20，直径为40
    int x = m_windowWidth - radius - 10; // 距离右边缘10像素
    int y = radius + 10; // 距离上边缘10像素

    // 绘制红色叉子
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    int startX1 = x - static_cast<int>(radius * 0.707); // 45°方向的起点
    int startY1 = y - static_cast<int>(radius * 0.707);
    int endX1 = x + static_cast<int>(radius * 0.707); // 45°方向的终点
    int endY1 = y + static_cast<int>(radius * 0.707);
    SDL_RenderLine(renderer, startX1, startY1, endX1, endY1);

    int startX2 = x + static_cast<int>(radius * 0.707); // 135°方向的起点
    int startY2 = y - static_cast<int>(radius * 0.707);
    int endX2 = x - static_cast<int>(radius * 0.707); // 135°方向的终点
    int endY2 = y + static_cast<int>(radius * 0.707);
    SDL_RenderLine(renderer, startX2, startY2, endX2, endY2);
}

void GameLevel::drawHintIcon(SDL_Renderer* renderer) {
    SDL_Color color = {0, 0, 255, 255}; // 图标颜色
    const int radius = 20; // 半径为20，直径为40
    const int numPoints = 40; // 使用40边形近似圆
    int x = m_windowWidth - radius - 10; // 距离右边缘10像素
    int y = radius + 10; // 距离上边缘10像素

    // 将 SDL_Color 转换为 SDL_FColor
    SDL_FColor fcolor;
    fcolor.r = color.r / 255.0f;
    fcolor.g = color.g / 255.0f;
    fcolor.b = color.b / 255.0f;
    fcolor.a = color.a / 255.0f;

    // 绘制空心圆
    std::vector<SDL_FPoint> circlePoints;
    for (int i = 0; i < numPoints; ++i) {
        double angle = (2 * M_PI * i) / numPoints;
        float dx = static_cast<float>(radius * cos(angle));
        float dy = static_cast<float>(radius * sin(angle));
        circlePoints.push_back({x + dx, y + dy});
    }
    SDL_RenderLines(renderer, circlePoints.data(), circlePoints.size());
    SDL_RenderLine(renderer, circlePoints.back().x, circlePoints.back().y, circlePoints.front().x, circlePoints.front().y);

    // 绘制左下角45°的直线
    int lineLength = 20; // 直线长度为20
    int startX = x - static_cast<int>(radius * cos(M_PI / 4)); // 45°方向的起点x坐标
    int startY = y + static_cast<int>(radius * sin(M_PI / 4)); // 45°方向的起点y坐标
    int endX = startX - lineLength; // 直线终点x坐标
    int endY = startY + lineLength; // 直线终点y坐标

    // 确保直线在圆内
    if (startX > x - radius && startY < y + radius) {
        SDL_RenderLine(renderer, startX, startY, endX, endY);
    }
}

void GameLevel::generateRandomHexagonPositions() {
    m_hexPositions.clear();
    m_hexPositions.push_back({0, 0}); // 从中心六边形开始

    // 根据难度设置目标六边形数目
    int targetHexagons;
    switch (m_difficulty) {
        case Difficulty::EASY:
            targetHexagons = 20;
        break;
        case Difficulty::NORMAL:
            targetHexagons = 40;
        break;
        case Difficulty::HARD:
            targetHexagons = 200;
        break;
        default:
            targetHexagons = 40;
    }

    const double deviationPercentage = 0.05; // ±5% 的偏差
    const int deviation = static_cast<int>(targetHexagons * deviationPercentage);
    const int minHexagons = targetHexagons - deviation;
    const int maxHexagons = targetHexagons + deviation;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::vector<std::pair<int, int>> availablePositions = {{0, 0}}; // 初始可用位置

    while (m_hexPositions.size() < maxHexagons) {
        // 随机选择一个已存在的六边形
        int index = gen() % availablePositions.size();
        auto [x, y] = availablePositions[index];

        // 随机选择一个方向来生成新六边形
        std::vector<std::pair<int, int>> directions = {
            {0, 2}, {0, -2}, {1, 1}, {-1, -1}, {1, -1}, {-1, 1}
        };
        std::shuffle(directions.begin(), directions.end(), gen);

        bool addedNewHex = false;

        for (const auto& [dx, dy] : directions) {
            int nx = x + dx;
            int ny = y + dy;

            // 检查该位置是否已存在
            bool exists = false;
            for (const auto& pos : m_hexPositions) {
                if (pos.first == nx && pos.second == ny) {
                    exists = true;
                    break;
                }
            }

            if (!exists) {
                m_hexPositions.push_back({nx, ny});
                addedNewHex = true;

                // 将新位置添加到可用位置列表中
                availablePositions.push_back({nx, ny});

                // 检查是否达到最小数量要求
                if (m_hexPositions.size() >= minHexagons) {
                    break;
                }
            }

            if (m_hexPositions.size() >= maxHexagons) {
                break;
            }
        }

        // 如果没有添加新六边形，混洗可用位置以增加随机性
        if (!addedNewHex) {
            std::shuffle(availablePositions.begin(), availablePositions.end(), gen);
        }
    }
}

std::pair<int, int> GameLevel::convertToScreenCoordinates(int x, int y) const {
    int cellSize = 40; // 六边形的大小
    double cellHeight = cellSize * sqrt(3) / 2; // 六边形高度
    double cellWidth = cellSize * 1.5; // 六边形宽度

    // 基准点（中心点）的屏幕坐标
    int centerX = m_windowWidth / 2;
    int centerY = m_windowHeight / 2;

    // 计算 x 和 y 方向的偏移
    int offsetX = x * (int)(cellWidth);
    int offsetY = y * (int)(cellHeight);

    // 计算最终的屏幕坐标
    int screenX = centerX + offsetX + m_offsetX;
    int screenY = centerY + offsetY + m_offsetY;

    return {screenX, screenY};
}

bool GameLevel::isPointInHexagon(int centerX, int centerY, int radius, int x, int y) const {
    double distance = sqrt(pow(x - centerX, 2) + pow(y - centerY, 2));
    return distance <= radius;
}

void GameLevel::placeRandomMines() {
    // 避免在中心位置放置地雷
    std::vector<size_t> indices;

    for (size_t i = 0; i < m_hexPositions.size(); ++i) {
        // 如果不是中心六边形，则可以放置地雷
        if (m_hexPositions[i].first != 0 || m_hexPositions[i].second != 0) {
            indices.push_back(i);
        }
    }

    // 根据难度设置地雷比例
    double minePercentage;
    switch (m_difficulty) {
        case Difficulty::EASY:
            minePercentage = 0.20; // 20%
        break;
        case Difficulty::NORMAL:
            minePercentage = 0.25; // 25%
        break;
        case Difficulty::HARD:
            minePercentage = 0.30; // 30%
        break;
        default:
            minePercentage = 0.25;
    }

    // 计算地雷数目（四舍五入）
    int mineCount = static_cast<int>(indices.size() * minePercentage + 0.5);

    // 随机放置地雷
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(indices.begin(), indices.end(), gen);

    for (int i = 0; i < mineCount && i < indices.size(); ++i) {
        int index = indices[i];
        m_grid[index].state = CellState::MINE;
    }
}

void GameLevel::calculateNumbers(size_t index) {
    // 初始化计数器
    int mineCount = 0;

    // 当前六边形的逻辑坐标
    int x = m_hexPositions[index].first;
    int y = m_hexPositions[index].second;

    // 定义六边形网格中相邻格子的偏移量
    std::vector<std::pair<int, int>> adjacentOffsets = {
        {0, 2}, {0, -2}, {1, 1}, {-1, -1}, {1, -1}, {-1, 1}
    };

    // 遍历所有相邻格子的偏移量
    for (const auto& offset : adjacentOffsets) {
        // 计算相邻格子的逻辑坐标
        int adjacentX = x + offset.first;
        int adjacentY = y + offset.second;

        // 遍历所有格子以找到匹配的相邻格子
        for (size_t j = 0; j < m_hexPositions.size(); ++j) {
            // 如果找到匹配的相邻格子
            if (m_hexPositions[j].first == adjacentX && m_hexPositions[j].second == adjacentY) {
                // 如果相邻格子是地雷，增加计数器
                if (m_grid[j].state == CellState::MINE) {
                    mineCount++;
                }
                break; // 找到相邻格子后退出循环
            }
        }
    }

    // 更新当前格子的状态为周围地雷的数量
    m_grid[index].number = mineCount;

    std::cout << "Calculated number for cell " << index << ": " << m_grid[index].number << std::endl;
}

bool GameLevel::isAllRevealed() {
    for (size_t i = 0; i < m_grid.size(); ++i) {
        if (m_grid[i].state == CellState::EMPTY && !m_grid[i].isRevealed) {
            return false;
        }
    }
    return true;
}

bool GameLevel::isAllMarked() {
    // 检查所有地雷是否都被标记
    for (size_t i = 0; i < m_grid.size(); ++i) {
        if (m_grid[i].state == CellState::MINE && !m_grid[i].isPlayerMarked && !m_grid[i].isHintMarked) {
            return false;
        }
    }

    // 检查所有非地雷格子是否都没有被标记
    for (size_t i = 0; i < m_grid.size(); ++i) {
        if (m_grid[i].state == CellState::EMPTY && m_grid[i].isPlayerMarked && !m_grid[i].isHintMarked) {
            return false;
        }
    }

    return true;
}

bool GameLevel::isDefeated() {
    for (size_t i = 0; i < m_grid.size(); ++i) {
        if (m_grid[i].state == CellState::MINE && m_grid[i].isRevealed) {
            return true;
        }
    }
    return false;
}

void GameLevel::setHintCount() {
    switch (m_difficulty) {
        case Difficulty::EASY:
            m_hintsRemaining = 1;
        break;
        case Difficulty::NORMAL:
            m_hintsRemaining = 2;
        break;
        case Difficulty::HARD:
            m_hintsRemaining = 5;
        break;
        default:
            m_hintsRemaining = 1;
    }
    std::cout << "Hints remaining: " << m_hintsRemaining << std::endl;
}

void GameLevel::useHint() {
    if (m_hintsRemaining <= 0) {
        std::cout << "Hints remaining: " << m_hintsRemaining << std::endl;
        return;
    }

    // 查找一个未被标记且未被揭开的非地雷格子
    for (size_t i = 0; i < m_grid.size(); ++i) {
        if (m_grid[i].state == CellState::EMPTY && !m_grid[i].isRevealed && !m_grid[i].isPlayerMarked && !m_grid[i].isHintMarked) {
            // 揭开这个格子
            m_grid[i].isRevealed = true;
            calculateNumbers(i);
            std::cout << "Hint used on cell " << i << std::endl;

            // 检查是否提示了中心格子
            if (m_hexPositions[i].first == 0 && m_hexPositions[i].second == 0) {
                m_showStartIcon = false;
            }

            // 减少剩余提示次数
            m_hintsRemaining--;
            std::cout << "Hints remaining: " << m_hintsRemaining << std::endl;

            return;
        }
    }

    // 如果前一个条件不满足，提示一个未标记的地雷格子
    for (size_t i = 0; i < m_grid.size(); ++i) {
        if (m_grid[i].state == CellState::MINE && !m_grid[i].isPlayerMarked && !m_grid[i].isHintMarked) {
            m_grid[i].isHintMarked = true;
            calculateNumbers(i);
            std::cout << "Hint used to mark mine at cell " << i << std::endl;

            // 减少剩余提示次数
            m_hintsRemaining--;
            std::cout << "Hints remaining: " << m_hintsRemaining << std::endl;

            return;
        }
    }

    // 如果前两个条件不满足，取消一个被错误标记的格子的玩家标记
    for (size_t i = 0; i < m_grid.size(); ++i) {
        if (m_grid[i].state == CellState::EMPTY && m_grid[i].isPlayerMarked) {
            m_grid[i].isPlayerMarked = false;
            std::cout << "Hint used to unmark wrongly marked cell " << i << std::endl;

            // 递归调用以揭开格子并减少剩余提示次数
            useHint();

            return;
        }
    }

    std::cout << "No suitable cell" << std::endl;
}

void GameLevel::revealAdjacentCells(size_t index) {
    // 当前格子的坐标
    int x = m_hexPositions[index].first;
    int y = m_hexPositions[index].second;

    // 定义六边形网格中相邻格子的偏移量
    std::vector<std::pair<int, int>> adjacentOffsets = {
        {0, 2}, {0, -2}, {1, 1}, {-1, -1}, {1, -1}, {-1, 1}
    };

    // 遍历所有相邻格子的偏移量
    for (const auto& offset : adjacentOffsets) {
        // 计算相邻格子的逻辑坐标
        int adjacentX = x + offset.first;
        int adjacentY = y + offset.second;

        // 遍历所有格子以找到匹配的相邻格子
        for (size_t j = 0; j < m_hexPositions.size(); ++j) {
            // 如果找到匹配的相邻格子
            if (m_hexPositions[j].first == adjacentX && m_hexPositions[j].second == adjacentY) {
                Cell& cell = m_grid[j];

                // 如果相邻格子未被揭示且未被标记，就揭示它
                if (!cell.isRevealed && !cell.isPlayerMarked && !cell.isHintMarked) {
                    cell.isRevealed = true;
                    calculateNumbers(j);

                    // 如果相邻格子也是标记为0的，继续连锁揭示
                    if (m_grid[j].state == CellState::EMPTY && m_grid[j].number == 0) {
                        revealAdjacentCells(j);
                    }

                    std::cout << "Revealed adjacent cell " << j << std::endl;
                }

                break; // 找到相邻格子后退出循环
            }
        }
    }

    // 判断连锁揭示增强是否启用
}

void GameLevel::revealAllCells() {
    for (size_t i = 0; i < m_hexPositions.size(); ++i) {
        if (m_grid[i].state == CellState::MINE) {
            if (!m_grid[i].isPlayerMarked) {
                m_grid[i].isPlayerMarked = true; // 自动以玩家标记模式标记未被玩家标记的地雷
            }
        } else {
            if (!m_grid[i].isRevealed) {
                m_grid[i].isRevealed = true; // 揭示所有非地雷的格子
                calculateNumbers(i); // 计算并显示周围地雷数量
            }
        }
    }
}

void GameLevel::checkGameStatus() {
    // 检查失败条件
    if (isDefeated()) {
        std::cout << "Defeated" << std::endl;
        m_showStartIcon = false;
    }

    // 检查胜利条件
    if (isAllRevealed() || isAllMarked()) {
        std::cout << "Victory" << std::endl;
        m_showStartIcon = false;
        revealAllCells();
        updateRecords(m_difficulty);
    }
}