#include <fstream>
#include <sstream>

#include "Record.h"
#include "Logger.h"

bool Record::load(const std::string& filename, std::vector<int>& outRecords) {
    // 确保输出容器有3个元素
    if (outRecords.size() < 3) {
        outRecords.resize(3, 0);
    }
    
    std::ifstream file(filename);
    if (!file.is_open()) {
        LOG_ERROR("Failed to open " + filename + " for reading");
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        size_t colonPos = line.find(':');
        if (colonPos == std::string::npos) continue;
        
        std::string difficultyStr = line.substr(0, colonPos);
        std::string countStr = line.substr(colonPos + 1);
        
        try {
            int count = std::stoi(countStr);
            if (difficultyStr == "EASY") {
                outRecords[0] = count;
            } else if (difficultyStr == "NORMAL") {
                outRecords[1] = count;
            } else if (difficultyStr == "HARD") {
                outRecords[2] = count;
            }
        } catch (const std::exception& e) {
            LOG_ERROR(std::string("Error parsing line in ") + filename + ": " + line);
        }
    }
    
    file.close();
    LOG_INFO("Records loaded from " + filename + ": E=" + std::to_string(outRecords[0]) + 
             ", N=" + std::to_string(outRecords[1]) + ", H=" + std::to_string(outRecords[2]));
    return true;
}

bool Record::save(const std::string& filename, const std::vector<int>& records) {
    // 确保有3个元素，不足补0
    int easy = (records.size() > 0) ? records[0] : 0;
    int normal = (records.size() > 1) ? records[1] : 0;
    int hard = (records.size() > 2) ? records[2] : 0;

    std::ofstream file(filename, std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        LOG_ERROR("Failed to open " + filename + " for writing");
        return false;
    }

    file << "EASY:" << easy << "\n";
    file << "NORMAL:" << normal << "\n";
    file << "HARD:" << hard << "\n";

    file.close();
    LOG_INFO("Records saved to " + filename + ": E=" + std::to_string(easy) + 
             ", N=" + std::to_string(normal) + ", H=" + std::to_string(hard));
    return true;
}

bool Record::load(const std::string& filename, GameRecords& outRecords) {
    std::vector<int> temp = outRecords.toVector();
    bool result = load(filename, temp);
    if (result) {
        outRecords = GameRecords(temp);
    }
    return result;
}

bool Record::save(const std::string& filename, const GameRecords& records) {
    return save(filename, records.toVector());
}