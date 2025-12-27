#include "HomePage.h"
#include <SDL3/SDL.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>

HomePage::HomePage(SDL_Renderer* renderer, int windowWidth, int windowHeight)
    : m_renderer(renderer), m_windowWidth(windowWidth), m_windowHeight(windowHeight), m_quit(false), m_selectedLevel(-1) {
    generateHexagonPositions();
    m_records.resize(3, 0);
    loadRecords();
}

HomePage::~HomePage() {
    // 释放资源
}

void HomePage::loadRecords() {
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
}

void HomePage::handleEvents(SDL_Event& event) {
    if (event.type == SDL_EVENT_QUIT) {
        m_quit = true;
    } else if (event.type == SDL_EVENT_KEY_DOWN) {
        switch (event.key.key) {
            case SDLK_A:
                m_offsetX += 40; // 向右移动
            break;
            case SDLK_D:
                m_offsetX -= 40; // 向左移动
            break;
            case SDLK_ESCAPE:
                m_quit = true;
        }
    } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        float mouseX, mouseY;
        SDL_GetMouseState(&mouseX, &mouseY);

        for (size_t i = 0; i < m_hexPositions.size(); ++i) {
            auto [screenX, screenY] = convertToScreenCoordinates(m_hexPositions[i].first, m_hexPositions[i].second);
            if (isPointInHexagon(screenX, screenY, 40, mouseX, mouseY)) {
                // 检查关卡是否可以被选中
                if (i == NORMAL && m_records[EASY] == 0) {
                    std::cout << "NORMAL difficulty is locked because EASY has not been completed." << std::endl;
                    continue;
                }
                if (i == HARD && m_records[NORMAL] == 0) {
                    std::cout << "HARD difficulty is locked because NORMAL has not been completed." << std::endl;
                    continue;
                }
                // 根据难度级别设置选中的关卡
                Difficulty difficulty = static_cast<Difficulty>(i);
                m_selectedLevel = static_cast<int>(difficulty);
                m_quit = true; // 退出主页循环，进入游戏关卡
                break;
            }
        }
    }
}

bool HomePage::isPointInHexagon(int centerX, int centerY, int radius, int x, int y) const {
    // 计算点到六边形中心的距离
    double distance = sqrt(pow(x - centerX, 2) + pow(y - centerY, 2));
    return distance <= radius;
}

void HomePage::update() {
    // 更新逻辑
}

void HomePage::render() {
    // 设置背景颜色为白色
    SDL_SetRenderDrawColor(m_renderer, 255, 255, 255, 255);
    SDL_RenderClear(m_renderer);

    // 绘制六边形
    for (const auto& pos : m_hexPositions) {
        auto [screenX, screenY] = convertToScreenCoordinates(pos.first, pos.second);
        drawHexagon(m_renderer, screenX, screenY, 40, {0, 0, 0, 255});

        // 绘制锁定标志
        size_t i = &pos - &m_hexPositions[0]; // 获取当前六边形的索引
        if ((i == NORMAL && m_records[EASY] == 0) || (i == HARD && m_records[NORMAL] == 0)) {
            drawLockSymbol(m_renderer, screenX, screenY); // 调用封装的方法
        }
    }

    SDL_RenderPresent(m_renderer);
}

bool HomePage::quitRequested() const {
    return m_quit;
}

int HomePage::getSelectedLevel() const {
    return m_selectedLevel;
}

void HomePage::drawHexagon(SDL_Renderer* renderer, int centerX, int centerY, int radius, SDL_Color color) const {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    std::vector<SDL_FPoint> vertices;
    for (int i = 0; i < 6; ++i) {
        double angle = M_PI / 3 * i; // 60度的弧度
        float x = centerX + radius * cos(angle);
        float y = centerY + radius * sin(angle);
        vertices.push_back({x, y});
    }

    // 绘制六边形
    SDL_RenderLines(renderer, vertices.data(), vertices.size());
    SDL_RenderLine(renderer, vertices.back().x, vertices.back().y, vertices[0].x, vertices[0].y);
}

void HomePage::drawLockSymbol(SDL_Renderer* renderer, int centerX, int centerY) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // 设置为红色
    SDL_RenderLine(renderer, centerX - 15, centerY - 15, centerX + 15, centerY + 15);
    SDL_RenderLine(renderer, centerX + 15, centerY - 15, centerX - 15, centerY + 15);
}

void HomePage::generateHexagonPositions() {
    // 预先生成的逻辑坐标
    m_hexPositions = {
        {-1, 1},
        {0, 0},
        {1, -1}
    };
}

std::pair<int, int> HomePage::convertToScreenCoordinates(int x, int y) const {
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
    int screenY = centerY + offsetY;

    return {screenX, screenY};
}