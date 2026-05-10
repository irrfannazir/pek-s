// Protocol parser types & state machine

#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>
#include <stddef.h>

#define MAX_MESSAGE_SIZE 4096

typedef struct {
    uint32_t length;
    uint16_t type;
} message_header_t;

typedef enum {
    PARSER_STATE_HEADER,
    PARSER_STATE_PAYLOAD
} parser_state_t;

typedef struct {

    parser_state_t state;

    message_header_t header;

    size_t bytes_read;

    char payload[MAX_MESSAGE_SIZE + 1];

} parser_t;

void parser_init(parser_t *p);

int parser_feed(
    parser_t *p,
    const char *data,
    size_t len,
    size_t *consumed
);

#endif