CC = gcc
CFLAGS = -Wall -Wextra -std=c99
OBJ = main.o map.o player.o ghosts.o render.o

pacman: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

%.o: %.c game.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJ) pacman replay.txt
	
