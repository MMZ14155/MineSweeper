#pragma once

#include <cmath>
#include <utility>
#include <vector>

class HexMath {
public:
    // 六边形布局常量
    struct Layout {
        static constexpr float size = 40.0f;
        static constexpr float width() { return size * 1.5f; }
        static constexpr float height() { return size * static_cast<float>(sqrt(3)) / 2.0f; }
    };

    // 轴向坐标结构体
    struct Coord {
        int x;
        int y;
        
        Coord(int x_, int y_) : x(x_), y(y_) {}
        
        bool operator==(const Coord& other) const {
            return x == other.x && y == other.y;
        }
        
        bool operator!=(const Coord& other) const {
            return !(*this == other);
        }
        
        Coord operator+(const Coord& other) const {
            return Coord(x + other.x, y + other.y);
        }
    };

    // 六边形的六个方向（轴向坐标系）
    inline static const std::vector<Coord> Directions = {
        Coord(0, 2),   // 北
        Coord(0, -2),  // 南
        Coord(1, 1),   // 东北
        Coord(-1, -1), // 西南
        Coord(1, -1),  // 东南
        Coord(-1, 1)   // 西北
    };

    // 屏幕坐标转换（含视角偏移）
    struct ScreenTransform {
        int windowWidth;
        int windowHeight;
        int offsetX;
        int offsetY;
        
        std::pair<int, int> worldToScreen(const Coord& hex) const;
        std::pair<int, int> worldToScreen(int x, int y) const;
    };

    // 几何检测
    struct Geometry {
        // 点在六边形内检测（使用外接圆近似，与原代码逻辑一致）
        static bool pointInHexagon(int centerX, int centerY, int radius, int pointX, int pointY);
        
        // 计算两点距离
        static double distance(int x1, int y1, int x2, int y2);
    };
};