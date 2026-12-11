#include "server_handler.h"
#include <netinet/in.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>

#define BACKLOG 5

// TODO: We use this variable as the initial buffer size.
// When creating multiple concurrent connections, it will become relevant
// to have to configure BUFFER_SIZE correctly for a balance between the overhead of syscalls
// and memory usage

// In particular, when handling concurrent connections, you do not want to have a set buffer size
// for each connection which consumes an enormous amount of RAM
// At the same time, you do not want to spend a large number of CPU cycles on the system calls
// overhead, either, which would increase under a BUFFER_SIZE which is too large.
#define RECV_MESSAGE_LENGTH 64


char* double_array_size(char *src, size_t *array_size) {
    // TODO: Make this so that the dest array points to the src
    char *dest = realloc(src, 2 * (*array_size));

    memset(dest + *array_size, 0, *array_size);

    *array_size = 2 * (*array_size);
    return dest;
}

int run_server_with_tcp(int socket_fd, struct addrinfo *res) {

    int tcp_socket;
    size_t *buffer_size;
    *buffer_size = RECV_MESSAGE_LENGTH;
    char *recv_buffer = calloc(1, *buffer_size);

    // Adds the port and address to the socket object within the kernel
    // Socket object is pointed to by open file object. File object is pointed
    // to by file descriptor
    // File descriptor, ultimately, is a convenient abstraction for developers
    if (bind(socket_fd, res->ai_addr, res->ai_addrlen) != 0) {
        return -1;
    }

    if (listen(socket_fd, BACKLOG) != 0) {
        return -1;
    }

    char message_size[4 * sizeof(char)];
    int digits;
    int bytes_read = 0;
    while(1) {
        // This has a separate address and port from the original
        // socket: how are they defined?
        tcp_socket = accept(socket_fd, res->ai_addr, &(res->ai_addrlen));

        // Receive incoming message length
        digits = recv(tcp_socket, message_size, 3 * sizeof(char), MSG_WAITALL);
        digits /= sizeof(char);

        message_size[digits] = '\0';

        printf("test2");
        while (bytes_read < atoi(message_size)) {
            printf("test");
            if (bytes_read > (*buffer_size / 2)) {
                double_array_size(recv_buffer, buffer_size);
            }

            digits = recv(tcp_socket, recv_buffer, RECV_MESSAGE_LENGTH, MSG_WAITALL);
            // If buffer > half filled: double the size of the buffer array

            bytes_read += digits;
        }

        printf("size of array: %lu", *buffer_size);

    }

    free(recv_buffer);

    return 0;

}
