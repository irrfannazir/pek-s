// Main server entrypoint

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "neth.h"
#include "config.h"


int send_message(socket_t sock, const char *msg);
int receive_message(socket_t sock, char *buffer, size_t buf_size);

int bind_socket(socket_t sock, int port);
socket_t accept_client(socket_t server_sock, struct sockaddr_in *client_addr);


int set_reuseaddr(socket_t sock);
int start_listening(socket_t sock, int backlog);
void handle_client(socket_t client_sock, struct sockaddr_in *client_addr);


//for faster restart after crash
int set_reuseaddr(socket_t sock) {
    int opt = 1;
#ifdef _WIN32
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt)) < 0) {
#else
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
#endif
        perror("setsockopt(SO_REUSEADDR) failed");
        return -1;
    }
    return 0;
}

int start_listening(socket_t sock, int backlog) {
    if (listen(sock, backlog) < 0) {
        perror("Listen failed");
        return -1;
    }
    return 0;
}

void handle_client(socket_t client_sock, struct sockaddr_in *client_addr) {
    char buffer[BUFFER_SIZE];

    printf("Client connected: %s:%d\n",
           inet_ntoa(client_addr->sin_addr),
           ntohs(client_addr->sin_port));

    while (1) {
        /* Receive message from client */
        int bytes = receive_message(client_sock, buffer, BUFFER_SIZE);
        if (bytes <= 0) {
            printf("Client disconnected\n");
            break;
        }

        printf("Received: %s\n", buffer);

        /* Send acknowledgment */
        const char *response = "Message received by server";
        if (send_message(client_sock, response) != 0) {
            printf("Failed to send response, closing connection\n");
            break;
        }
    }
}

int main(void) {
    // initialize
    if (network_init()) {
        fprintf(stderr, "Failed to initialize networking\n");
        return 1;
    }

    socket_t server_fd = create_socket();
    if (server_fd < 0) {
        network_cleanup();
        return 1;
    }

    // allow address reuse to avoid "Address already in use" errors
    if (set_reuseaddr(server_fd) != 0) {
        close_socket(server_fd);
        network_cleanup();
        return 1;
    }

    if (bind_socket(server_fd, PORT) != 0) {
        close_socket(server_fd);
        network_cleanup();
        return 1;
    }

    if (start_listening(server_fd, 5) != 0) {
        close_socket(server_fd);
        network_cleanup();
        return 1;
    }

    printf("Server listening on port %d...\n", PORT);

    // Main loop
    while (1) {
        struct sockaddr_in client_addr;
        socket_t client_fd = accept_client(server_fd, &client_addr);
        if (client_fd < 0) {
            continue;   // Accept failed, but server keeps running
        }

        handle_client(client_fd, &client_addr);

        close_socket(client_fd);
    }

    /* This point is never reached design,
       but we keep it only for cleanup purpose */
    close_socket(server_fd);
    network_cleanup();
    return 0;
}

