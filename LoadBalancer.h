#ifndef LOADBALANCER_H
#define LOADBALANCER_H

#include <vector>
#include <queue>
#include "WebServer.h"
#include "Config.h"
#include "Logger.h"

/**
 * @brief Manages a pool of web servers and a request queue.
 */
class LoadBalancer {
private:
    std::vector<WebServer*> servers;    ///< Pool of active web servers
    std::queue<Request*> requestQueue;  ///< Queue of pending requests
    Config config;                      ///< Configuration parameters
    Logger* logger;                     ///< Logger for events
    int clock;                          ///< Current simulation clock cycle
    int last_scale_time;                ///< Last time a scaling event occurred
    std::string name;                   ///< Name identifier for the load balancer

    /**
     * @brief Generates a random IP address.
     * @return A string representing an IP address.
     */
    std::string generateRandomIP();

    /**
     * @brief Creates a new random request.
     * @return Pointer to the new Request.
     */
    Request* createRandomRequest();

    /**
     * @brief Checks if an IP is blocked by the firewall.
     * @param ip The IP address to check.
     * @return true if blocked, false otherwise.
     */
    bool isIPBlocked(const std::string& ip);

public:
    /**
     * @brief Constructor for LoadBalancer.
     * @param cfg Configuration object.
     * @param log Pointer to the Logger instance.
     * @param lbName Name of this load balancer.
     */
    LoadBalancer(const Config& cfg, Logger* log, const std::string& lbName = "MainLB");

    /**
     * @brief Destructor for LoadBalancer.
     */
    ~LoadBalancer();

    /**
     * @brief Adds a new request to the queue.
     * @param r Pointer to the request to add.
     */
    void addRequest(Request* r);

    /**
     * @brief Runs the simulation logic for one clock cycle.
     */
    void tick();

    /**
     * @brief Performs dynamic scaling based on queue size and server count.
     */
    void balanceLoad();

    /**
     * @brief Dispatches requests from the queue to available servers.
     */
    void dispatchRequests();

    /**
     * @brief Gets the current size of the request queue.
     * @return Queue size.
     */
    int getQueueSize() const;

    /**
     * @brief Gets the number of active servers.
     * @return Server count.
     */
    int getServerCount() const;

    /**
     * @brief Gets the current clock cycle.
     * @return Clock cycle.
     */
    int getClock() const;
};

#endif // LOADBALANCER_H
