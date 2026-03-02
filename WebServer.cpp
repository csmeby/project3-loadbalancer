#include "WebServer.h"
#include <iostream>

WebServer::WebServer(int id) : id(id), busy(false), current(nullptr) {}

WebServer::~WebServer() {
    if (current) delete current;
}

bool WebServer::isBusy() const {
    return busy;
}

void WebServer::assign(Request* r) {
    current = r;
    busy = true;
}

void WebServer::process() {
    if (busy && current) {
        current->time_remaining--;
        if (current->time_remaining <= 0) {
            busy = false;
        }
    }
}

bool WebServer::isFinished() const {
    return (!busy && current != nullptr);
}

Request* WebServer::release() {
    Request* temp = current;
    current = nullptr;
    return temp;
}

int WebServer::getId() const {
    return id;
}
