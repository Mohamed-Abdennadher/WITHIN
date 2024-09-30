#include "../func/headers.h"
#include "../func/h.h"
#include "../func/NPC.h"
#include <stdio.h>
#include <stdlib.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h> 


int lvl2(SDL_Surface *screen)
{
//key 
int key =0 ;

NPC npc;
int collision;
int col_car_npc =0 ; 
init_NPC (&npc , "assets/character/mara.png" , 93 ,148 , 1200,1600);

Mix_Music *music;
Background b;
image imge;
int quit = 0;
Personne p,p2;
//Background T[4];
int now=0 ;
int ex=0;
int fps =1;
int dt =0;
int nb_img=4 ;
image dot;
int rightt;
text wrong,right,question,r1,r2,r3,r4;
Enigme e;
int second_player=0;
	
	
  int x2=0;
	SDL_Surface *backg,*backgm;
	SDL_Rect backg_pos,backgm_pos;

Time temps;
	inittemps(&temps);
map m;


    int running = 1;
    //bg
    Background *fond = malloc(sizeof(Background));
    Background *fond_masked = malloc(sizeof(Background));
    //Background * T = malloc(nb_img * sizeof(Background));
    initBack(fond_masked,"assets/images/map2_masked.jpg");
    initBack(fond,"assets/images/bglvl2.jpg");
    //init_animation_back(T , 4, "assets/images/bg");
    initialiser_map (&m,screen) ;
    //sprite
    Personne *perso = malloc(sizeof(Personne));
    Personne *perso2 = malloc(sizeof(Personne));
    perso->sprite = IMG_Load("assets/character/hero.png");
    perso2->sprite = IMG_Load("assets/character/lerion01.png");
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
    perso->posSprite.h = 150;
    perso->posSprite.w = 110;

    perso2->posScreen.x = 500;
    perso2->posScreen.y = 500;
    perso2->direction = 0;
    perso2->posSprite.x = 0;
    perso2->posSprite.y = 0;
    perso2->posSprite.h = 50;
    perso2->posSprite.w = 50;
    
    

    //init button
    image *imgbtn = malloc(sizeof(image));
    init_BTN(&dot, "assets/icons/dot.png") ;
    
    //sound
    init_music(music);


    while (running && !quit) {
    
    
    
    //fps management
	now = SDL_GetTicks();
	dt  = now - ex ;
	if (dt >fps)
	{
	
	
	
	
    	               // render_animation_back(T,4,now,4000 ,screen);
    	                 render_back(screen,*fond_masked);
    	                 random_movement(screen , &npc);
			
							   render_back(screen,*fond);
    	              
    	                SDL_BlitSurface(perso->sprite, &perso->posSprite, screen, &perso->posScreen);
    	                col_car_npc = collision_caracter_npc ( *perso  , npc);
    	                if (!col_car_npc)  render_NPC( screen, &npc , 3);
    	              
			if (second_player==1)
			{
				SDL_BlitSurface(perso2->sprite, &perso2->posSprite, screen, &perso2->posScreen);
			}    	                
			afficherBack(b,screen , key);
			render_BTN(screen,&dot,237 ,58 , 850, 20);
			

        	SDL_Event event;  
		while (SDL_PollEvent(&event)) {
		
			switch (event.type)
		{
		    case SDL_QUIT:
			    running = 0;
			    quit =1;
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

			    case SDLK_a:
				   int s=1;
				   generer_enigme(&e,"file.txt");
				   init_text(&right,700,300,0,0,255,255,255);
				   init_text(&wrong,700,300,0,0,255,255,255);
				   init_text(&question,100,200,0,0,255,255,255);
				   init_text(&r1,100,300,0,0,255,255,255);
				   init_text(&r2,100,400,0,0,255,255,255);
				   init_text(&r3,100,500,0,0,255,255,255);
				   init_text(&r4,100,600,0,0,255,255,255);
				   while (s)
				   {
					render_back(screen,*fond);
					afficherBack(b,screen , key);
					display_text(question,screen,e.question);
					display_text(r1,screen,e.reponse1);
					display_text(r2,screen,e.reponse2);
					display_text(r3,screen,e.reponse3);
					display_text(r4,screen,e.reponse4);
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
										if (e.reponse_correcte==1)
										{
											rightt=1;
										}
										else
										{
											rightt=2;
										}
		
									}
									if (event.key.keysym.sym==SDLK_x)
									{
										if (e.reponse_correcte==2)
										{
											rightt=1;
										}
										else
										{
											rightt=2;
										}
		
									}		
											
									}
									if (event.key.keysym.sym==SDLK_c)
									{
										if (e.reponse_correcte==3)
										{
											rightt=1;
										}
										else
										{
											rightt=2;
										}		
									}
									if (event.key.keysym.sym==SDLK_v)
									{
										if (e.reponse_correcte==4)
										{
											rightt=1;
											
										}	
										else
										{
											rightt=2;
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
							
						SDL_Flip(screen);					
				   }
			
				    break;

			    case SDLK_m:
			    {
				second_player=1;
				
			    }
			    case SDLK_d:
			    {
				    if (second_player==1)
				    {
					perso2->direction = 0;
					movePerso(perso2);
					animerPerso(perso2);
				    }
				    break;
			    }

			    case SDLK_q:
			    {
				    if (second_player==1)
				    {
					perso2->direction = 1;
					movePerso(perso2);
					animerPerso(perso2);
				    }
				    break;
			    }

			    case SDLK_s:
			    {
				    if (second_player==1)
				    {
					perso2->direction = 2;
					movePerso(perso2);
					animerPerso(perso2);
				    }
				    break;
			    }

			    case SDLK_z:
			    {
				    if (second_player==1)
				    {
					perso2->direction = 3;
					movePerso(perso2);
					animerPerso(perso2);
				    }
				    break;
			    }

			    case SDLK_RIGHT:
			    {
				perso->direction = 0;
				
				
			if ( fond->camera_pos.x < BACKGROUND_WIDTH - SCREEN_W /2 && fond->camera_pos.x + SCREEN_W < BACKGROUND_WIDTH && perso->posScreen.x >= SCREEN_W/2)
				{
				    scrolling(fond, perso->direction, 20);
				      scrolling(fond_masked, perso->direction, 20);
				    npc.sprite.pos_screen.x -= 20; 
				    animerPerso(perso);
				}
				else{
					movePerso(perso);
					animerPerso(perso);
				}
				break;
			    }
			    case SDLK_LEFT:
			    {
				perso->direction = 2;
				if (fond->camera_pos.x > 0 && perso->posScreen.x <= SCREEN_W/2 )
				{
				    scrolling(fond, perso->direction, 20);
				    scrolling(fond_masked, perso->direction, 20);
				    npc.sprite.pos_screen.x += 20; 
				    animerPerso(perso);
				}
				else 
				{
					movePerso(perso);
					animerPerso(perso);
				}
				break;
			    }
			    case SDLK_DOWN:
			    {
			    	perso->direction = 1;
			    	
				if (perso->posScreen.y < BACKGROUND_HEIGHT- SCREEN_H/2  && fond->camera_pos.y < BACKGROUND_HEIGHT/1.75 && perso->posScreen.y >= SCREEN_H/2 - 50)
				{
				    scrolling(fond, perso->direction, 20 );
				    scrolling(fond_masked, perso->direction, 20);
				    npc.sprite.pos_screen.y -= 20; 
				    animerPerso(perso);
				}
				else
				{
					movePerso(perso);
					animerPerso(perso);
				}
				break;
			    }
			    case SDLK_UP:
			    {
			    perso->direction = 3;
			    
				if (fond->camera_pos.y > 0 && perso->posScreen.y <= SCREEN_H/2 -50 )
				{
				    scrolling(fond, perso->direction, 20 );
				    scrolling(fond_masked, perso->direction, 20);
				     npc.sprite.pos_screen.y += 20; 
				    animerPerso(perso);
				}
				else {
					movePerso(perso);
					animerPerso(perso);
				}
				break;
			    }
			}
			break;
		    }
		}
	}
	
	//printf("pos camera = %d %d  ; pos_perso = %d %d \n" , fond ->camera_pos.x, fond->camera_pos.y , perso->posScreen.x, perso->posScreen.y);
	if (fond ->camera_pos.x == 500  &&  (fond->camera_pos.y >=1120 && fond->camera_pos.y <=1180 )&& (perso->posScreen.x >=1081 && perso->posScreen.x >=1150 )&&( perso->posScreen.y <=510  && perso->posScreen.y >= 480)) {
	quit = letter_loop(screen);
	key = 1 ; 
	perso->posScreen.x =1100;
	}
		//collision(backgm,&p);
		update_time(&temps);
         incrimenter(&x2);
		perso_map(&m,&p,screen,x2);
		SDL_BlitSurface(backg,NULL,screen,&backg_pos);
		
		displaytime(temps,screen);
		
		affiche_map(m,screen);
		
		
		
	
	
   }


		else {SDL_Delay(fps-dt);}
		ex= now;
		SDL_Flip(screen);
        
  }
       
        
    // Free the resources and quit SDL
    //free_animation_back(T,4);
    SDL_FreeSurface(perso->sprite);
    SDL_FreeSurface(screen);
    SDL_FreeSurface(p.sprite);
        SDL_FreeSurface(fond->image);
    free (fond);
    free(perso);
    free(imgbtn);
    free_MUSIC(music);
    
    
    return quit;
}



