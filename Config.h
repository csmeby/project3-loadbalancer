#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <vector>

/**
 * @brief Handles loading and storing simulation configuration.
 */
class Config {
public:
    int initial_servers;
    int max_cycles;
    int min_queue_factor;
    int max_queue_factor;
    int cooldown;
    int min_processing_time;
    int max_processing_time;
    double request_probability;
    std::vector<std::string> blocked_ranges;

    /**
     * @brief Loads configuration from a file.
     * @param filename Path to the configuration file.
     * @return true if successful, false otherwise.
     */
    bool load(const std::string& filename);
};

#endif // CONFIG_H
