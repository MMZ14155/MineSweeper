#include "Logger.h"

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

void Logger::setLevel(LogLevel level) {
    currentLevel_ = level;
}

void Logger::debug(const std::string& msg) {
    log(LogLevel::Debug, msg);
}

void Logger::info(const std::string& msg) {
    log(LogLevel::Info, msg);
}

void Logger::warning(const std::string& msg) {
    log(LogLevel::Warning, msg);
}

void Logger::error(const std::string& msg) {
    log(LogLevel::Error, msg);
}

void Logger::flush(LogLevel level) {
    log(level, buffer_.str());
    buffer_.str("");
    buffer_.clear();
}

void Logger::log(LogLevel level, const std::string& msg) {
    if (level < currentLevel_) return;
    
    std::cout << "[" << levelToString(level) << "] " << msg << std::endl;
}

const char* Logger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::Debug: return "DEBUG";
        case LogLevel::Info: return "INFO";
        case LogLevel::Warning: return "WARN";
        case LogLevel::Error: return "ERROR";
        default: return "UNKNOWN";
    }
}