cat > Makefile <<'EOF'
CC = gcc
CFLAGS = -Wall -Wextra -std=c11

all: server client

server: server.c
	gcc -Wall -Wextra -std=c11 server.c -o server -lsocket

client: client.c
	gcc -Wall -Wextra -std=c11 client.c -o client -lsocket

clean:
	rm -f server client

.PHONY: all clean
EOF