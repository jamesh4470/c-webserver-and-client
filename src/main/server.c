#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include "../lib/log.h"

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {log_fatal("socket creation failed"); return 1;}

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080); 
    server_address.sin_addr.s_addr = INADDR_ANY; // or inet_addr(ip)
                                                        
    if (bind(server_socket, (struct sockaddr*) &server_address, sizeof(server_address)) < 0) {
        log_fatal("bind failed");
        close(server_socket);
        return 1;
    }

    if (listen(server_socket, 10) < 0) { // generates a queue of pending connections for the socket
        log_fatal("listen failed");
        close(server_socket);
        return 1;
    } 
    
    const char *http_response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: 14\r\n"  // Correct length (13 + 1 for '\n')
        "\r\n"
        "hello client\n";  // Body with newline

    while (1) {
        struct sockaddr_in client_socket_address;
        unsigned int client_socket_address_size = sizeof(client_socket_address);
        int specific_socket = accept(server_socket, (struct sockaddr*) &client_socket_address, &client_socket_address_size);
        if (specific_socket == -1) continue;
        log_info("established specific socket with client");
        char ip_buffer[20];
        log_info("port: %d, ip: %s", ntohs(client_socket_address.sin_port), inet_ntop(AF_INET, &client_socket_address.sin_addr.s_addr, ip_buffer, sizeof(ip_buffer)));

        char buffer[500];
        if (recv(specific_socket, buffer, sizeof(buffer) - 1, 0) > 0) {
            log_info("recieved text");
        }
        printf("%s\n", buffer);

        if (send(specific_socket, http_response, strlen(http_response), 0) < 0) {
            log_error("send failed");
        } 
        else {
            log_info("buffer sent");
        }
        
        close(specific_socket);
        log_info("socket closed\n");
    }
}
