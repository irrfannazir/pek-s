// Client entrypoint

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "neth.h"
#include "config.h"


int send_message(socket_t sock, const char *msg);
int receive_message(socket_t sock, char *buffer, size_t buf_size);


int connect_to_server(socket_t sock, const char *ip, int port);



static void run_chat_loop(socket_t sock) {
    char buffer[BUFFER_SIZE];

    while (1) {
        printf("Enter message (type 'exit' to quit): ");
        if (fgets(buffer, BUFFER_SIZE, stdin) == NULL) {
            break;
        }

        buffer[strcspn(buffer, "\n")] = '\0';

        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        // Send the message to the server
        if (send_message(sock, buffer) != 0) {
            break;
        }

        // Wait for the server's response
        int bytes = receive_message(sock, buffer, BUFFER_SIZE);
        if (bytes <= 0) {
            break;   // Connection closed or error
        }

        printf("Server response: %s\n", buffer);
    }
}

int main(void) {
    // initialization
    if (network_init()) {
        fprintf(stderr, "Failed to initialize networking\n");
        return 1;
    }

    // Create a TCP socket
    socket_t client_fd = create_socket();
    if (client_fd < 0) {
        network_cleanup();
        return 1;
    }

    if (connect_to_server(client_fd, SERVER_IP, SERVER_PORT) != 0) {
        close_socket(client_fd);
        network_cleanup();
        return 1;
    }

    printf("Connected to server %s:%d\n", SERVER_IP, SERVER_PORT);

    run_chat_loop(client_fd);

    close_socket(client_fd);
    network_cleanup();
    return 0;
}

