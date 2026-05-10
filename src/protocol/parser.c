// State machine for framing & parsing

#include "protocol.h"

#include <string.h>

#ifdef _WIN32
#include <winsock2.h>
#else
#include <arpa/inet.h>
#endif

void parser_init(parser_t *p) {

    memset(p, 0, sizeof(*p));

    p->state = PARSER_STATE_HEADER;
}

int parser_feed(
    parser_t *p,
    const char *data,
    size_t len,
    size_t *consumed
) {
    *consumed = 0;

    while (*consumed < len) {

        if (p->state == PARSER_STATE_HEADER) {

            size_t need =
                sizeof(message_header_t) -
                p->bytes_read;

            size_t avail = len - *consumed;

            size_t copy =
                (need < avail) ? need : avail;

            memcpy(
                ((char *)&p->header) + p->bytes_read,
                data + *consumed,
                copy
            );

            p->bytes_read += copy;
            *consumed += copy;

            if (p->bytes_read ==
                sizeof(message_header_t)) {

                p->header.length =
                    ntohl(p->header.length);

                p->header.type =
                    ntohs(p->header.type);

                if (p->header.length >
                    MAX_MESSAGE_SIZE) {
                    return -1;
                }

                p->bytes_read = 0;

                p->state =
                    PARSER_STATE_PAYLOAD;
            }
        }

        else if (p->state ==
                 PARSER_STATE_PAYLOAD) {

            size_t need =
                p->header.length -
                p->bytes_read;

            size_t avail =
                len - *consumed;

            size_t copy =
                (need < avail) ? need : avail;

            memcpy(
                p->payload + p->bytes_read,
                data + *consumed,
                copy
            );

            p->bytes_read += copy;
            *consumed += copy;

            if (p->bytes_read ==
                p->header.length) {

                p->payload[p->header.length] = '\0';

                return 1;
            }
        }
    }

    return 0;
}