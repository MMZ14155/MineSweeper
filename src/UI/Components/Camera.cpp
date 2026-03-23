#include <cmath>

#include "Camera.h"

Camera::Camera(int viewportWidth, int viewportHeight)
    : m_viewportWidth(viewportWidth), m_viewportHeight(viewportHeight)
    , m_offsetX(0), m_offsetY(0) {}

void Camera::pan(int deltaX, int deltaY) {
    m_offsetX += deltaX;
    m_offsetY += deltaY;
}

void Camera::reset() {
    m_offsetX = 0;
    m_offsetY = 0;
}

HexMath::ScreenTransform Camera::getTransform() const {
    return {
        m_viewportWidth,
        m_viewportHeight,
        m_offsetX,
        m_offsetY
    };
}

HexMath::Coord Camera::screenToWorld(int screenX, int screenY) const {
    // 屏幕坐标逆向转换至轴向坐标
    int centerX = m_viewportWidth / 2 + m_offsetX;
    int centerY = m_viewportHeight / 2 + m_offsetY;
    
    int relX = screenX - centerX;
    int relY = screenY - centerY;
    
    // 简化的逆向转换
    float worldX = static_cast<float>(relX) / HexMath::Layout::width();
    float worldY = static_cast<float>(relY) / HexMath::Layout::height();
    
    // 四舍五入到最近的整数坐标
    return HexMath::Coord(static_cast<int>(std::round(worldX)), static_cast<int>(std::round(worldY)));
}