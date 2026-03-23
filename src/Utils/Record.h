#pragma once

#include <string>
#include <vector>

#include "Game/Difficulty.h"

struct GameRecords {
    int easy;
    int normal;
    int hard;
    
    GameRecords() : easy(0), normal(0), hard(0) {}
    
    explicit GameRecords(const std::vector<int>& records) {
        easy = (records.size() > 0) ? records[0] : 0;
        normal = (records.size() > 1) ? records[1] : 0;
        hard = (records.size() > 2) ? records[2] : 0;
    }
    
    std::vector<int> toVector() const {
        return {easy, normal, hard};
    }
    
    // 获取指定难度的记录
    int get(Difficulty diff) const {
        switch(diff) {
            case Difficulty::EASY: return easy;
            case Difficulty::NORMAL: return normal;
            case Difficulty::HARD: return hard;
            default: return 0;
        }
    }
    
    // 增加指定难度的记录
    void increment(Difficulty diff) {
        switch(diff) {
            case Difficulty::EASY: easy++; break;
            case Difficulty::NORMAL: normal++; break;
            case Difficulty::HARD: hard++; break;
        }
    }
};

class Record {
public:
    static bool load(const std::string& filename, std::vector<int>& outRecords);
    static bool save(const std::string& filename, const std::vector<int>& records);
    
    static bool load(const std::string& filename, GameRecords& outRecords);
    static bool save(const std::string& filename, const GameRecords& records);
    
    static constexpr const char* DEFAULT_FILENAME = "records.txt";

private:
    Record() = delete;
};