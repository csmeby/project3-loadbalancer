#include "Config.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool Config::load(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open config file: " << filename << std::endl;
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {

        if (line.empty() || line[0] == '#') continue;

        std::stringstream ss(line);
        std::string key, value;
        if (std::getline(ss, key, '=') && std::getline(ss, value)) {
            if (key == "initial_servers") initial_servers = std::stoi(value);
            else if (key == "max_cycles") max_cycles = std::stoi(value);
            else if (key == "min_queue_factor") min_queue_factor = std::stoi(value);
            else if (key == "max_queue_factor") max_queue_factor = std::stoi(value);
            else if (key == "cooldown") cooldown = std::stoi(value);
            else if (key == "min_processing_time") min_processing_time = std::stoi(value);
            else if (key == "max_processing_time") max_processing_time = std::stoi(value);
            else if (key == "request_probability") request_probability = std::stod(value);
            else if (key == "blocked_range") blocked_ranges.push_back(value);
        }
    }
    return true;
}
