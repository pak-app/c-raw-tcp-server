
#ifndef TCP_TYPES_H
#define TCP_TYPES_H

#include <sys/epoll.h>
#include <stddef.h>

typedef struct
{
    // Core File Descriptors
    int server_fd;
    int epoll_fd;
    int shutdown;

    // Configuration (User Settings)
    int is_running;
    int max_clients;
    int verbose;
    int buffer_size;

    // Event Managment
    struct epoll_event *events;
} tcp_context_t;

#endif