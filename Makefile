CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -g
LIBS = -lpthread -ldl

# Source groups
NET_SRC = src/net/socket.c src/net/io.c src/net/event_loop.c
PROTO_SRC = src/protocol/parser.c src/protocol/commands.c
THREAD_SRC = src/thread/pool.c src/thread/sync.c
PLUGIN_SRC = src/plugin/loader.c

# Main targets
all: gts gotree

gts:
	$(CC) $(CFLAGS) $(NET_SRC) $(PROTO_SRC) $(THREAD_SRC) $(PLUGIN_SRC) src/server_main.c -o gts $(LIBS)

gotree:
	$(CC) $(CFLAGS) $(NET_SRC) $(PROTO_SRC) src/client_main.c -o gotree

clean:
	rm -f gts gotree