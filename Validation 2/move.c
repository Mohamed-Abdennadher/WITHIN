#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>
#include "h.h"						




afficher(bg,screen);
afficherPerso(p,screen);
if (second_player==1)
{
	afficherPerso(p2,screen);
}

while(SDL_PollEvent(&event))
{
	switch(event.type)
	{
		case SDL_QUIT:
		s=0;
		break; 
											
		case SDL_KEYDOWN:
			if (event.key.keysym.sym==SDLK_p)
			{
   				s=0;
 			}
			if (event.key.keysym.sym==SDLK_a)
   			{
	 		   	second_player=1;
			}
			if (event.key.keysym.sym==SDLK_LEFT)
			{
				left_arrow_down=1;
				posx1=p.posScreen.x;
			}
			if (event.key.keysym.sym==SDLK_RIGHT)
			{
				right_arrow_down=1;
				posx1=p.posScreen.x;
			}
			if (event.key.keysym.sym==SDLK_UP)
			{
				if  ((pos2x1-pos2x2)>300 || ((pos2x2-pos2x1)>300))
					{
						if (left_arrow_down==1 || right_arrow_down==1)
						{
							saut2(&p,&p2,second_player,bg,screen);
						}
						else
						{
							saut_ver2(&p,&p2,second_player,bg,screen);
						}
					}
				else
				{
					if (left_arrow_down==1 || right_arrow_down==1)
					{
						saut2(&p,&p2,second_player,bg,screen);
					}
					else 
					{
						saut_ver2(&p,&p2,second_player,bg,screen);
					}
				}
			}
			if (second_player==1)
				{
					if (event.key.keysym.sym==SDLK_q)
					{
						left_arrow_down2=1;
						pos2x1=p2.posScreen.x;
					}
					if (event.key.keysym.sym==SDLK_d)
					{
						right_arrow_down2=1;
						pos2x1=p2.posScreen.x;
					}
					if (event.key.keysym.sym==SDLK_z)
					{
						if  ((pos2x1-pos2x2)>300 || ((pos2x2-pos2x1)>300))
						{
							if (left_arrow_down2==1 || right_arrow_down2==1)
							{
								saut22(&p,&p2,bg,screen);
							}
							else
							{
								saut_ver22(&p,&p2,bg,screen);
							}
						}
						else
						{
							if (left_arrow_down2==1 || right_arrow_down2==1)
							{
								saut22(&p,&p2,bg,screen);
							}
							else 
							{
								saut_ver22(&p,&p2,bg,screen);
							}
						}
					}
				}
			break;

		case SDL_KEYUP:
			if (event.key.keysym.sym == SDLK_LEFT)
			{
				left_arrow_down=0;
			}
			if (event.key.keysym.sym == SDLK_RIGHT)
			{
				right_arrow_down=0;
			}
			if (event.key.keysym.sym == SDLK_q)
			{
				left_arrow_down2=0;
			}
			if (event.key.keysym.sym == SDLK_d)
			{
				right_arrow_down2=0;
			}
			break;
	}
}
if (left_arrow_down==1)
{
	posx2=p.posScreen.x;
	if ((posx1-posx2)>300)
	{
		p.direction = 0;
		movePerso(&p,i);
		animerPerso(&p);
		SDL_Delay(10);
	}
	else
	{
		p.direction = 0;
		movePerso(&p,i);
		animerPerso(&p);
		SDL_Delay(100);
	}									
}
if (right_arrow_down==1)
{
	posx2=p.posScreen.x;
	if ((posx2-posx1)>300)
	{
		p.direction = 1;
		movePerso(&p,i);
		animerPerso(&p);
		SDL_Delay(10);
	}
	else
	{
		p.direction = 1;
		movePerso(&p,i);
		animerPerso(&p);
		SDL_Delay(100);	
	}								
}
if (left_arrow_down2==1)
{
	posx2=p.posScreen.x;
	if ((pos2x1-pos2x2)>300)
	{
		p2.direction = 0;
		movePerso(&p2,i);
		animerPerso(&p2);
		SDL_Delay(10);
	}
	else
	{
		p2.direction = 0;
		movePerso(&p2,i);
		animerPerso(&p2);
		SDL_Delay(100);
	}	
}
if (right_arrow_down2==1)	
{
	pos2x2=p2.posScreen.x;
	if ((pos2x2-pos2x1)>300)
	{
		p2.direction = 1;
		movePerso(&p2,i);
		animerPerso(&p2);
		SDL_Delay(10);
	}
	else
	{
		p2.direction = 1;
		movePerso(&p2,i);
		animerPerso(&p2);
		SDL_Delay(100);	
	}								
}
								
SDL_Flip(screen);
	
						
