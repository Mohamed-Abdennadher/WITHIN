FLAGS = -w -O2 -lSDL -lSDL_image -lSDL_mixer -lSDL_ttf


	
	
	
	
scrolling: fct.o lvl2.o settings_page.o menu.o main.o functions.o
	gcc fct.o lvl2.o settings_page.o menu.o main.o functions.o -o scrolling -g $(FLAGS)
	
main.o : ./WITHIN/src/main.c
	gcc -c ./WITHIN/src/main.c -g

menu.o : ./WITHIN/src/menu/menu.c
	gcc -c ./WITHIN/src/menu/menu.c -g

lvl2.o : lvl2.c
	gcc -c lvl2.c -g

fct.o: fct.c
	gcc -c fct.c -g

functions.o : ./WITHIN/src/func/functions.c
	gcc -c ./WITHIN/src/func/functions.c -g

settings_page.o :  settings_page.c
	gcc -c settings_page.c -g

clean: 
	rm -rf *.o scrolling


