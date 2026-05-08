gcc -Iinclude src/server.c src/net/*.c src/protocol/*.c src/thread/*.c src/plugin/*.c -o gts.exe -lws2_32 -lpthread
gcc -Iinclude src/client.c src/net/*.c src/protocol/*.c -o gotree.exe -lws2_32

cl /Iinclude src/server.c src/net/*.c src/protocol/*.c src/thread/*.c src/plugin/*.c /Fe:gts.exe ws2_32.lib
cl /Iinclude src/client.c src/net/*.c src/protocol/*.c /Fe:gotree.exe ws2_32.lib