#pragma once

#include "Core/HexMath.h"

class Camera {
public:
    Camera(int viewportWidth, int viewportHeight);
    
    // 视角控制
    void pan(int deltaX, int deltaY);
    void reset();
    
    // 坐标转换（世界坐标系 → 屏幕坐标系）
    HexMath::ScreenTransform getTransform() const;
    
    // 屏幕坐标 → 世界坐标（用于点击检测反向查询）
    HexMath::Coord screenToWorld(int screenX, int screenY) const;
    
    // 获取/设置
    int getOffsetX() const { return m_offsetX; }
    int getOffsetY() const { return m_offsetY; }
    void setOffset(int x, int y) { m_offsetX = x; m_offsetY = y; }
    
    // 视口信息
    int getViewportWidth() const { return m_viewportWidth; }
    int getViewportHeight() const { return m_viewportHeight; }

private:
    int m_viewportWidth;
    int m_viewportHeight;
    int m_offsetX;
    int m_offsetY;
};