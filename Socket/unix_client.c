#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <string.h>
#include <fcntl.h>
#include <time.h>
#include <poll.h>
#include <signal.h>

#define SOCKET_PATH "/tmp/unix_socket"
#define MAX_CONNECTION 64
#define BUFFER_SIZE 1024

int global_sock_server = -1;

void signal_handler(int signum, siginfo_t *info, void *ptr)
{
    if (signum == SIGINT)
    {
        if (global_sock_server != -1)
        {
            close(global_sock_server);
            printf("Disconnect from server\n");
        }
        exit(0);
    }
}

int main(int argc, char** argv)
{
    struct sigaction act;
    memset(&act, 0, sizeof(act));
    act.sa_sigaction = signal_handler;
    act.sa_flags = SA_SIGINFO;
    if (sigaction(SIGINT, &act, NULL) == -1)
    {
        perror("sigaction");
        exit(1);
    }

     // 1. Create Unix-domain socket
    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0); // createSocket()
    if (server_fd < 0)
    {
        perror("socket");
        exit(1);
    }

    global_sock_server = server_fd;

    // 2. Configure socket address
    struct sockaddr_un addr_server;
    memset(&addr_server, 0, sizeof(struct sockaddr_un));
    addr_server.sun_family = AF_UNIX;
    strncpy(&addr_server.sun_path, SOCKET_PATH, sizeof(addr_server.sun_path) - 1);


    // 3. Connect to server
    if (connect(/*client_fd*/server_fd, (struct sockaddr*)&addr_server, sizeof(addr_server)) == -1)
    {
        perror("connect");
        close(server_fd);
        exit(1);
    }

    printf("Connected to server!\n");

    // Client Loop
    while (1)
    {
        char request_buf[BUFFER_SIZE];
        memset(request_buf, 0, BUFFER_SIZE);
        printf("Enter request: ");
        fgets(request_buf, BUFFER_SIZE - 1, stdin);
        request_buf[strcspn(request_buf, "\r\n")] = 0;

        int sent_bytes = send(server_fd, request_buf, strlen(request_buf), 0);
        if (sent_bytes <= 0)
        {
            perror("send");
            continue;
        }
        else
        {
            char response_buf[BUFFER_SIZE];
            memset(response_buf, 0, BUFFER_SIZE);
            
            int recv_bytes = recv(server_fd, response_buf, BUFFER_SIZE, 0);
            if (recv_bytes <= 0)
            {
                perror("recv");
                break;
            }

            printf("Server response: %s\n", response_buf);

            if (strcmp(request_buf, "quit") == 0)
            {
                break;
            }
        }
    }

    close(server_fd);
    return 0;
}