#include "LoadBalancer.h"
#include <random>
#include <sstream>

LoadBalancer::LoadBalancer(const Config& cfg, Logger* log, const std::string& lbName)
    : config(cfg), logger(log), clock(0), last_scale_time(0), name(lbName) {
    
    // servers init
    for (int i = 0; i < config.initial_servers; ++i) {
        servers.push_back(new WebServer(i));
    }

    // prefill queue
    int initial_requests = config.initial_servers * 100;
    for (int i = 0; i < initial_requests; ++i) {
        Request* r = createRandomRequest();
        if (r) requestQueue.push(r);
    }
    
    logger->log(Logger::INFO, name + ": Initialized with " + std::to_string(servers.size()) + 
                " servers and " + std::to_string(requestQueue.size()) + " requests.");
}

LoadBalancer::~LoadBalancer() {
    for (auto s : servers) delete s;
    while (!requestQueue.empty()) {
        delete requestQueue.front();
        requestQueue.pop();
    }
}

std::string LoadBalancer::generateRandomIP() {
    return std::to_string(rand() % 256) + "." + 
           std::to_string(rand() % 256) + "." + 
           std::to_string(rand() % 256) + "." + 
           std::to_string(rand() % 256);
}

bool LoadBalancer::isIPBlocked(const std::string& ip) {
    for (const auto& range : config.blocked_ranges) {
        if (ip.find(range) == 0) return true;
    }
    return false;
}

Request* LoadBalancer::createRandomRequest() {
    std::string ip_in = generateRandomIP();
    while (isIPBlocked(ip_in)) {
        logger->log(Logger::SECURE, name + ": Blocked incoming request from " + ip_in);
        ip_in = generateRandomIP();
    }
    
    std::string ip_out = generateRandomIP();
    int time = (rand() % (config.max_processing_time - config.min_processing_time + 1)) + config.min_processing_time;
    char type = (rand() % 2 == 0) ? 'P' : 'S';
    
    return new Request(ip_in, ip_out, time, type);
}

void LoadBalancer::addRequest(Request* r) {
    if (r) requestQueue.push(r);
}

void LoadBalancer::dispatchRequests() {
    for (auto s : servers) {
        if (!s->isBusy() && !requestQueue.empty()) {
            s->assign(requestQueue.front());
            requestQueue.pop();
        }
    }
}

void LoadBalancer::balanceLoad() {
    if (clock - last_scale_time < config.cooldown) return;

    int current_servers = servers.size();
    int current_queue = requestQueue.size();

    // if queue size > 80 * servers scale up
    if (current_queue > config.max_queue_factor * current_servers) {
        int new_id = servers.empty() ? 0 : servers.back()->getId() + 1;
        servers.push_back(new WebServer(new_id));
        last_scale_time = clock;
        logger->log(Logger::SUCCESS, name + ": Scaled UP to " + std::to_string(servers.size()) + " servers [Clock: " + std::to_string(clock) + "]");
    }
    // if queue size < 50 * servers scale down
    else if (current_queue < config.min_queue_factor * current_servers && current_servers > 1) {
        WebServer* s = servers.back();
        if (s->isBusy()) {
            requestQueue.push(s->release());
        }
        delete s;
        servers.pop_back();
        last_scale_time = clock;
        logger->log(Logger::WARNING, name + ": Scaled DOWN to " + std::to_string(servers.size()) + " servers [Clock: " + std::to_string(clock) + "]");
    }
}

void LoadBalancer::tick() {
    clock++;

    // add new random requests
    double chance = (double)rand() / RAND_MAX;
    if (chance < config.request_probability) {
        Request* r = createRandomRequest();
        if (r) {
            requestQueue.push(r);
        }
    }

    dispatchRequests();

    for (auto s : servers) {
        s->process();
        if (s->isFinished()) {
            Request* r = s->release();
            delete r;
        }
    }

    balanceLoad();

    if (clock % 1000 == 0) {
        logger->log(Logger::INFO, name + " Status: Clock=" + std::to_string(clock) + 
                    ", Queue=" + std::to_string(requestQueue.size()) + 
                    ", Servers=" + std::to_string(servers.size()));
    }
}

int LoadBalancer::getQueueSize() const { return requestQueue.size(); }
int LoadBalancer::getServerCount() const { return servers.size(); }
int LoadBalancer::getClock() const { return clock; }
