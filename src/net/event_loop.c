// Unified I/O multiplexing implementation

#include "event_loop.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#ifndef FD_SETSIZE
#define FD_SETSIZE 1024
#endif

typedef struct {
    int used;

    socket_t fd;

    uint32_t events;

    ev_callback_fn callback;

    void *userdata;

} ev_entry_t;

struct ev_loop {
    ev_entry_t entries[FD_SETSIZE];

    int running;
};

static ev_entry_t *find_entry(ev_loop_t *loop, socket_t fd) {
    for (int i = 0; i < FD_SETSIZE; i++) {
        if (loop->entries[i].used &&
            loop->entries[i].fd == fd) {
            return &loop->entries[i];
        }
    }

    return NULL;
}

ev_loop_t *ev_loop_create(void) {
    ev_loop_t *loop = (ev_loop_t *)calloc(1, sizeof(ev_loop_t));

    if (!loop)
        return NULL;

    return loop;
}

int ev_loop_add(
    ev_loop_t *loop,
    socket_t fd,
    uint32_t events,
    ev_callback_fn callback,
    void *userdata
) {
    if (!loop || !callback)
        return -1;

    for (int i = 0; i < FD_SETSIZE; i++) {

        if (!loop->entries[i].used) {

            loop->entries[i].used = 1;
            loop->entries[i].fd = fd;
            loop->entries[i].events = events;
            loop->entries[i].callback = callback;
            loop->entries[i].userdata = userdata;

            return 0;
        }
    }

    return -1;
}

int ev_loop_modify(
    ev_loop_t *loop,
    socket_t fd,
    uint32_t events
) {
    ev_entry_t *e = find_entry(loop, fd);

    if (!e)
        return -1;

    e->events = events;

    return 0;
}

int ev_loop_remove(
    ev_loop_t *loop,
    socket_t fd
) {
    ev_entry_t *e = find_entry(loop, fd);

    if (!e)
        return -1;

    memset(e, 0, sizeof(*e));

    return 0;
}

int ev_loop_run(ev_loop_t *loop) {

    if (!loop)
        return -1;

    loop->running = 1;

    while (loop->running) {

        fd_set readfds;
        fd_set writefds;

        FD_ZERO(&readfds);
        FD_ZERO(&writefds);

        socket_t maxfd = 0;

        for (int i = 0; i < FD_SETSIZE; i++) {

            ev_entry_t *e = &loop->entries[i];

            if (!e->used)
                continue;

            if (e->events & EV_READ)
                FD_SET(e->fd, &readfds);

            if (e->events & EV_WRITE)
                FD_SET(e->fd, &writefds);

            if (e->fd > maxfd)
                maxfd = e->fd;
        }

        int ready = select(
            (int)(maxfd + 1),
            &readfds,
            &writefds,
            NULL,
            NULL
        );

        if (ready < 0) {
            perror("select failed");
            return -1;
        }

        for (int i = 0; i < FD_SETSIZE; i++) {

            ev_entry_t *e = &loop->entries[i];

            if (!e->used)
                continue;

            uint32_t triggered = 0;

            if (FD_ISSET(e->fd, &readfds))
                triggered |= EV_READ;

            if (FD_ISSET(e->fd, &writefds))
                triggered |= EV_WRITE;

            if (triggered) {
                e->callback(
                    loop,
                    e->fd,
                    triggered,
                    e->userdata
                );
            }
        }
    }

    return 0;
}

void ev_loop_stop(ev_loop_t *loop) {
    if (loop)
        loop->running = 0;
}

void ev_loop_destroy(ev_loop_t *loop) {
    if (loop)
        free(loop);
}