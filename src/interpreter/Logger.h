#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <mutex>
#include <chrono>
#include <iomanip>
#include <sstream>

enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR
};

class FileLogger {
public:
    FileLogger(const std::string& filename, LogLevel level = LogLevel::INFO);
    ~FileLogger();

    void log(LogLevel level, const std::string& message);
    bool shouldLog(LogLevel level) const;

private:
    std::string filename;
    LogLevel level;
    mutable std::mutex logMutex;
    std::ofstream fileStream;

    std::string getCurrentTimestamp() const;
    std::string logLevelToString(LogLevel level) const;
};

#endif // LOGGER_H
