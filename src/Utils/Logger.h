#pragma once

#include <iostream>
#include <sstream>
#include <string>

enum class LogLevel {
    Debug,
    Info,
    Warning,
    Error
};

class Logger {
public:
    static Logger& getInstance();
    
    void setLevel(LogLevel level);
    
    // 日志输出接口
    void debug(const std::string& msg);
    void info(const std::string& msg);
    void warning(const std::string& msg);
    void error(const std::string& msg);
    
    // 流式接口（支持 << 操作符）
    template<typename T>
    Logger& operator<<(const T& value) {
        buffer_ << value;
        return *this;
    }
    
    // 刷新并输出
    void flush(LogLevel level = LogLevel::Info);

private:
    Logger() : currentLevel_(LogLevel::Debug) {}
    std::ostringstream buffer_;
    LogLevel currentLevel_;
    
    void log(LogLevel level, const std::string& msg);
    const char* levelToString(LogLevel level);
};

// 日志输出宏定义
#define LOG_DEBUG(msg) Logger::getInstance().debug(msg)
#define LOG_INFO(msg) Logger::getInstance().info(msg)
#define LOG_WARN(msg) Logger::getInstance().warning(msg)
#define LOG_ERROR(msg) Logger::getInstance().error(msg)

#define LOG_STREAM(level) Utils::Logger::getInstance() << 