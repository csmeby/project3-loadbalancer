#ifndef WEBSERVER_H
#define WEBSERVER_H

#include "Request.h"

/**
 * @brief Represents a web server that processes requests.
 */
class WebServer {
private:
    int id;                 ///< Unique ID of the server
    bool busy;              ///< Whether the server is currently processing a request
    Request* current;       ///< Pointer to the current request being processed

public:
    /**
     * @brief Constructor for WebServer.
     * @param id Unique ID for the server.
     */
    WebServer(int id);

    /**
     * @brief Destructor for WebServer.
     */
    ~WebServer();

    /**
     * @brief Check if the server is busy.
     * @return true if busy, false otherwise.
     */
    bool isBusy() const;

    /**
     * @brief Assign a request to the server.
     * @param r Pointer to the request to assign.
     */
    void assign(Request* r);

    /**
     * @brief Process the current request for one clock cycle.
     */
    void process();

    /**
     * @brief Check if the current request is finished.
     * @return true if finished, false otherwise.
     */
    bool isFinished() const;

    /**
     * @brief Release the completed request from the server.
     * @return Pointer to the completed request.
     */
    Request* release();

    /**
     * @brief Get the server's ID.
     * @return The server's ID.
     */
    int getId() const;
};

#endif // WEBSERVER_H
