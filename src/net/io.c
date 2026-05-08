// send_message & receive_message (shared): Sends and Receives framed message


#include "neth.h"

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
#else
    #include <unistd.h>
    #include <arpa/inet.h>
#endif



// #pragma pack(push, 1)
typedef struct {
    uint32_t length;
    uint16_t type;
} message_header_t;
// #pragma pack(pop)


static int send_all(socket_t sock, const void *buf, size_t len) {
    size_t total = 0;
    const char *p = (const char *)buf;

    while (total < len) {

#ifdef _WIN32
        int n = send(sock, p + total, (int)(len - total), 0);
#else
        ssize_t n = send(sock, p + total, len - total, 0);
#endif

        if (n <= 0) {

#ifdef _WIN32
            printf("send failed: %d\n", WSAGetLastError());
#else
            perror("send failed");
#endif

            return -1;
        }

        total += (size_t)n;
    }

    return (int)total;
}


static int recv_all(socket_t sock, void *buf, size_t len) {
    size_t total = 0;
    char *p = (char *)buf;

    while (total < len) {

#ifdef _WIN32
        int n = recv(sock, p + total, (int)(len - total), 0);
#else
        ssize_t n = recv(sock, p + total, len - total, 0);
#endif

        if (n == 0) {
            printf("Peer disconnected\n");
            return 0;
        }

        if (n < 0) {

#ifdef _WIN32
            printf("recv failed: %d\n", WSAGetLastError());
#else
            perror("recv failed");
#endif

            return -1;
        }

        total += (size_t)n;
    }

    return (int)total;
}

int send_message(socket_t sock, const char *msg) {

    if (!msg)
        return -1;

    uint32_t len = (uint32_t)strlen(msg);

    message_header_t hdr;

    hdr.length = htonl(len);
    hdr.type   = htons(1);

    if (send_all(sock, &hdr, sizeof(hdr)) < 0)
        return -1;

    if (send_all(sock, msg, len) < 0)
        return -1;

    return 0;
}


int receive_message(socket_t sock, char *buffer, size_t buf_size) {

    if (!buffer || buf_size == 0)
        return -1;

    message_header_t hdr;

    int r = recv_all(sock, &hdr, sizeof(hdr));

    if (r <= 0)
        return r;

    // Convert network byte order
    uint32_t payload_len = ntohl(hdr.length);
    uint16_t type        = ntohs(hdr.type);

    
    // (void)type; /* suppress unused warning */
    

    if (payload_len >= buf_size) {
        fprintf(stderr, "Message too large\n");
        return -1;
    }
    r = recv_all(sock, buffer, payload_len);

    if (r <= 0) return r;
    
    buffer[payload_len] = '\0';


    return (int)payload_len;
}