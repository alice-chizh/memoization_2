#include "Logger.h"
#include <iostream>
#include <iomanip>

FileLogger::FileLogger(const std::string& filename, LogLevel level)
        : filename(filename), level(level) {
    fileStream.open(filename, std::ios::app);
    if (!fileStream.is_open()) {
        std::cerr << "Failed to open log file: " << filename << std::endl;
    }
}

FileLogger::~FileLogger() {
    if (fileStream.is_open()) {
        fileStream.close();
    }
}

void FileLogger::log(LogLevel level, const std::string& message) {
    if (!shouldLog(level)) {
        return;
    }

    std::lock_guard<std::mutex> lock(logMutex);

    if (fileStream.is_open()) {
        fileStream << "[" << getCurrentTimestamp() << "] ["
                   << logLevelToString(level) << "] " << message << std::endl;
        fileStream.flush();
    } else {
        std::cerr << "Log file is not open" << std::endl;
    }
}

bool FileLogger::shouldLog(LogLevel level) const {
    return static_cast<int>(level) >= static_cast<int>(this->level);
}

std::string FileLogger::getCurrentTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) % 1000;

    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    ss << '.' << std::setfill('0') << std::setw(3) << ms.count();

    return ss.str();
}

std::string FileLogger::logLevelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}
