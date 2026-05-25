#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int sock_fd;

    struct sockaddr_in server_addr;

    char buffer[1024];


    sock_fd = socket(AF_INET,
                     SOCK_STREAM,
                     0);

    if(sock_fd < 0)
    {
        printf("Socket creation failed\n");
        return 1;
    }


    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    inet_pton(AF_INET,
              "127.0.0.1",
              &server_addr.sin_addr);


    if(connect(sock_fd,
              (struct sockaddr *)&server_addr,
              sizeof(server_addr)) < 0)
    {
        printf("Connection failed\n");
        return 1;
    }

    printf("Enter Name and Roll Number:\n");

    fgets(buffer,
          sizeof(buffer),
          stdin);

    send(sock_fd,
         buffer,
         strlen(buffer),
         0);

    close(sock_fd);

    return 0;
}
