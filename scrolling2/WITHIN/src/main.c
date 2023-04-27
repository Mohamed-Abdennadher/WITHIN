#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./func/headers.h"

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>


//GLOBAL VARIABLES
SDL_Surface *screen;

int main (){

	//initiation de l SDL
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER)==-1){
		printf("could not initialize SDL : %s.\n" ,SDL_GetError());
		return -1;
	}
	const  SDL_VideoInfo* info= SDL_GetVideoInfo();

	printf("ecran.w = %d  ,  ecrant.h = %d ",  info ->current_w, info ->current_h);
	
	//reglage de la fenetre
	screen =SDL_SetVideoMode(SCREEN_W, SCREEN_H, 32,SDL_SWSURFACE | SDL_DOUBLEBUF);
	SDL_WM_SetCaption("WITHIN",NULL);

	
 	menu(screen);
		
	printf("shit");

	SDL_Quit();
	return 0;
}


