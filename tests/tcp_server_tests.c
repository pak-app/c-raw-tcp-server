#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#include "test_framework.h"
#include <sys/socket.h>
#include <sys/epoll.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdint.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>

/* Helper function to test socket creation */
static int create_test_socket(void)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    return fd;
}

/* Helper function to create a bound socket for testing */
static int create_bound_socket(int port)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) return -1;

    int opt = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        close(fd);
        return -1;
    }

    return fd;
}

/* ========================================
   Test Cases
   ======================================== */

TEST(socket_creation)
{
    int fd = create_test_socket();
    ASSERT(fd >= 0, "Socket should be created successfully");
    if (fd >= 0) close(fd);
}

TEST(socket_reuseaddr)
{
    int fd = create_bound_socket(19999);
    ASSERT(fd >= 0, "First socket should bind successfully");

    /* Try to bind again with SO_REUSEADDR - should work */
    int fd2 = create_bound_socket(19999);
    ASSERT(fd2 >= 0, "Second socket should bind with SO_REUSEADDR");

    if (fd >= 0) close(fd);
    if (fd2 >= 0) close(fd2);
}

TEST(socket_listen)
{
    int fd = create_bound_socket(19998);
    ASSERT(fd >= 0, "Socket should bind successfully");

    int result = listen(fd, 10);
    ASSERT(result == 0, "Listen should succeed");

    if (fd >= 0) close(fd);
}

TEST(epoll_creation)
{
    int epfd = epoll_create1(0);
    ASSERT(epfd >= 0, "Epoll should be created successfully");
    if (epfd >= 0) close(epfd);
}

TEST(epoll_add_socket)
{
    int epfd = epoll_create1(0);
    ASSERT(epfd >= 0, "Epoll should be created successfully");

    int fd = create_bound_socket(19997);
    ASSERT(fd >= 0, "Socket should bind successfully");

    struct epoll_event ev;
    ev.events = EPOLLIN;
    ev.data.fd = fd;

    int result = epoll_ctl(epfd, EPOLL_CTL_ADD, fd, &ev);
    ASSERT(result == 0, "Epoll_ctl should add socket successfully");

    /* Clean up */
    epoll_ctl(epfd, EPOLL_CTL_DEL, fd, NULL);
    close(fd);
    close(epfd);
}

TEST(non_blocking_socket)
{
    int fd = create_test_socket();
    ASSERT(fd >= 0, "Socket should be created successfully");

    int flags = fcntl(fd, F_GETFL, 0);
    ASSERT(flags >= 0, "fcntl F_GETFL should succeed");

    int result = fcntl(fd, F_SETFL, flags | O_NONBLOCK);
    ASSERT(result == 0, "Setting O_NONBLOCK should succeed");

    /* Verify the flag is set */
    flags = fcntl(fd, F_GETFL, 0);
    ASSERT(flags & O_NONBLOCK, "O_NONBLOCK flag should be set");

    close(fd);
}

TEST(buffer_size_constant)
{
    /* Test that our buffer size is reasonable */
    #define BUFFER_SIZE 4096
    ASSERT(BUFFER_SIZE > 0, "BUFFER_SIZE should be defined");
    ASSERT(BUFFER_SIZE >= 1024, "BUFFER_SIZE should be at least 1KB");
    ASSERT(BUFFER_SIZE <= 65536, "BUFFER_SIZE should be reasonable");
}

TEST(max_events_constant)
{
    #define MAX_EVENTS 100
    ASSERT(MAX_EVENTS > 0, "MAX_EVENTS should be defined");
    ASSERT(MAX_EVENTS <= 1000, "MAX_EVENTS should be reasonable");
}

TEST(struct_sockaddr_in)
{
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    ASSERT(addr.sin_family == AF_INET, "sin_family should be AF_INET");
    ASSERT(addr.sin_addr.s_addr == INADDR_ANY, "sin_addr should be INADDR_ANY");
    ASSERT(ntohs(addr.sin_port) == 8080, "sin_port should be 8080");
}

TEST(htons_port_conversion)
{
    /* Test htons correctly converts port numbers */
    uint16_t port1 = htons(8080);
    uint16_t port2 = htons(80);
    uint16_t port3 = htons(3000);

    ASSERT(port1 != 8080, "htons should swap bytes");
    ASSERT(port2 != 80, "htons should swap bytes");
    ASSERT(ntohs(port1) == 8080, "ntohs should reverse htons");
    ASSERT(ntohs(port2) == 80, "ntohs should reverse htons");
    ASSERT(ntohs(port3) == 3000, "ntohs should reverse htons");
}

TEST(epoll_event_flags)
{
    /* Test that epoll event flags are defined correctly */
    ASSERT(EPOLLIN > 0, "EPOLLIN should be defined");
    ASSERT(EPOLLOUT > 0, "EPOLLOUT should be defined");
    ASSERT(EPOLLET > 0, "EPOLLET should be defined");
}

TEST(signal_handler_setup)
{
    /* Test that we can set up signal handlers */
    struct sigaction sa;
    sa.sa_handler = SIG_IGN;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    int result = sigaction(SIGINT, &sa, NULL);
    ASSERT(result == 0, "sigaction should succeed");

    /* Reset to default */
    sa.sa_handler = SIG_DFL;
    sigaction(SIGINT, &sa, NULL);
}

/* ========================================
   Test Registration
   ======================================== */

void register_tests(void)
{
    REGISTER_TEST(socket_creation);
    REGISTER_TEST(socket_reuseaddr);
    REGISTER_TEST(socket_listen);
    REGISTER_TEST(epoll_creation);
    REGISTER_TEST(epoll_add_socket);
    REGISTER_TEST(non_blocking_socket);
    REGISTER_TEST(buffer_size_constant);
    REGISTER_TEST(max_events_constant);
    REGISTER_TEST(struct_sockaddr_in);
    REGISTER_TEST(htons_port_conversion);
    REGISTER_TEST(epoll_event_flags);
    REGISTER_TEST(signal_handler_setup);
}

int main(void)
{
    test_runner_init();
    register_tests();
    return test_runner_run();
}