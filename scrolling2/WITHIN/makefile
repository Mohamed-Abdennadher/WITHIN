FLAGS = -w -O2 -lSDL -lSDL_image -lSDL_mixer -lSDL_ttf

within:   functions.o settings_page.o menu.o lvl2.o score.o main.o
	gcc  functions.o settings_page.o menu.o lvl2.o score.o main.o -o within -g $(FLAGS)
	
	
main.o : ./src/main.c
	gcc -c ./src/main.c -g
	

menu.o : ./src/menu/menu.c
	gcc -c ./src/menu/menu.c -g
	
settings_page.o :  ./src/menu/settings_page.c
	gcc -c ./src/menu/settings_page.c -g

functions.o : ./src/func/functions.c 
	gcc -c ./src/func/functions.c -g
	
lvl2.o : ./src/menu/lvl2.c
	gcc -c ./src/menu/lvl2.c -g
	
score.o : ./src/menu/score.c
	gcc -c ./src/menu/score.c -g
	
fct.o: ./src/func/fct.c
	gcc -c ./src/func/fct.c -g

