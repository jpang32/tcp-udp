#include <stdio.h>
#include <stdlib.h>
#include "server.h"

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
