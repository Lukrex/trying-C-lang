#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdio.h>
#include <arpa/inet.h>

int main(void) {
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(socket_fd == -1) return 1;
    
    struct sockaddr_in my_addr = {0};
    my_addr.sin_family = AF_INET;
    my_addr.sin_port = htons(9691);
    my_addr.sin_addr.s_addr = INADDR_ANY;

    if(bind(socket_fd, (struct sockaddr *)&my_addr, sizeof(my_addr)) == -1) return 1;
    
    if(listen(socket_fd, 50) == -1) return 1;
    
    char buf[99] = "YOU CONNECTED TO MY SERVER, PEASANT!!!";
    
    while (1) {
        struct sockaddr_in peer_addr;
        socklen_t peer_addr_len = sizeof(peer_addr);

        int client_socket_fd = accept(socket_fd, (struct sockaddr *)&peer_addr, &peer_addr_len);
        if(client_socket_fd == -1) continue;
    
        char ip[INET_ADDRSTRLEN];
        if(inet_ntop(AF_INET, &peer_addr.sin_addr, ip, sizeof(ip)) == NULL) continue;
        puts(ip);
        
        if(send(client_socket_fd, buf, sizeof(buf), 0) == -1) {
            close(client_socket_fd);    
            continue;
        }

        if(close(client_socket_fd) == -1) continue;
    }

    return 0;
}
