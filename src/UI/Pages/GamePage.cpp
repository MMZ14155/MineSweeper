#include <algorithm>
#include <fstream>
#include <random>
#include <sstream>

#include "GamePage.h"
#include "Core/HexMath.h"
#include "UI/Renderers/Graphics.h"
#include "Utils/Logger.h"

GamePage::GamePage(SDL_Renderer* renderer, int windowWidth, int windowHeight, int levelIndex, Difficulty difficulty)
    : m_renderer(renderer), m_windowWidth(windowWidth), m_windowHeight(windowHeight), m_quit(false), m_levelIndex(levelIndex), m_difficulty(difficulty) {
    
    LOG_INFO("Entering GamePage level " + std::to_string(m_levelIndex));
    initialize();
}

GamePage::~GamePage() {
    // 释放资源
}

void GamePage::initialize() {
    // 初始化记录
    m_records.resize(3, 0);
    Record::load(Record::DEFAULT_FILENAME, m_records);
    
    // 初始化游戏
    m_mineField = std::make_unique<MineField>(m_difficulty);
    m_mineField->generate(m_windowWidth, m_windowHeight);
    m_camera = std::make_unique<Camera>(m_windowWidth, m_windowHeight);
    
    setHintCount();
}

void GamePage::updateRecords() {
    // 直接使用成员变量 m_difficulty
    int index = static_cast<int>(m_difficulty);
    if (index >= 0 && index < static_cast<int>(m_records.size())) {
        m_records[index]++;
        LOG_INFO("Updating records for difficulty " + std::to_string(index));
        Record::save(Record::DEFAULT_FILENAME, m_records);
    }
}

void GamePage::initializeBackground() {
    // 设置背景颜色为灰色
    SDL_SetRenderDrawColor(m_renderer, 200, 200, 200, 255);
    SDL_RenderClear(m_renderer);
}

void GamePage::handleEvents(SDL_Event& event) {
    if (event.type == SDL_EVENT_QUIT) {
        m_quit = true;
    } else if (event.type == SDL_EVENT_KEY_DOWN) {
        switch (event.key.key) {
            case SDLK_W:
            case SDLK_UP: 
                m_camera->pan(0, 40);
                break;
            case SDLK_A:
            case SDLK_LEFT: 
                m_camera->pan(40, 0);
                break;
            case SDLK_S:
            case SDLK_DOWN: 
                m_camera->pan(0, -40);
                break;
            case SDLK_D:
            case SDLK_RIGHT: 
                m_camera->pan(-40, 0);
                break;
            case SDLK_O:
                m_devMode = !m_devMode;
                LOG_INFO(m_devMode ? "DEVELOPER MODE ACTIVATED!" : "DEVELOPER MODE DEACTIVATED!");
                break;
            case SDLK_ESCAPE: m_quit = true;
        }
    } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (!m_mineField || isAllRevealed() || isAllMarked() || isDefeated()) {
            return;
        }

        // 提示功能（中键）
        if (event.button.button == SDL_BUTTON_MIDDLE) {
            if (m_hintsRemaining > 0) {
                useHint();
                checkGameStatus();
            }
            return;
        }

        float mouseX, mouseY;
        SDL_GetMouseState(&mouseX, &mouseY);

        auto transform = m_camera->getTransform();
        
        // 遍历所有格子检测点击
        for (size_t i = 0; i < m_mineField->getCellCount(); ++i) {
            auto coord = m_mineField->getCoord(i);
            auto [screenX, screenY] = transform.worldToScreen(coord);
            
            if (HexMath::Geometry::pointInHexagon(screenX, screenY, HexMath::Layout::size, 
                                                   static_cast<int>(mouseX), static_cast<int>(mouseY))) {
                
                if (event.button.button == SDL_BUTTON_LEFT) {
                    auto& cell = m_mineField->getCell(i);
                    if (!cell.isRevealed && !cell.isPlayerMarked && !cell.isHintMarked) {
                        LOG_DEBUG("Left clicked on cell " + std::to_string(i));
                        m_mineField->revealCell(i);
                    }
                } else if (event.button.button == SDL_BUTTON_RIGHT) {
                    m_mineField->togglePlayerMark(i);
                    auto& cell = m_mineField->getCell(i);
                    LOG_DEBUG("Right clicked on cell " + std::to_string(i) + ", now marked: " + 
                             std::to_string(cell.isPlayerMarked));
                }

                // 检查是否点击中心格子 (0,0)
                if (coord.x == 0 && coord.y == 0) {
                    m_showStartIcon = false;
                }

                checkGameStatus();
                break;
            }
        }
    } else if (event.type == SDL_EVENT_WINDOW_EXPOSED) {
        render();
    }
}

void GamePage::update() {
    // 更新游戏逻辑
}

