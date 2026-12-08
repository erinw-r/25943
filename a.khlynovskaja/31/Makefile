CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -g

.PHONY: all run clean

all: server client

server: server.c
	@LIBS=""; [ "`uname -s`" = "SunOS" ] && LIBS="-lsocket -lnsl"; \
	$(CC) $(CFLAGS) server.c -o server $$LIBS

client: client.c
	@LIBS=""; [ "`uname -s`" = "SunOS" ] && LIBS="-lsocket -lnsl"; \
	$(CC) $(CFLAGS) client.c -o client $$LIBS

run: all
	./server & SRV=$$!; sleep 1; \
	printf "Pervyj Klient: Hello World\n" | ./client & C1=$$!; \
	printf "VTOROJ klient: mixed CaSe\n" | ./client & C2=$$!; \
	printf "tReTiJ kLiEnT 12345\n" | ./client & C3=$$!; \
	wait $$C1 $$C2 $$C3; sleep 1; kill $$SRV; wait $$SRV 2>/dev/null; true

clean:
	rm -f server client /tmp/uds_31_a.khlynovskaja.sock
