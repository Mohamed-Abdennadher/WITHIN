#include "../func/headers.h"
#include <stdio.h>
#include <stdlib.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h> 


int lvl2(SDL_Surface *screen)
{
Mix_Music *music;
Background b;
image imge;
int quit = 0;
Personne p;
//Background T[4];
int now=0 ;
int ex=0;
int fps =17;
int dt =0;
int nb_img=4 ;
image dot;
	
	
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    // Create the window and set its caption
   //screen=SDL_SetVideoMode(920,582,32,SDL_SWSURFACE | SDL_SRCALPHA | SDL_DOUBLEBUF |  SDL_RESIZABLE);	
   screen =SDL_SetVideoMode(SCREEN_W, SCREEN_H, 32,SDL_SWSURFACE | SDL_DOUBLEBUF);
    if (screen == NULL) {
        printf("SDL_SetVideoMode failed! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }
    //window settings
    screen =SDL_SetVideoMode(SCREEN_W, SCREEN_H, 32,SDL_SWSURFACE | SDL_DOUBLEBUF);
    SDL_WM_SetCaption("Scrolling", NULL);

    int running = 1;
    //bg
    Background *fond = malloc(sizeof(Background));
    image *split = malloc(sizeof(image));
    Background * T = malloc(nb_img * sizeof(Background));
    initBack(fond,"assets/images/bglvl2.jpg");
    init_BG2 (split , "assets/images/bgg.jpg" );
    //init_animation_back(T , 4, "assets/images/bg");
    
    //sprite
    Personne *perso = malloc(sizeof(Personne));
    perso->sprite = IMG_Load("assets/character/lerion0.png");
    if (perso->sprite == NULL) {
        printf("SDL_Load failed! SDL_Error: %s\n", SDL_GetError());
        SDL_FreeSurface(fond->image);
        return EXIT_FAILURE;
    }
    perso->posScreen.x = SCREEN_W/2;
    perso->posScreen.y = SCREEN_H/2;
    perso->direction = 0;
    perso->posSprite.x = 0;
    perso->posSprite.y = 0;
    perso->posSprite.h = 50;
    perso->posSprite.w = 50;
    
    

    //init button
    image *imgbtn = malloc(sizeof(image));
    init_BTN(&dot, "assets/icons/dot.png") ;
    
    //sound
    init_music(music);


    while (running) {
    //fps management
	now = SDL_GetTicks();
	dt  = now - ex ;
	if (dt >fps)
	{
    	                //render_animation_back(T,4,now,4000 ,screen);
    	                render_back(screen,*fond);
    	                render_BG2(screen,*split);
    	                SDL_BlitSurface(perso->sprite, &perso->posSprite, screen, &perso->posScreen);
    	                afficherBack(b,screen);
			render_BTN(screen,&dot,237 ,58 , 850, 20);
			
			
        
        
        	SDL_Event event;  
		while (SDL_PollEvent(&event)) {
		
			switch (event.type)
		{
		    case SDL_QUIT:
			    running = 0;
			    break;
			    
		    case SDL_MOUSEBUTTONDOWN :
			if (BTN_clicked(event ,dot))
			{
				quit=  settings_page(screen); 
			}
		    case SDL_KEYDOWN:
		    {
			switch (event.key.keysym.sym)
			{
			    case SDLK_ESCAPE:
				    running = 0;
				    break;
			    case SDLK_RIGHT:
			    {
				perso->direction = 0;
				
				
			if ( fond->camera_pos.x < BACKGROUND_WIDTH - SCREEN_W /2 && fond->camera_pos.x + SCREEN_W < BACKGROUND_WIDTH && perso->posScreen.x >= SCREEN_W/2)
				{
				    scrolling(fond, perso->direction, 20);
				}
				else{
					movePerso(perso);
					animerPerso(&p);
				}
				break;
			    }
			    case SDLK_LEFT:
			    {
				perso->direction = 1;
				movePerso(perso);
				animerPerso(&p);
				if (fond->camera_pos.x > 0 && perso->posScreen.x <= SCREEN_W/2)
				{
				    scrolling(fond, perso->direction, 20);
				}
				break;
			    }
			    case SDLK_DOWN:
			    {
			    	perso->direction = 2;
			    	
				if (perso->posScreen.y < BACKGROUND_HEIGHT- SCREEN_H/2  && fond->camera_pos.y < BACKGROUND_HEIGHT/1.75 && perso->posScreen.y >= SCREEN_H/2 - 50)
				{
				    scrolling(fond, perso->direction, 20);
				}
				else{
				movePerso(perso);
				animerPerso(&p);
				}
				
				break;
			    }
			    case SDLK_UP:
			    {
			    perso->direction = 3;
			    
				if (fond->camera_pos.y > 0 && perso->posScreen.y <= SCREEN_H/2 -50 )
				{
				    scrolling(fond, perso->direction, 20);
				}
				else {
					movePerso(perso);
					animerPerso(&p);
				}
				break;
			    }
			}
			break;
		    }
		}
	}
   }
		else {SDL_Delay(fps-dt);}
		ex= now;
		SDL_Flip(screen);
        
  }
       
        
    // Free the resources and quit SDL
    free_animation_back(T,4);
    SDL_FreeSurface(perso->sprite);
    SDL_FreeSurface(screen);
    SDL_FreeSurface(p.sprite);
    free(perso);
    free(imgbtn);
    free_MUSIC(music);
    SDL_Quit();
}



