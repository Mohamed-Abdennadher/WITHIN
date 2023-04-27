#include<stdio.h>
#include"SDL/SDL.h"
#include<SDL/SDL_image.h>
#include<SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>

#include <string.h>
#include"h.h"
int main()
{	
		int continuer=1;
		int x2=0;
	SDL_Surface *screen,*backg,*backgm;
	SDL_Rect backg_pos,backgm_pos;
	
	SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER);

	screen=SDL_SetVideoMode(1360,1360,32,SDL_HWSURFACE|SDL_DOUBLEBUF);
	if(screen==NULL)
	{
		printf("unable to set video mode:%s\n",SDL_GetError());
		return 1;
	}
	
	
	backg = IMG_Load("/home/lilaine/lot4-minimapnoxo/maram_abidi/assets/images/backgg1.bmp");
	backg_pos.x = 0;
	backg_pos.y = 0;
	backgm = IMG_Load("/home/lilaine/lot4-minimapnoxo/maram_abidi/assets/images/mapMasque.bmp");
	backgm_pos.x = 0;
	backgm_pos.y = 0;
	


	Time temps;
	map m;
	personne p;
	
	inittemps(&temps);
	initialiser_map (&m,screen) ;
	initialiserperso(&p);
	
	SDL_Event event;
	
	while (continuer)
	{	
	SDL_PollEvent(&event);
	switch(event.type)
        {

        case SDL_QUIT:
            continuer=0;
            break;
        case SDL_KEYUP:
        {break;
        }
            switch(event.key.keysym.sym)
            {
           

	
	    
	}}	
		
                collision(backgm,&p);
		update_time(&temps);
		deplacer_perso(&p,event);
                 incrimenter(&x2);
		perso_map(&m,&p,screen,x2);
		SDL_BlitSurface(backg,NULL,screen,&backg_pos);
		
		displaytime(temps,screen);
		
		affiche_map(m,screen);
		afficher_perso(screen,p);
		SDL_Flip(screen);

	}

	freeTexttime(temps.temps);
	SDL_FreeSurface(backg);
        SDL_FreeSurface(backgm);
        free_perso(p);
	SDL_Quit();

	return 1;
}
