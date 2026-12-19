#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT "8000"
#define PREFIX_LENGTH 3
#define MAX_MESSAGE_LENGTH 999

// Mirrors src/client/python/client.py: connect to this machine's hostname on port 8000,
// then send every line read from stdin until the message "-1" has been sent.
// The one addition is the length prefix, which the server needs and which is
// computed here rather than typed by the user.

// Coded by Claude
int main(void)
{
    char hostname[256];
    gethostname(hostname, sizeof(hostname));

    struct addrinfo hints = {
        .ai_family = AF_INET,
        .ai_socktype = SOCK_STREAM
    };
    struct addrinfo *res;
    if (getaddrinfo(hostname, PORT, &hints, &res) != 0) {
        perror("getaddrinfo");
        return 1;
    }

    int s = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (connect(s, res->ai_addr, res->ai_addrlen) != 0) {
        perror("connect");
        return 1;
    }

    char message[MAX_MESSAGE_LENGTH + 2];
    char prefix[PREFIX_LENGTH + 1];
    strcpy(message, "");
    while (strcmp(message, "-1") != 0) {
        if (fgets(message, sizeof(message), stdin) == NULL) {
            break;
        }
        // Replace newline with null character
        message[strcspn(message, "\n")] = '\0';

        // Three zero-padded digits, e.g. "005" for a 5 byte message
        snprintf(prefix, sizeof(prefix), "%03zu", strlen(message));
        send(s, prefix, PREFIX_LENGTH, 0);
        send(s, message, strlen(message), 0);
        printf("sent: %s\n", message);
    }

    close(s);
    freeaddrinfo(res);
    return 0;
}
