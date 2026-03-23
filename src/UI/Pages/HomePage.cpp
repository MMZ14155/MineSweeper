#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>

#include <SDL3/SDL.h>

#include "HomePage.h"
#include "UI/Renderers/Graphics.h"
#include "Utils/Logger.h"
#include "Core/HexMath.h"


HomePage::HomePage(SDL_Renderer* renderer, int windowWidth, int windowHeight)
    : m_renderer(renderer), m_windowWidth(windowWidth), m_windowHeight(windowHeight), m_quit(false), m_selectedLevel(-1) {
    generateHexagonPositions();
    
    m_records.resize(3, 0);
    Record::load(Record::DEFAULT_FILENAME, m_records);

    m_camera = std::make_unique<Camera>(m_windowWidth, m_windowHeight);
}

HomePage::~HomePage() {
    // 释放资源
}

void HomePage::handleEvents(SDL_Event& event) {
    if (event.type == SDL_EVENT_QUIT) {
        m_quit = true;
    } else if (event.type == SDL_EVENT_KEY_DOWN) {
        switch (event.key.key) {
            case SDLK_A:
            case SDLK_LEFT:
                m_camera->pan(40, 0); // 向右移动
            break;
            case SDLK_D:
            case SDLK_RIGHT:
                m_camera->pan(-40, 0); // 向左移动
            break;
            case SDLK_ESCAPE:
                m_quit = true;
        }
    } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        float mouseX, mouseY;
        SDL_GetMouseState(&mouseX, &mouseY);

        for (size_t i = 0; i < m_hexPositions.size(); ++i) {
            auto transform = m_camera->getTransform();
            auto [screenX, screenY] = transform.worldToScreen(m_hexPositions[i]);
            if (HexMath::Geometry::pointInHexagon(screenX, screenY, HexMath::Layout::size, static_cast<int>(mouseX), static_cast<int>(mouseY))) {
                // 检查关卡是否可以被选中
                if (i == NORMAL && m_records[EASY] == 0) {
                    LOG_INFO("NORMAL difficulty is locked because EASY has not been completed.");
                    continue;
                }
                if (i == HARD && m_records[NORMAL] == 0) {
                    LOG_INFO("HARD difficulty is locked because NORMAL has not been completed.");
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

void HomePage::update() {
    // 更新逻辑
}

void HomePage::render() {
    // 设置背景颜色为白色
    SDL_SetRenderDrawColor(m_renderer, 255, 255, 255, 255);
    SDL_RenderClear(m_renderer);

    auto transform = m_camera->getTransform();

    // 绘制六边形
    for (const auto& pos : m_hexPositions) {
        auto [screenX, screenY] = transform.worldToScreen(pos);
        Graphics::drawHexagon(m_renderer, screenX, screenY, 40, {0, 0, 0, 255});

        // 绘制锁定标志
        size_t i = &pos - &m_hexPositions[0]; // 获取当前六边形的索引
        if ((i == NORMAL && m_records[EASY] == 0) || (i == HARD && m_records[NORMAL] == 0)) {
            Graphics::drawLockSymbol(m_renderer, screenX, screenY); // 调用封装的方法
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

void HomePage::generateHexagonPositions() {
    m_hexPositions = {
        HexMath::Coord(-1, 1),
        HexMath::Coord(0, 0),
        HexMath::Coord(1, -1)
    };
}