#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "./socket30"

int main(int argc, char *argv[])
{
    int sock_fd;
    struct sockaddr_un addr;
    const char *text = (argc > 1) ? argv[1]
                                  : "Hello, World! This is a TeSt string.\n";

    sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    if (connect(sock_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect (сервер запущен?)");
        exit(EXIT_FAILURE);
    }

    if (write(sock_fd, text, strlen(text)) == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    /* Закрытие сокета = разрыв соединения, сервер увидит EOF */
    close(sock_fd);
    printf("Клиент: текст отправлен, завершение.\n");
    return EXIT_SUCCESS;
}