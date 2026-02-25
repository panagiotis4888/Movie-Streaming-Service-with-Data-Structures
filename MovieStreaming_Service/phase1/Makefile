CC=gcc
CFLAGS= -g -ansi

cs240StreamingService: main.c streaming_service.h
	$(CC) $(CFLAGS) $< -o $@

.PHONY: clean

clean:
	rm -f cs240StreamingService
