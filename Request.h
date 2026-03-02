#ifndef REQUEST_H
#define REQUEST_H

#include <string>

/**
 * @brief Represents a single web request in the simulation.
 */
struct Request {
    std::string ip_in;      ///< Requester IP address
    std::string ip_out;     ///< Destination IP address
    int time_remaining;     ///< Time required to process the request (in clock cycles)
    char job_type;          ///< Type of job: 'P' for Processing, 'S' for Streaming

    /**
     * @brief Constructor for Request.
     */
    Request(std::string in, std::string out, int time, char type)
        : ip_in(in), ip_out(out), time_remaining(time), job_type(type) {}
};

#endif // REQUEST_H
