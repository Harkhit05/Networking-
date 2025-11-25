#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include "httpserver.h"

struct Server server_constructor(int domain, int port, int service,
                                  int backlog, int protocol,
                                  unsigned long interface,
                                  void (*launch_func)(struct Server *server)) {
    struct Server server;

    server.domain = domain;
    server.port = port;
    server.service = service;
    server.backlog = backlog;
    server.protocol = protocol;
    server.interface = interface;
    server.launch = launch_func;

    server.address.sin_family = domain;
    server.address.sin_port = htons(port);
    server.address.sin_addr.s_addr = htonl(interface);

    server.socket = socket(domain, service, protocol);
    if (server.socket < 0) {
        perror("Failed to create socket...");
        exit(EXIT_FAILURE);
    }

    // Allow port reuse after restart
    int opt = 1;
    if (setsockopt(server.socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt(SO_REUSEADDR) failed...");
        exit(EXIT_FAILURE);
    }

    if (bind(server.socket, (struct sockaddr *)&server.address, sizeof(server.address)) < 0) {
        perror("Failed to bind socket...");
        exit(EXIT_FAILURE);
    }

    if (listen(server.socket, server.backlog) < 0) {
        perror("Failed to listen on socket...");
        exit(EXIT_FAILURE);
    }

    return server;
}

void launch(struct Server *server) {
    char buffer[BUFFER_SIZE];

    while (1) {
        printf("===== WAITING FOR CONNECTION =====\n");
        int addrlen = sizeof(server->address);
        int new_socket = accept(server->socket, (struct sockaddr *)&server->address, (socklen_t *)&addrlen);

        if (new_socket < 0) {
            perror("Accept failed");
            continue;
        }

        ssize_t bytesRead = read(new_socket, buffer, BUFFER_SIZE - 1);
        if (bytesRead >= 0) {
            buffer[bytesRead] = '\0';
            puts(buffer);
        } else {
            perror("Error reading from socket");
        }

        char *response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html; charset=UTF-8\r\n\r\n"
            "<!DOCTYPE html>\r\n"
            "<html lang=\"en\">\r\n"
            "<head>\r\n"
            "  <meta charset=\"UTF-8\">\r\n"
            "  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\r\n"
            "  <title>HTTP Server</title>\r\n"
            "  <style>\r\n"
            "    body {\r\n"
            "      font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;\r\n"
            "      background: linear-gradient(to right, #1e3c72, #2a5298);\r\n"
            "      color: white;\r\n"
            "      display: flex;\r\n"
            "      flex-direction: column;\r\n"
            "      align-items: center;\r\n"
            "      justify-content: center;\r\n"
            "      height: 100vh;\r\n"
            "      margin: 0;\r\n"
            "    }\r\n"
            "    h1 {\r\n"
            "      font-size: 3em;\r\n"
            "      margin-bottom: 10px;\r\n"
            "    }\r\n"
            "    p {\r\n"
            "      font-size: 1.2em;\r\n"
            "      color: #dcdcdc;\r\n"
            "    }\r\n"
            "    code {\r\n"
            "      background-color: rgba(255, 255, 255, 0.1);\r\n"
            "      padding: 4px 8px;\r\n"
            "      border-radius: 4px;\r\n"
            "      font-size: 0.95em;\r\n"
            "    }\r\n"
            "  </style>\r\n"
            "</head>\r\n"
            "<body>\r\n"
            "  <h1>Hello, Browser! 👋</h1>\r\n"
            "  <p>This page is served by a <code>no-stack</code> HTTP server written in plain C using raw sockets.</p>\r\n"
            "  <p>Yes, just <code>socket()</code> and some knowledge in networking. 💪</p>\r\n"
            "</body>\r\n"
            "</html>\r\n";

        write(new_socket, response, strlen(response));
        close(new_socket);
    }
}
