#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <iostream>

/**
 * @brief Handles color-coded terminal output and logging to a file.
 */
class Logger {
public:
    enum LogLevel {
        INFO,
        SUCCESS,
        WARNING,
        ERROR,
        SECURE
    };

    /**
     * @brief Constructor for Logger.
     * @param logFile Path to the log file.
     */
    Logger(const std::string& logFile);

    /**
     * @brief Log a message with a specific level.
     * @param level The log level.
     * @param message The message to log.
     */
    void log(LogLevel level, const std::string& message);

    /**
     * @brief Destructor for Logger.
     */
    ~Logger();

private:
    std::ofstream out;
    
    const std::string RESET = "\033[0m";
    const std::string GREEN = "\033[32m";
    const std::string RED = "\033[31m";
    const std::string YELLOW = "\033[33m";
    const std::string BLUE = "\033[34m";
    const std::string CYAN = "\033[36m";
    const std::string BOLD = "\033[1m";
};

#endif // LOGGER_H
