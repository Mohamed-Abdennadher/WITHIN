#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>
#include "h.h"
 
//SDL_GetCursor change the image of the cursor

//variables
SDL_Surface * screen=NULL;
image bg;
SDL_Event event;
Enigme p;
int x;
int rightt;
text t,question,r1,r2,r3,r4,right,wrong;
Personne per;
int left_arrow_down;
int right_arrow_down;

int main()
{	
	int running=1;
	//init SDL

	if (SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO)!=0)

    	{
        	printf("can't initialize SDL : %s\n",SDL_GetError());
        	return 1;
   	}

	SDL_WM_SetCaption("Within",NULL);

	screen=SDL_SetVideoMode(1536,1090,32,SDL_SWSURFACE | SDL_SRCALPHA | SDL_DOUBLEBUF |  SDL_RESIZABLE);	
	init_img(&bg, "./bg.jpg",0,0,0,0);
	//boucle

	generer_enigme(&p,"file.txt");
	init_text(&right,500,200,0,0,0,0,0);
	init_text(&wrong,600,200,0,0,0,0,0);
	init_text(&question,100,200,0,0,0,0,0);
	init_text(&r1,100,300,0,0,0,0,0);
	init_text(&r2,100,400,0,0,0,0,0);
	init_text(&r3,100,500,0,0,0,0,0);
	init_text(&r4,100,600,0,0,0,0,0);


	initPerso(&per,"./Lerion5.png",0,0,50,50,90,463);
    	while (running)
    	{
		afficher(bg,screen);
		afficherPerso(per,screen);
		while(SDL_PollEvent(&event))
		{
		        switch(event.type)
		        {
		           	case SDL_QUIT:
		            	running=0;
		          	break;
						
				case SDL_KEYDOWN:
		            	if (event.key.keysym.sym==SDLK_ESCAPE)
		            	{
		            	    running=0;
		            	}
				if (event.key.keysym.sym==SDLK_f)
		           	{
		            	    	SDL_WM_ToggleFullScreen(screen);
		            	}
				if (event.key.keysym.sym==SDLK_RIGHT)
				{
					right_arrow_down=1;
				}
				if (event.key.keysym.sym==SDLK_LEFT)
				{
					left_arrow_down=1;
				}
				if (event.key.keysym.sym==SDLK_a)
		           	{
					int s=1;
					while (s)
					{
						afficher(bg,screen);
						display_text(question,screen,p.question);
						display_text(r1,screen,p.reponse1);
						display_text(r2,screen,p.reponse2);
						display_text(r3,screen,p.reponse3);
						display_text(r4,screen,p.reponse4);
						
						while(SDL_PollEvent(&event))
						{
							switch(event.type)
							{
								case SDL_KEYDOWN:
									if (event.key.keysym.sym==SDLK_p)
									{
										s=0;
									}
									if (event.key.keysym.sym==SDLK_w)
									{
										if (p.reponse_correcte==1)
										{
											rightt=1;
											s=0;
										}
										else
										{
											rightt=2;
											s=0;
										}
		
									}
									if (event.key.keysym.sym==SDLK_x)
									{
										if (p.reponse_correcte==2)
										{
											rightt=1;
											s=0;
										}
										else
										{
											rightt=2;
											s=0;
										}
		
									}		
											
									}
									if (event.key.keysym.sym==SDLK_c)
									{
										if (p.reponse_correcte==3)
										{
											rightt=1;
											s=0;
										}
										else
										{
											rightt=2;
											s=0;
										}		
									}
									if (event.key.keysym.sym==SDLK_v)
									{
										if (p.reponse_correcte==4)
										{
											rightt=1;
											s=0;
										}	
										else
										{
											rightt=2;
											s=0;
										}	
									}
								
							}
						if (left_arrow_down==1)
						{
							per.direction=0;
							movePerso(&per);
							SDL_Delay(100);
						}
						if (right_arrow_down==1)
						{
							per.direction=1;
							movePerso(&per);
							SDL_Delay(100);
						}	
						SDL_Flip(screen);					
					}
						
				}
			}
		if (rightt==1)
		{
			display_text(right,screen,"Right");
		}
		if (rightt==2)
		{
			display_text(wrong,screen,"Wrong");		
		}
		SDL_Flip(screen);
		}

	}
		
    	
	//liberer
	SDL_FreeSurface(per.sprite);
	SDL_FreeSurface(bg.img);
	//quit
	SDL_Quit();


	return 0;
}

