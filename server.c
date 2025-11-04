// INCLUDES + CONSTANTS
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024



// helper sends 200 OK header
void send_ok_header(int client) {
    const char *hdr = "HTTP/1.1 200 O\r\n"
                        "Content-Type: text/html\r\n"
                        "\r\n";
    
    send(client, hdr, strlen(hdr), 0);
}

// helper to send file body
void send_file(int client, const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) {perror("open html"); return;}

    char buf[BUFFER_SIZE];
    size_t n;
    while ((n = fread(buf, 1, sizeof buf, f)) > 0) {
        send(client, buf, n, 0);
    }
    fclose(f);
    
}

int main() {

    // Create a TCP socket (This is for IPV4 )
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {perror("socket");exit(1); }

    //For easy restarts (optional)
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // PORT BINDING
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;  // any local interface
    addr.sin_port = htons(PORT);    //host to network byte order

    if (bind(server_fd, (struct sockaddr*)&addr, sizeof addr) < 0) {
        perror("bind"); close(server_fd); exit(1);
    }

    // START LISENING
    if(listen(server_fd, 5) , 0) {
        perror("listen"); close(server_fd); exit(1);
    printf("lisening on hhtp://localhost:%d\n", PORT);
    }

    // ACCEPT ONE CLIENT --LOOP NEXT--
    for (;;) {
        struct sockaddr_in cli; socklen_t len = sizeof cli;
        int client= accept(server_fd, (struct sockaddr*)&cli, &len);
        if (client < 0) {perror("accept"); continue;}

        //we'll respond here soon...
        //now
        printf("Client conected\n");
        send_ok_header(client);
        send_file(client, "index.html");
        printf("Client disconnected");


        // Now every new connection gets headers + file
        close(client);
    }

    // NOW WE CAN ACCEPTS CONNECTIONS
    //Minimal http response header(check above main func)



return 0; 
}

