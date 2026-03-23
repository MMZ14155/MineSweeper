#pragma once

#include <SDL3/SDL.h>

class Graphics {
public:
    // 通用绘制方法
    static void drawHexagon(SDL_Renderer* renderer, int centerX, int centerY, int radius, SDL_Color color);

    // 主页绘制方法
    static void drawLockSymbol(SDL_Renderer* renderer, int centerX, int centerY);

    // 关卡绘制方法
    static void drawRightTriangle(SDL_Renderer* renderer, int centerX, int centerY, int size, SDL_Color color);
    static void drawUpwardTriangle(SDL_Renderer* renderer, int centerX, int centerY, int size, SDL_Color color);
    static void drawCircle(SDL_Renderer* renderer, int x, int y, int radius);
    static void drawRomanNumeral(SDL_Renderer* renderer, int centerX, int centerY, int number);
    static void drawHintIcon(SDL_Renderer* renderer, int windowWidth, int windowHeight);
    static void drawVictoryIcon(SDL_Renderer* renderer, int windowWidth, int windowHeight);
    static void drawDefeatIcon(SDL_Renderer* renderer, int windowWidth, int windowHeight);
};