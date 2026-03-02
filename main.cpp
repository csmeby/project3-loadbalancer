#include <iostream>
#include <string>
#include <ctime>
#include "Config.h"
#include "LoadBalancer.h"
#include "Switch.h"
#include "Logger.h"

int main() {
    srand(time(0));

    Config config;
    if (!config.load("config.txt")) {
        std::cerr << "fall back to default config" << std::endl;
        config.initial_servers = 10;
        config.max_cycles = 10000;
        config.min_queue_factor = 50;
        config.max_queue_factor = 80;
        config.cooldown = 100;
        config.min_processing_time = 5;
        config.max_processing_time = 50;
        config.request_probability = 0.35;
        config.blocked_ranges.push_back("192.168");
    }

    int user_servers;
    int user_time;
    std::cout << "------------------------------------------" << std::endl;
    std::cout << "   CJS Technology Load Balancer Simulation" << std::endl;
    std::cout << "------------------------------------------" << std::endl;
    std::cout << "Enter number of initial servers (default " << config.initial_servers << "): ";
    if (!(std::cin >> user_servers)) user_servers = config.initial_servers;
    
    std::cout << "Enter simulation time in clock cycles (default " << config.max_cycles << "): ";
    if (!(std::cin >> user_time)) user_time = config.max_cycles;

    config.initial_servers = user_servers;
    config.max_cycles = user_time;

    // init log
    Logger logger("simulation.log");
    logger.log(Logger::INFO, "Starting Load Balancer Simulation.");
    logger.log(Logger::INFO, "Initial Servers: " + std::to_string(config.initial_servers));
    logger.log(Logger::INFO, "Simulation Time: " + std::to_string(config.max_cycles));

    // bonus switch
    LoadBalancer processingLB(config, &logger, "Processing");
    LoadBalancer streamingLB(config, &logger, "Streaming");
    Switch router(&processingLB, &streamingLB);

    logger.log(Logger::INFO, "System started. Routing jobs by type (P/S).");

    for (int clock = 0; clock < config.max_cycles; ++clock) {
        router.tick();
    }

    logger.log(Logger::SUCCESS, "Simulation completed successfully.");
    logger.log(Logger::INFO, "Final Processing Queue Size: " + std::to_string(processingLB.getQueueSize()));
    logger.log(Logger::INFO, "Final Streaming Queue Size: " + std::to_string(streamingLB.getQueueSize()));
    logger.log(Logger::INFO, "Check 'simulation.log' for full details.");

    return 0;
}
