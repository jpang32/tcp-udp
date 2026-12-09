#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#include <stddef.h>
#include <netdb.h>

char* double_array_size(char *src, size_t *array_size);
int run_server_with_tcp(int socket_fd, struct addrinfo *res);

#endif
