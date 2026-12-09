#include <netinet/in.h>
#include <sys/socket.h>
#include <netdb.h>

int main(int argc, char* argv[]) {
    struct addrinfo addr_info = {
        .ai_family = PF_INET,
        .ai_protocol = IPPROTO_TCP,
        .ai_socktype = SOCK_STREAM
    };

    struct addrinfo *res;
    int gai = getaddrinfo("MacBook-Pro-4", "8000", &addr_info, &res);

    printf();

}