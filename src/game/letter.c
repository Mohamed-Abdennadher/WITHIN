#include "../func/headers.h"
#include "../func/h.h"
#include "../func/NPC.h"
#include <stdio.h>
#include <stdlib.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h> 


int letter_loop(SDL_Surface *screen)
{
int quit = 0 ;
int running = 1 ; 
 
 image letter ; 
 init_BTN(&letter , "assets/images/letter.png" );

  while (running && !quit) {

        	SDL_Event event;  
		while (SDL_PollEvent(&event)) {
		
			switch (event.type)
		{
		    case SDL_QUIT:
			    running = 0;
			    quit =1;
			    break;
			    
		  
		    case SDL_KEYDOWN:
		    {
			switch (event.key.keysym.sym)
			{
			    case SDLK_ESCAPE:
				    running = 0;
				    break;
	}
	}
	}
	}
	
		render_BTN(screen, &letter , 0 , 0 , SCREEN_W/2 - 1316/2 , SCREEN_H/2 -1061/2);
		
		SDL_Flip(screen);
        
  }
       
        
    // Free the resources and quit SDL
    //free_animation_back(T,4);
    
    SDL_FreeSurface(screen);
     free_IMAGE (letter);
     
     
    return quit;
}



