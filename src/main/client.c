#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include "../lib/log.h"

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080


int main() {
    int communications_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (communications_socket == -1) {
        log_fatal("Socket creation failed\n");
        return 1;
    }

    struct sockaddr_in client_address;
    client_address.sin_family = AF_INET;
    client_address.sin_port = htons(6969); // Client port
    client_address.sin_addr.s_addr = inet_addr("127.0.0.1"); // Local address

    if (bind(communications_socket, (struct sockaddr*) &client_address, sizeof(client_address)) == -1) {
        log_fatal("Binding failed\n");
        return 1;
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT); // Server port
    server_address.sin_addr.s_addr = inet_addr(SERVER_IP); // Server IP

    int connect_status = connect(communications_socket, (struct sockaddr*)&server_address, sizeof(server_address));
    if (connect_status == -1) {
        log_fatal("server connection failed\n");
        return 1;
    }

    char send_buffer[] = "hello world!!!!"; 
    if (send(communications_socket, send_buffer, strlen(send_buffer), 0) == -1) {
        log_fatal("Send failed\n");
        return 1;
    }
    log_info("Message sent\n");

    char recieved_buffer[5000];
    int recieve_status = recv(communications_socket, recieved_buffer, sizeof(recieved_buffer) - 1, 0);

    if (recieve_status == 0) {
        log_fatal("server exited early, did not recieve");
        return 1;
    }
    else if (recieve_status < 0) {
        log_fatal("recieve failed");
        return 1;
    }

    printf("%s\n", recieved_buffer);

    close(communications_socket);

    return 0;
}

