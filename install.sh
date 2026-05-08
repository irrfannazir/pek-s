gcc -Iinclude src/server.c src/net/*.c src/protocol/*.c src/thread/*.c src/plugin/*.c -o gts -lpthread -ldl
gcc -Iinclude src/client.c src/net/*.c src/protocol/*.c -o gotree
