server: src/main/server.c src/lib/log.c src/lib/log.h
	gcc src/main/server.c src/lib/log.c -o bin/server -DLOG_USE_COLOR

client: src/main/client.c src/lib/log.c src/lib/log.h
	gcc src/main/client.c src/lib/log.c -o bin/client -DLOG_USE_COLOR
