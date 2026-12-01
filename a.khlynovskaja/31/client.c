/* client.c — клиент: подключается и передаёт текст серверу.
   Текст — из аргумента командной строки, либо вводится с клавиатуры. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "./socket31"
#define MAXTEXT 1024

static struct termios saved;

static void restore_term(void)
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &saved);
}

/* Поглотить escape-последовательность (стрелки и т.п.) */
static void drain_escape(void)
{
    struct termios t;
    unsigned char b;

    tcgetattr(STDIN_FILENO, &t);
    t.c_cc[VMIN] = 0;
    t.c_cc[VTIME] = 1;
    tcsetattr(STDIN_FILENO, TCSANOW, &t);

    if (read(STDIN_FILENO, &b, 1) == 1) {
        if (b == '[') {
            while (read(STDIN_FILENO, &b, 1) == 1) {
                if (b >= 0x40 && b <= 0x7E)
                    break;
            }
        } else if (b == 'O') {
            (void)read(STDIN_FILENO, &b, 1);
        }
    }

    t.c_cc[VMIN] = 1;
    t.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
}

static size_t read_text(char *buf, size_t cap)
{
    struct termios raw;
    size_t n = 0;
    char c;

    tcgetattr(STDIN_FILENO, &saved);
    atexit(restore_term);

    raw = saved;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

    printf("Введите текст: ");
    fflush(stdout);

    while (read(STDIN_FILENO, &c, 1) == 1) {
        if (c == '\r' || c == '\n') {
            write(STDOUT_FILENO, "\n", 1);
            break;
        }
        if (c == 0x1B) {
            drain_escape();
            continue;
        }
        if (c == 0x7F || c == 0x08) {
            if (n > 0) {
                n--;
                write(STDOUT_FILENO, "\b \b", 3);
            }
            continue;
        }
        if (c >= 0x20 && c != 0x7F) {
            if (n + 1 < cap) {
                buf[n++] = c;
                write(STDOUT_FILENO, &c, 1);
            }
        }
    }

    buf[n] = '\0';
    restore_term();
    return n;
}

int main(int argc, char *argv[])
{
    int sock_fd;
    struct sockaddr_un addr;
    char text[MAXTEXT];

    if (argc > 1) {
        strncpy(text, argv[1], sizeof(text) - 1);
        text[sizeof(text) - 1] = '\0';
    } else {
        read_text(text, sizeof(text));
    }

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

    write(sock_fd, text, strlen(text));
    write(sock_fd, "\n", 1);

    close(sock_fd);
    printf("Клиент: текст отправлен, завершение.\n");
    return EXIT_SUCCESS;
}