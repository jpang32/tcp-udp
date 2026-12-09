#ifndef SERVER_H
#define SERVER_H

#include <stddef.h>
#include <netdb.h>

typedef enum {
    TCP,
    UDP,
    RAW
} ProtocolType;

int run_server(ProtocolType protocol_type, char *port_no);
int main(int argc, char *argv[]);

#endif