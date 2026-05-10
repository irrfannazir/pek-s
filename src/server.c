// Main server entrypoint

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "neth.h"
#include "config.h"
#include "event_loop.h"
#include "protocol.h"


typedef struct {
    socket_t fd;
    parser_t parser;
} conn_t;


int bind_socket(socket_t sock, int port);

socket_t accept_client(socket_t server_sock, struct sockaddr_in *client_addr);

int set_reuseaddr(socket_t sock);
int start_listening(socket_t sock, int backlog);
int receive_data(socket_t sock, char *buffer, size_t size);
int send_message(socket_t sock, const char *msg);


static void on_client_event(ev_loop_t *loop, socket_t fd, uint32_t events, void *userdata);
static void on_accept(ev_loop_t *loop, socket_t fd, uint32_t events, void *userdata);


int set_reuseaddr(socket_t sock) {

    int opt = 1;

#ifdef _WIN32
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt)) < 0)
#else
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
#endif
    {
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

static void close_connection(ev_loop_t *loop, conn_t *conn ) {
    ev_loop_remove(loop, conn->fd);
    close_socket(conn->fd);
    free(conn);
}

static void on_client_event(ev_loop_t *loop, socket_t fd, uint32_t events, void *userdata) {
    (void)fd;
    (void)events;

    conn_t *conn = (conn_t *)userdata;

    char buffer[1024];
    int n = receive_data(conn->fd, buffer, sizeof(buffer));

    if (n < 0) {
        printf("client disconnected\n");
        close_connection(loop, conn);
        return;
    }

    if (n == 0)
        return;

    size_t consumed = 0;

    int result = parser_feed( &conn->parser, buffer, n, &consumed );
    if (result < 0) {
        printf("protocol error\n");
        close_connection(loop, conn);
        return;
    }

    if (result == 1) {
        printf("Message: %s\n", conn->parser.payload);
        send_message(conn->fd, "Message received");
        parser_init(&conn->parser);
    }
}

static void on_accept(ev_loop_t *loop, socket_t fd, uint32_t events, void *userdata) {
    (void)events;
    (void)userdata;

    struct sockaddr_in client_addr;
    socket_t client_fd = accept_client(fd, &client_addr);

    if (client_fd < 0)
        return;

    set_nonblocking(client_fd);

    printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    conn_t *conn = (conn_t *) calloc( 1, sizeof(conn_t) );
    conn->fd = client_fd;

    parser_init(&conn->parser );
    ev_loop_add(loop, client_fd, EV_READ, on_client_event, conn);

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

    ev_loop_t *loop = ev_loop_create();

    if (!loop)
        return 1;

    ev_loop_add(loop, server_fd, EV_READ, on_accept, NULL);
    ev_loop_run(loop);
    ev_loop_destroy(loop);

    close_socket(server_fd);
    network_cleanup();
    return 0;
}

