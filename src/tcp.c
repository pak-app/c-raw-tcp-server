#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#include <sys/socket.h>
#include <sys/epoll.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <signal.h>

#define MAX_EVENTS 100
#define BUFFER_SIZE 4096

// Global flag for graceful shutdown
static volatile int keep_running = 1;

static void handle_signal(int sig)
{
    (void)sig;
    keep_running = 0;
}

static int set_nonblocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1)
        return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void run_server_epoll(int port)
{
    // Set up signal handlers for graceful shutdown
    struct sigaction sa;
    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0)
    {
        perror("socket failed");
        return;
    }

    int opt = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind failed");
        close(listen_fd);
        return;
    }

    if (listen(listen_fd, MAX_EVENTS) < 0)
    {
        perror("listen failed");
        close(listen_fd);
        return;
    }

    printf("Server listening on port %d\n", port);

    int epfd = epoll_create1(0);
    if (epfd == -1)
    {
        perror("epoll_create1 failed");
        close(listen_fd);
        return;
    }

    struct epoll_event ev;
    ev.events = EPOLLIN | EPOLLET;  // Edge-triggered for better performance
    ev.data.fd = listen_fd;

    if (epoll_ctl(epfd, EPOLL_CTL_ADD, listen_fd, &ev) == -1)
    {
        perror("epoll_ctl: listen_fd");
        close(listen_fd);
        close(epfd);
        return;
    }

    struct epoll_event events[MAX_EVENTS];
    char buffer[BUFFER_SIZE];

    while (keep_running)
    {
        int n = epoll_wait(epfd, events, MAX_EVENTS, -1);

        if (n == -1)
        {
            if (errno == EINTR)
                continue;  // Retry if interrupted by signal
            perror("epoll_wait");
            break;
        }

        for (int i = 0; i < n; i++)
        {
            int fd = events[i].data.fd;
            uint32_t event_flags = events[i].events;

            if (event_flags & (EPOLLERR | EPOLLHUP))
            {
                // Error or hangup on socket
                printf("Error on fd %d, closing\n", fd);
                epoll_ctl(epfd, EPOLL_CTL_DEL, fd, NULL);
                close(fd);
                continue;
            }

            if (fd == listen_fd)
            {
                // Accept all pending connections (loop for edge-triggered)
                while (1)
                {
                    struct sockaddr_in client_addr;
                    socklen_t addr_len = sizeof(client_addr);
                    int client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_len);

                    if (client_fd < 0)
                    {
                        if (errno == EAGAIN || errno == EWOULDBLOCK)
                            break;  // All connections accepted
                        perror("accept");
                        break;
                    }

                    if (set_nonblocking(client_fd) < 0)
                    {
                        perror("set_nonblocking");
                        close(client_fd);
                        continue;
                    }

                    printf("New client connected: fd=%d\n", client_fd);

                    ev.events = EPOLLIN | EPOLLET;
                    ev.data.fd = client_fd;

                    if (epoll_ctl(epfd, EPOLL_CTL_ADD, client_fd, &ev) == -1)
                    {
                        perror("epoll_ctl: client");
                        close(client_fd);
                    }
                }
            }
            else
            {
                // Handle client data (loop for edge-triggered)
                while (1)
                {
                    ssize_t bytes = recv(fd, buffer, BUFFER_SIZE - 1, 0);

                    if (bytes > 0)
                    {
                        buffer[bytes] = '\0';
                        printf("Client %d sent: %s", fd, buffer);
                    }
                    else if (bytes == 0)
                    {
                        printf("Client %d disconnected\n", fd);
                        epoll_ctl(epfd, EPOLL_CTL_DEL, fd, NULL);
                        close(fd);
                        break;
                    }
                    else
                    {
                        if (errno == EAGAIN || errno == EWOULDBLOCK)
                            break;  // All data read
                        printf("Error on fd %d: %s\n", fd, strerror(errno));
                        epoll_ctl(epfd, EPOLL_CTL_DEL, fd, NULL);
                        close(fd);
                        break;
                    }
                }
            }
        }
    }

    printf("Shutting down server...\n");
    close(listen_fd);
    close(epfd);
}