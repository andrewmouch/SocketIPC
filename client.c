#include <sys/socket.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/un.h>
#include <string.h>
#include <unistd.h>

#define SOCKET_PATH "./socketfile"
int main(void) {
    int socketfd = socket(AF_LOCAL, SOCK_STREAM, 0);
    if (socketfd == -1) { 
        fprintf(stderr, "Failed to open socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_un address;
    memset(&address, 0, sizeof(address));
    address.sun_family = AF_LOCAL;
    strncpy(address.sun_path, SOCKET_PATH, sizeof(address.sun_path)-1);

    if (connect(socketfd, (struct sockaddr*)&address, sizeof(address)) == -1) {
        fprintf(stderr, "Failed to connect to socket");
        return EXIT_FAILURE;
    }
    fprintf(stdout, "success/n");
    close(socketfd);
}