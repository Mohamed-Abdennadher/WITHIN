FLAGS = -w -O2 -lSDL -lSDL_image -lSDL_mixer -lSDL_ttf

within:   functions.o NPC_func.o settings_page.o play.o  menu.o main.o
	gcc  functions.o NPC_func.o settings_page.o play.o  menu.o main.o -o within -g $(FLAGS)
	
	
main.o : ./src/main.c
	gcc -c ./src/main.c -g
	

menu.o : ./src/menu/menu.c
	gcc -c ./src/menu/menu.c -g
	

	
play.o :  ./src/game/play.c
	gcc -c ./src/game/play.c -g
	
settings_page.o :  ./src/menu/settings_page.c
	gcc -c ./src/menu/settings_page.c -g

NPC_func.o : ./src/func/NPC_func.c 
	gcc -c ./src/func/NPC_func.c -g

functions.o : ./src/func/functions.c 
	gcc -c ./src/func/functions.c -g
	

