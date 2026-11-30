#include <cstdlib>
#include <fcntl.h>   // For open() and O_* flags
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netdb.h>

#define BACKLOG 5

typedef enum {
    TCP,
    UDP,
    RAW
} ProtocolType;

/*
 * TODO: implement the server yourself.
 * Should create a TCP socket, bind it to `port`, listen, and accept/handle clients.
 * Return 0 on success, non-zero on failure.
 */
int run_server(ProtocolType protocol_type, char *port_no)
{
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
    
    // Import the addr_info struct (do you even need to import?)
    // Get the size of such a struct

    // This is what's happening: I don't really understand C structs
    // My point is to allocate space for my pointer, of size addrinfo so that it is able to fit it
    // Particularly, I thnk you can assign what malloc returns to the addr info pointer you have, something like:
    printf("test\n");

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

    int s;
    if ((s = socket(res->ai_family, res->ai_socktype, res->ai_protocol)) == -1) {
        opt = "socket";
        goto failure;
    }
    printf("socket: %d\n", s);

    if (bind(raw_socket, res->ai_addr, res->ai_addrlen) != 0) {
        opt = "bind";
        goto failure;
    }

    if (listen(raw_socket, BACKLOG) != 0) {
        opt = "listen";
        goto failure;
    }

    while(1) {
        tcp_socket = 
    }

    int exit_code = EXIT_SUCCESS;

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
    ProtocolType protocol_type;
    char *port_no = "8000";

    // Initialized to 0, will be TCP by default (see switch)
    int user_input_proto;

    if (argc == 2) {
        protocol_type = atoi(argv[0]);
    } else if (argc == 3) {
        protocol_type = atoi(argv[0]);
        port_no = argv[1];
    } else if (argc > 3) {
        printf("Too many arguments supplied. Please only (optionally) provide transfer proto and port number.\n");
    }

    printf("Starting server on port %s\n", port_no);

    int status = run_server(protocol_type, port_no);
    if (status != 0) {
        fprintf(stderr, "Server exited with error %d\n", status);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
