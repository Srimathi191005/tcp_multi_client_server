#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int client_count = 0;


void *handle_client(void *socket_desc)
{
    int client_sock = *(int *)socket_desc;

    char buffer[BUFFER_SIZE];

    int client_id;

    client_id = ++client_count;

    recv(client_sock,
         buffer,
         sizeof(buffer),
         0);

    printf("Client %d: %s\n",
           client_id,
           buffer);

    close(client_sock);

    free(socket_desc);

    pthread_exit(NULL);
}

int main()
{
    int server_fd;

    struct sockaddr_in server_addr, client_addr;

    socklen_t addr_len = sizeof(client_addr);

    pthread_t thread_id;

    /* Create socket */

    server_fd = socket(AF_INET,
                       SOCK_STREAM,
                       0);

    if(server_fd < 0)
    {
        printf("Socket creation failed\n");
        return 1;
    }

    printf("Socket created\n");


    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;


    if(bind(server_fd,
           (struct sockaddr *)&server_addr,
           sizeof(server_addr)) < 0)
    {
        printf("Bind failed\n");
        return 1;
    }


    listen(server_fd, 5);

    printf("Waiting for clients...\n");

    while(1)
    {
        int *client_sock;

        client_sock = malloc(sizeof(int));

        *client_sock = accept(server_fd,
                             (struct sockaddr *)&client_addr,
                             &addr_len);

        printf("Client connected\n");


        pthread_create(&thread_id,
                       NULL,
                       handle_client,
                       (void *)client_sock);

        pthread_detach(thread_id);
    }

    close(server_fd);

    return 0;
}
