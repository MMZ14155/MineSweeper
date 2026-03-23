#include <cmath>
#include <vector>

#include "Graphics.h"

void Graphics::drawHexagon(SDL_Renderer* renderer, int centerX, int centerY, int radius, SDL_Color color) {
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

void Graphics::drawLockSymbol(SDL_Renderer* renderer, int centerX, int centerY) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // 设置为红色
    SDL_RenderLine(renderer, centerX - 15, centerY - 15, centerX + 15, centerY + 15);
    SDL_RenderLine(renderer, centerX + 15, centerY - 15, centerX - 15, centerY + 15);
}

void Graphics::drawRightTriangle(SDL_Renderer* renderer, int centerX, int centerY, int size, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    std::vector<SDL_FPoint> vertices;
    vertices.push_back({static_cast<float>(centerX + size), static_cast<float>(centerY)});
    vertices.push_back({static_cast<float>(centerX - size), static_cast<float>(centerY + size)});
    vertices.push_back({static_cast<float>(centerX - size), static_cast<float>(centerY - size)});
    vertices.push_back({static_cast<float>(centerX + size), static_cast<float>(centerY)});

    SDL_RenderLines(renderer, vertices.data(), vertices.size());
}

void Graphics::drawUpwardTriangle(SDL_Renderer* renderer, int centerX, int centerY, int size, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    std::vector<SDL_FPoint> vertices;
    vertices.push_back({static_cast<float>(centerX), static_cast<float>(centerY - size)});
    vertices.push_back({static_cast<float>(centerX - size), static_cast<float>(centerY + size)});
    vertices.push_back({static_cast<float>(centerX + size), static_cast<float>(centerY + size)});
    vertices.push_back({static_cast<float>(centerX), static_cast<float>(centerY - size)});

    SDL_RenderLines(renderer, vertices.data(), vertices.size());
}

void Graphics::drawCircle(SDL_Renderer* renderer, int x, int y, int radius) {
    for (int angle = 0; angle < 360; angle++) {
        float radians = angle * M_PI / 180;
        int dx = static_cast<int>(radius * cos(radians));
        int dy = static_cast<int>(radius * sin(radians));
        SDL_RenderLine(renderer, x, y, x + dx, y + dy);
    }
}

void Graphics::drawRomanNumeral(SDL_Renderer* renderer, int centerX, int centerY, int number) {
    SDL_SetRenderDrawColor(renderer, 39, 129, 189, 255); // 设置为亮蓝色

    switch (number) {
        case 0:
            // 绘制 '×' 表示 0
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
        case 7:
            // 绘制 'VII' 表示 7
            SDL_RenderLine(renderer, centerX - 15, centerY - 10, centerX - 5, centerY + 10);
            SDL_RenderLine(renderer, centerX + 5, centerY - 10, centerX - 5, centerY + 10);
            SDL_RenderLine(renderer, centerX + 10, centerY - 10, centerX + 10, centerY + 10);
            SDL_RenderLine(renderer, centerX + 15, centerY - 10, centerX + 15, centerY + 10);
            break;
        case 9:
            // 绘制 'IX' 表示 9
            SDL_RenderLine(renderer, centerX - 7.5, centerY - 10, centerX - 7.5, centerY + 10);
            SDL_RenderLine(renderer, centerX - 2.5, centerY - 10, centerX + 7.5, centerY + 10);
            SDL_RenderLine(renderer, centerX + 7.5, centerY - 10, centerX - 2.5, centerY + 10);
            break;
        default:
            break;
    }
}

void Graphics::drawHintIcon(SDL_Renderer* renderer, int windowWidth, int windowHeight) {
    SDL_Color color = {0, 0, 255, 255}; // 图标颜色
    const int radius = 20; // 半径为20，直径为40
    const int numPoints = 40; // 使用40边形近似圆
    int x = windowWidth - radius - 10; // 距离右边缘10像素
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

void Graphics::drawVictoryIcon(SDL_Renderer* renderer, int windowWidth, int windowHeight) {
    SDL_Color color = {0, 150, 0, 255}; // 绿色
    const int radius = 20; // 半径为20，直径为40
    int x = windowWidth - radius - 10; // 距离右边缘10像素
    int y = radius + 10; // 距离上边缘10像素

    // 绘制绿色对勾
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderLine(renderer, x - 40, y + 10, x - 30, y + 40);
    SDL_RenderLine(renderer, x, y, x - 30, y + 40);
}

void Graphics::drawDefeatIcon(SDL_Renderer* renderer, int windowWidth, int windowHeight) {
    SDL_Color color = {255, 0, 0, 255}; // 红色
    const int radius = 20; // 半径为20，直径为40
    int x = windowWidth - radius - 10; // 距离右边缘10像素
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