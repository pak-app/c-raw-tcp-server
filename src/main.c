#include <stdio.h>
#include "tcp.h"

int main(void)
{
    run_server_epoll(8080);
    return 0;
}