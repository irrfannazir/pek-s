// epoll/kqueue/select abstraction

#ifndef EVENT_LOOP_H
#define EVENT_LOOP_H

#include <stdint.h>
#include "neth.h"

#ifdef __cplusplus
extern "C" {
#endif

#define EV_READ   0x01
#define EV_WRITE  0x02
#define EV_ERROR  0x04

typedef struct ev_loop ev_loop_t;

typedef void (*ev_callback_fn)(
    ev_loop_t *loop,
    socket_t fd,
    uint32_t events,
    void *userdata
);

ev_loop_t *ev_loop_create(void);

int ev_loop_add(
    ev_loop_t *loop,
    socket_t fd,
    uint32_t events,
    ev_callback_fn callback,
    void *userdata
);

int ev_loop_modify(
    ev_loop_t *loop,
    socket_t fd,
    uint32_t events
);

int ev_loop_remove(
    ev_loop_t *loop,
    socket_t fd
);

int ev_loop_run(ev_loop_t *loop);

void ev_loop_stop(ev_loop_t *loop);

void ev_loop_destroy(ev_loop_t *loop);

#ifdef __cplusplus
}
#endif

#endif