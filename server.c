#include <sys/socket.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/un.h>
#include <string.h>
#include <unistd.h>

#define SOCKET_PATH "./socketfile"
#define BUFFER_SIZE 1024

int main(void) {
    int serverfd = socket(AF_UNIX, SOCK_STREAM, 0);

    if (serverfd < 0) {
        fprintf(stderr, "Failed to create socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_un address;
    memset(&address, 0, sizeof(address));
    address.sun_family = AF_UNIX;
    strncpy(address.sun_path, SOCKET_PATH, sizeof(address.sun_path) - 1);

    unlink(SOCKET_PATH);

    if (bind(serverfd, (struct sockaddr*) &address, sizeof(address)) == -1) {
        fprintf(stderr, "Failed binding socket to %s", SOCKET_PATH);
        close(serverfd);
        return EXIT_FAILURE;
    }

    if (listen(serverfd, 1) == -1) { 
        fprintf(stderr, "Failed listening to socket");
    }
    
    int clientfd = accept(serverfd, NULL, NULL);
    if (clientfd == -1) {
        fprintf(stderr, "Failed opening connection");
    }
    
    fprintf(stdout, "Success");
    close(clientfd);
    close(serverfd);
    unlink(SOCKET_PATH);
}