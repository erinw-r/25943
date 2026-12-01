all: server client

server: server.c
	gcc -Wall -Wextra -Wpedantic -g server.c -o server -lsocket -lnsl

client: client.c
	gcc -Wall -Wextra -Wpedantic -g client.c -o client -lsocket -lnsl

run: all
	./server & SRV=$$!; sleep 1; \
	./client "Pervyj Klient: Hello World" & C1=$$!; \
	./client "VTOROJ klient: mixed CaSe" & C2=$$!; \
	./client "tReTiJ kLiEnT 12345" & C3=$$!; \
	wait $$C1 $$C2 $$C3; sleep 1; kill $$SRV; wait $$SRV 2>/dev/null; true

clean:
	rm -f server client socket31