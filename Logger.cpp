#include "Logger.h"

Logger::Logger(const std::string& logFile) {
    out.open(logFile, std::ios::out);
}

Logger::~Logger() {
    if (out.is_open()) out.close();
}

void Logger::log(LogLevel level, const std::string& message) {
    std::string color;
    std::string prefix;

    switch (level) {
        case INFO:
            color = CYAN;
            prefix = "[INFO]";
            break;
        case SUCCESS:
            color = GREEN;
            prefix = "[SUCCESS]";
            break;
        case WARNING:
            color = YELLOW;
            prefix = "[WARNING]";
            break;
        case ERROR:
            color = RED;
            prefix = "[ERROR]";
            break;
        case SECURE:
            color = BOLD + RED; 
            prefix = "[FIREWALL]";
            break;
    }

    // Console output with color
    std::cout << color << prefix << " " << message << RESET << std::endl;

    if (out.is_open()) {
        out << prefix << " " << message << std::endl;
    }
}
