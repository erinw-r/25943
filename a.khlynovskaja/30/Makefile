all: server client

server: server.c
	gcc -Wall -Wextra -Wpedantic -g server.c -o server

client: client.c
	gcc -Wall -Wextra -Wpedantic -g client.c -o client

run: all
	./server & sleep 1; ./client "Hello, Mixed Case TeXt!"; wait

clean:
	rm -f server client socket30