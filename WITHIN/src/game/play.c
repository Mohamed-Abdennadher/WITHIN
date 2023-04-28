#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../func/headers.h"
#include "../func/NPC.h"

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>


int play_page(SDL_Surface *screen) {
	image BG , BG_masked;
	NPC npc;

	SDL_Event event;
	
	int collision_point =-1;
	
	int exit = 0;
	int collision ;

	int running =1;
	int now=0 ;
	int ex=0;
	int fps =5;
	int dt =0;
	//initiation
	init_BG(&BG_masked, "assets/images/test_bg.jpg");
	init_BG(&BG , "assets/images/Map_lvl1.jpg");
	init_NPC (&npc , "assets/images/sprite_test.png" , 32 , 47 , 500,500);
	
	 Personne *perso = malloc(sizeof(Personne));
    perso->sprite = IMG_Load("assets/images/lerion.png");
    if (perso->sprite == NULL)  printf("SDL_Load failed! SDL_Error: %s\n", SDL_GetError());
    perso->posScreen.x = SCREEN_W/2;
    perso->posScreen.y = SCREEN_H/2;
    perso->direction = 0;
    perso->posSprite.x = 0;
    perso->posSprite.y = 0;
    perso->posSprite.h = 50;
    perso->posSprite.w = 50;
    
    
	//boucle de menu
	while (running ){
		//fps management
		now = SDL_GetTicks();
		dt  = now - ex ;
		if (dt >fps){
		
		//logic 
		
		
		
		//affichege
			render_BG(screen,BG_masked);
			//random_movement(screen , &npc);
			
			//render_BG(screen,BG);
			watch_caracter( screen,*perso, &npc ,200);
		collision =  collision_npc_map(screen , &npc);
		if (collision) npc.direction = 4;
			render_NPC( screen, &npc , 3);
			afficher_perso(screen,*perso);
			
		
			//managing events
			SDL_PollEvent(&event);
	switch(event.type)
	{
	case SDL_QUIT: {
						running = 0;
						exit = 1;
						break;
					}
		case SDL_KEYDOWN:
			switch(event.key.keysym.sym)
			{
				case SDLK_UP:
					if (perso->posScreen.y - 5 >= 0)
						perso->posScreen.y = perso->posScreen.y - 10;
					break;
				case SDLK_DOWN:
					if (perso->posScreen.y + 5 <= 1360 - perso->posScreen.h)
						perso->posScreen.y = perso->posScreen.y + 10;
					break;
				case SDLK_RIGHT:
					if (perso->posScreen.x + 5 <= 1360- perso->posScreen.w)
						perso->posScreen.x = perso->posScreen.x + 10;
					break;
				case SDLK_LEFT:
					if (perso->posScreen.x - 5 >= 0)
						perso->posScreen.x = perso->posScreen.x - 10;
					break;
			}
		break;
	}
			
					
				
			
		}
		else {SDL_Delay(fps-dt);}
		ex= now;
		SDL_Flip (screen); //refresh screen	
	}


	//liberation 
	free_IMAGE(BG);
	free_NPC (npc);
	

	return exit;
}
