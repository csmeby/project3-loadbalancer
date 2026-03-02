#ifndef SWITCH_H
#define SWITCH_H

#include "LoadBalancer.h"

/**
 * @brief Routes requests to different load balancers based on job type.
 */
class Switch {
private:
    LoadBalancer* processingLB;
    LoadBalancer* streamingLB;

public:
    /**
     * @brief Constructor for Switch.
     * @param pLB Pointer to the Processing Load Balancer.
     * @param sLB Pointer to the Streaming Load Balancer.
     */
    Switch(LoadBalancer* pLB, LoadBalancer* sLB);

    /**
     * @brief Routes a request to the appropriate Load Balancer.
     * @param r Pointer to the Request to route.
     */
    void route(Request* r);

    /**
     * @brief Ticks both load balancers.
     */
    void tick();
};

#endif // SWITCH_H
