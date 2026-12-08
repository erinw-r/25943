cat > Makefile <<'EOF'
CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LDLIBS = -lsocket

all: server client

server:
	gcc -Wall -Wextra -std=c11 -o server server.c -lsocket

client:
	gcc -Wall -Wextra -std=c11 -o client client.c -lsocket

clean:
	rm -f server client

.PHONY: all clean
EOF