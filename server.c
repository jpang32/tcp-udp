#include <fcntl.h>   // For open() and O_* flags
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
#define RECV_MESSAGE_LENGTH 41

typedef enum {
    TCP,
    UDP,
    RAW
} ProtocolType;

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
        tcp_socket = accept(socket_fd, res->ai_addr, &(res->ai_addrlen));
        
        // Receive incoming message length
        digits = recv(tcp_socket, message_size, 3 * sizeof(char), MSG_WAITALL);
        digits /= sizeof(char);

        message_size[digits] = '\0';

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

/*
 * TODO: implement the server yourself.
 * Should create a TCP socket, bind it to `port`, listen, and accept/handle clients.
 * Return 0 on success, non-zero on failure.
 */
int run_server(ProtocolType protocol_type, char *port_no)
{
    int exit_code = EXIT_SUCCESS;
    /* Placeholder so the program links. Replace with your socket code. */

    // Tabling the creation of the file descriptor itself: right now, I am not sure
    // how to connect the raw socket to a file descriptor that I manage myself *without*
    // using the socket struct, which manages it for you. Can come back to this once I understand
    // more about how the OS internally manages file descriptors.
    // But AFAIK, the fd in this process maps to a global fd in a table that the OS manages.
    // Beyond that, I am not sure how the fd binds with the socket itself, or how subsequent communications are
    // routed to it.
    // int fd = open("my_socket.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

    // We need to use a protocol that allows us to send and receive
    // If we use protocl 255, IPPROTO_RAW, that lets us send things, 
    // but blocks us from receiving. We need both on the server socket.
    // int raw_socket = socket(PF_INET, SOCK_RAW, 253);

    // Variables which are not malloc'd will be forgotten after leaving scope. They
    // are popped off of the stack as soon as the scope is left.
    // On the another hand, variables which are malloc'd, and created on the heap, stay
    // allocated until one manually frees them from the heap.
    
    // Allocate memory for the addrinfo structs.
    // Not strictly necessary, but good for understanding memory allocation

    // Specifically, memory allocation is useful for persisting data across scope,
    // by allocating outside of the stack, the variable still exists even after 
    // the function returns, which would instead be popped off the stack.
    struct addrinfo *addr_info = calloc(1, sizeof(struct addrinfo));
    struct addrinfo *res = calloc(1, sizeof(struct addrinfo));
    
    // 1. Family PF_INET: this says that we will use
    // ipv4, and tells us the "family", or group, of related protocols that are allowed
    // for use with internet version 4.

    // 2. Socket type SOCK_RAW: Setting up the socket such that the kernel does not 
    // automatically handle TCP / UDP operations.
    // More is needed to understand this, but at a basic level, you would be implementing
    // the second and third layers of the internet

    // Casting the point to a struct is necessary: calloc returns void pointer,
    // which subsequent methods cannot interpret correctly without it being
    // explicitly cast to struct addrinfo    
    int socket_type;
    int transfer_protocol;

    if (protocol_type == TCP) {
        socket_type = SOCK_STREAM;
        transfer_protocol = IPPROTO_TCP;
    } else if (protocol_type == UDP) {
        socket_type = SOCK_DGRAM;
        transfer_protocol = IPPROTO_UDP;
    } else if (protocol_type == RAW) {
        // Not implemented
        printf("Protocol type RAW not yet supported.\n");
        goto clean_up;
    }
    
    *addr_info = (struct addrinfo) {
        .ai_family = PF_INET,
        .ai_socktype = socket_type,
        .ai_protocol = transfer_protocol
    };
    
    char *opt = NULL;
    if (getaddrinfo("127.0.0.1", port_no, addr_info, &res) != 0) {
        opt = "getaddrinfo";
        goto failure;
    }

    int socket_fd;
    if ((socket_fd = socket(res->ai_family, res->ai_socktype, res->ai_protocol)) == -1) {
        opt = "socket";
        goto failure;
    }
    printf("socket: %d\n", socket_fd);

    if (run_server_with_tcp(socket_fd, res) == -1) {
        opt = "run_server_with_tcp";
        goto failure;
    }

    goto clean_up;

failure:
    if (opt != NULL) {
        // TODO: Insert which operation failed by writing your own custom logging function
        perror("Operation failed");
        exit_code = EXIT_FAILURE;
    }

clean_up:
    free(addr_info);
    free(res);

    // If you want, next time you come around to this: let's jump to the section on
    // binding and listening, and then we can go forward with the protocol implementation

    // When the client send()s a message, it is put into the clients send buffer, which is a data structure that exists
    // within the socket.

    // These packets are then sent, one by one, to the server. In the case of TCP, this request includes the sequence number
    // because TCP is an ordered connection.
    // The server, upon receiving a packet, will send an ack back to the client, which indicates that the packet was successfully received.
    // The packet is then written into the server socket's recv buffer.

    return exit_code;
}



int main(int argc, char *argv[])
{
    ProtocolType protocol_type = TCP;
    char *port_no = "8000";

    if (argc == 2) {
        protocol_type = atoi(argv[0]);
    } else if (argc == 3) {
        protocol_type = atoi(argv[0]);
        port_no = argv[1];
    } else if (argc > 3) {
        printf("Too many arguments supplied. Please only (optionally) provide transfer proto and port number.\n");
    }

    printf("Starting server on port %s, with protocol %d\n", port_no, protocol_type);

    int status = run_server(protocol_type, port_no);
    if (status != 0) {
        fprintf(stderr, "Server exited with error %d\n", status);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