void GamePage::render() {
    SDL_SetRenderDrawColor(m_renderer, 255, 255, 255, 255);
    SDL_RenderClear(m_renderer);

    if (m_mineField) {
        renderGrid();
    }

    // 绘制开始图标
    if (m_showStartIcon) {
        auto transform = m_camera->getTransform();
        auto [centerScreenX, centerScreenY] = transform.worldToScreen(HexMath::Coord(0, 0));
        Graphics::drawRightTriangle(m_renderer, centerScreenX, centerScreenY, 20, {0, 255, 0, 255});
    }

    drawFixedIcon();
    SDL_RenderPresent(m_renderer);
}

void GamePage::renderGrid() {
    auto transform = m_camera->getTransform();
    
    for (size_t i = 0; i < m_mineField->getCellCount(); ++i) {
        auto coord = m_mineField->getCoord(i);
        auto [screenX, screenY] = transform.worldToScreen(coord);
        const auto& cell = m_mineField->getCell(i);

        // 确定颜色
        SDL_Color color;
        if (cell.isPlayerMarked || cell.isHintMarked) {
            color = {200, 200, 200, 255};
        } else if (cell.isRevealed) {
            if (cell.state == CellState::MINE) {
                color = {255, 0, 0, 255};
            } else {
                color = {200, 200, 200, 255};
            }
        } else {
            color = {100, 100, 100, 255};
        }

        Graphics::drawHexagon(m_renderer, screenX, screenY, HexMath::Layout::size, color);

        // 绘制标记和数字
        if (cell.isPlayerMarked) {
            Graphics::drawUpwardTriangle(m_renderer, screenX, screenY, 20, {255, 0, 0, 255});
        } else if (cell.isHintMarked) {
            Graphics::drawUpwardTriangle(m_renderer, screenX, screenY, 20, {39, 129, 189, 255});
        } else if (cell.isRevealed && cell.state == CellState::EMPTY) {
            Graphics::drawRomanNumeral(m_renderer, screenX, screenY, cell.number);
        }

        // 失败后显示地雷
        if (isDefeated() && cell.state == CellState::MINE && 
            !cell.isPlayerMarked && !cell.isHintMarked) {
            Graphics::drawUpwardTriangle(m_renderer, screenX, screenY, 20, {255, 0, 0, 255});
        }

        // 开发者模式
        if (m_devMode && cell.state == CellState::MINE) {
            SDL_SetRenderDrawColor(m_renderer, 255, 0, 0, 100);
            Graphics::drawCircle(m_renderer, screenX, screenY, 30);
        }
    }
}

bool GamePage::quitRequested() const {
    return m_quit;
}

void GamePage::drawFixedIcon() {
    if (isAllRevealed() || isAllMarked()) {
        Graphics::drawVictoryIcon(m_renderer, m_windowWidth, m_windowHeight);
    } else if (isDefeated()) {
        Graphics::drawDefeatIcon(m_renderer, m_windowWidth, m_windowHeight);
    } else {
        if (m_hintsRemaining > 0) {
            Graphics::drawHintIcon(m_renderer, m_windowWidth, m_windowHeight);
        }
    }
}

void GamePage::setHintCount() {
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
    LOG_INFO("Hints remaining: " + std::to_string(m_hintsRemaining));
}

void GamePage::useHint() {
    if (m_hintsRemaining <= 0 || !m_mineField) return;

    // 提示安全格子
    auto safeCells = m_mineField->getHiddenSafeCells();
    if (!safeCells.empty()) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(0, safeCells.size() - 1);
        size_t target = safeCells[dist(gen)];
        
        m_mineField->revealCell(target);
        LOG_INFO("Hint used on safe cell " + std::to_string(target));
        m_hintsRemaining--;
        
        // 检查是否提示了中心
        auto coord = m_mineField->getCoord(target);
        if (coord.x == 0 && coord.y == 0) m_showStartIcon = false;
        
        LOG_INFO("Hints remaining: " + std::to_string(m_hintsRemaining));
        return;
    }

    // 标记未标记的地雷
    auto hiddenMines = m_mineField->getHiddenMines();
    if (!hiddenMines.empty()) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(0, hiddenMines.size() - 1);
        size_t target = hiddenMines[dist(gen)];
        
        m_mineField->setHintMark(target);
        LOG_INFO("Hint used to mark mine at cell " + std::to_string(target));
        m_hintsRemaining--;
        LOG_INFO("Hints remaining: " + std::to_string(m_hintsRemaining));
        return;
    }

    // 取消错误标记
    auto wrongMarks = m_mineField->getWronglyMarkedCells();
    if (!wrongMarks.empty()) {
        size_t target = wrongMarks[0];
        auto& cell = m_mineField->getCell(target);
        cell.isPlayerMarked = false;  // 直接取消标记
        LOG_INFO("Hint used to unmark wrongly marked cell " + std::to_string(target));
        
        // 递归调用以执行下一个提示
        useHint();
        return;
    }

    LOG_WARN("No suitable cell for hint");
}

void GamePage::checkGameStatus() {
    if (isDefeated()) {
        LOG_INFO("Defeated");
        m_showStartIcon = false;
    }

    if (isAllRevealed() || isAllMarked()) {
        LOG_INFO("Victory");
        m_showStartIcon = false;
        m_mineField->revealAll();
        updateRecords();
    }
}