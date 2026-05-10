// Socket creation, bind, accept, connect

#include "neth.h"
#include <stdio.h>

#include "neth.h"

#ifdef _WIN32

int set_nonblocking(socket_t fd) {

    u_long mode = 1;

    return ioctlsocket(fd, FIONBIO, &mode);
}

#else

#include <fcntl.h>

int set_nonblocking(socket_t fd) {

    int flags = fcntl(fd, F_GETFL, 0);

    if (flags < 0)
        return -1;

    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

#endif


int bind_socket(socket_t sock, int port) {
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        fprintf(stderr, "Bind failed, error code: %d\n", SOCKET_ERROR_CODE);
        return -1;
    }
    return 0;
}

socket_t accept_client(socket_t server_sock, struct sockaddr_in *client_addr) {
    socklen_t client_len = sizeof(*client_addr);
    socket_t client_fd = accept(server_sock, (struct sockaddr *)client_addr, &client_len);
    if (client_fd < 0) {
        perror("Accept failed");
    }
    return client_fd;
}

int connect_to_server(socket_t sock, const char *ip, int port) {
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    // Convert IP address to binary form
#ifdef _WIN32
    server_addr.sin_addr.s_addr = inet_addr(ip);
    if (server_addr.sin_addr.s_addr == INADDR_NONE) {
        fprintf(stderr, "Invalid address: %s\n", ip);
        return -1;
    }
#else
    if (inet_pton(AF_INET, ip, &server_addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address: %s\n", ip);
        return -1;
    }
#endif

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        fprintf(stderr, "Connection failed, error code: %d\n", SOCKET_ERROR_CODE);
        return -1;
    }
    return 0;
}
