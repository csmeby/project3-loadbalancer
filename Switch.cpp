#include "Switch.h"

Switch::Switch(LoadBalancer* pLB, LoadBalancer* sLB) 
    : processingLB(pLB), streamingLB(sLB) {}

void Switch::route(Request* r) {
    if (r->job_type == 'P') {
        processingLB->addRequest(r);
    } else {
        streamingLB->addRequest(r);
    }
}

void Switch::tick() {
    processingLB->tick();
    streamingLB->tick();
}
