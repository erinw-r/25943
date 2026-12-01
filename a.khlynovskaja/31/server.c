/* server.c — сервер: несколько клиентов через Unix domain socket,
   мультиплексирование через select(3C). Текст -> верхний регистр -> stdout */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/select.h>

#define SOCKET_PATH "./socket31"

static volatile sig_atomic_t stop_flag = 0;

static void on_signal(int sig)
{
    (void)sig;
    stop_flag = 1;
}

int main(void)
{
    int listen_fd;
    int clients[FD_SETSIZE];        /* активные клиентские сокеты */
    int i;

    struct sockaddr_un addr;
    struct sigaction sa;

    listen_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    unlink(SOCKET_PATH);            /* убрать файл от прошлого запуска */

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    if (bind(listen_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
    if (listen(listen_fd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    /* Аккуратное завершение по Ctrl-C / kill */
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_signal;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

    for (i = 0; i < FD_SETSIZE; i++)
        clients[i] = -1;

    printf("Сервер: слушаю %s, жду клиентов (Ctrl-C для выхода).\n",
           SOCKET_PATH);
    fflush(stdout);

    while (!stop_flag) {
        fd_set rfds;
        int maxfd = listen_fd;
        int rc;

        /* Собираем набор: слушающий сокет + все клиенты */
        FD_ZERO(&rfds);
        FD_SET(listen_fd, &rfds);
        for (i = 0; i < FD_SETSIZE; i++) {
            if (clients[i] != -1) {
                FD_SET(clients[i], &rfds);
                if (clients[i] > maxfd)
                    maxfd = clients[i];
            }
        }

        rc = select(maxfd + 1, &rfds, NULL, NULL, NULL);
        if (rc == -1) {
            if (errno == EINTR)     /* проснулись по сигналу */
                continue;
            perror("select");
            break;
        }

        /* Новое подключение */
        if (FD_ISSET(listen_fd, &rfds)) {
            int conn_fd = accept(listen_fd, NULL, NULL);
            if (conn_fd == -1) {
                perror("accept");
            } else {
                for (i = 0; i < FD_SETSIZE; i++) {
                    if (clients[i] == -1) {
                        clients[i] = conn_fd;
                        break;
                    }
                }
                if (i == FD_SETSIZE) {
                    fprintf(stderr, "Сервер: слишком много клиентов\n");
                    close(conn_fd);
                } else {
                    printf("Сервер: клиент подключился (fd=%d)\n", conn_fd);
                    fflush(stdout);
                }
            }
        }

        /* Данные от уже подключённых клиентов */
        for (i = 0; i < FD_SETSIZE; i++) {
            char buf[256];
            ssize_t n, j;
            int fd;

            if (clients[i] == -1 || !FD_ISSET(clients[i], &rfds))
                continue;

            fd = clients[i];
            n = read(fd, buf, sizeof(buf));
            if (n <= 0) {           /* клиент разорвал соединение */
                printf("Сервер: клиент отключился (fd=%d)\n", fd);
                fflush(stdout);
                close(fd);
                clients[i] = -1;
            } else {
                for (j = 0; j < n; j++)
                    buf[j] = (char)toupper((unsigned char)buf[j]);
                write(STDOUT_FILENO, buf, (size_t)n);
            }
        }
    }

    printf("\nСервер: завершение.\n");
    for (i = 0; i < FD_SETSIZE; i++)
        if (clients[i] != -1)
            close(clients[i]);
    close(listen_fd);
    unlink(SOCKET_PATH);
    return EXIT_SUCCESS;
}