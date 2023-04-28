CFLAGS=-w -O2 -lSDL -lSDL_image -lSDL_mixer -lSDL_ttf

prog: function.o main.o
	gcc function.o main.o -o prog -g $(CFLAGS)

main.o: main.c
	gcc -c main.c -g $(CFLAGS)

function.o: function.c
	gcc -c function.c -g $(CFLAGS)

clean:
	rm -rf *.o prog
