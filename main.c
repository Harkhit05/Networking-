#include "httpserver.h"
#include <netinet/in.h>

int main() {
    struct Server server = server_constructor(
        AF_INET,
        8080,
        SOCK_STREAM,
        10,
       0,
        INADDR_ANY,
        launch
    );

    server.launch(&server);
    return 0;
}
