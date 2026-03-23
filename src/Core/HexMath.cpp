#include "HexMath.h"

// ScreenTransform 成员函数实现
std::pair<int, int> HexMath::ScreenTransform::worldToScreen(const Coord& hex) const {
    return worldToScreen(hex.x, hex.y);
}

std::pair<int, int> HexMath::ScreenTransform::worldToScreen(int x, int y) const {
    int centerX = windowWidth / 2;
    int centerY = windowHeight / 2;
    
    int screenX = centerX + static_cast<int>(x * HexMath::Layout::width()) + offsetX;
    int screenY = centerY + static_cast<int>(y * HexMath::Layout::height()) + offsetY;
    
    return {screenX, screenY};
}

// Geometry 静态成员函数实现
bool HexMath::Geometry::pointInHexagon(int centerX, int centerY, int radius, int pointX, int pointY) {
    double dist = distance(centerX, centerY, pointX, pointY);
    return dist <= radius;
}

double HexMath::Geometry::distance(int x1, int y1, int x2, int y2) {
    return std::sqrt(std::pow(x2 - x1, 2) + std::pow(y2 - y1, 2));
}