#ifndef HTTPSERVER_H
#define HTTPSERVER_H

#include <netinet/in.h>

#define BUFFER_SIZE 30000

struct Server {
    int domain;
    int service;
    int protocol;
    int port;
    int backlog;
    unsigned long interface;
    struct sockaddr_in address;
    int socket;
    void (*launch)(struct Server *server);
};

// Constructor prototype
struct Server server_constructor(int domain, int port, int service,
                                 int backlog, int protocol,
                                 unsigned long interface,
                                 void (*launch_func)(struct Server *server));

// Launch function prototype
void launch(struct Server *server);

#endif
