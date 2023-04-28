#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../func/headers.h"

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>


int menu(SDL_Surface *screen) {
	
	image T[5];
	image  play , play_a , load , load_a , settings , settings_a , exit , exit_a;
	Mix_Music *music;
	Mix_Chunk *mus;
	text texte;
	SDL_Event event;
	
	int quit = 0;

	int running =1;
	int now=0 ;
	int ex=0;
	int fps =17;
	int dt =0;
	//initiation
	init_animation_BG(T , 5, "assets/images/bg_menu");
	
	init_BTN(&play, "assets/icons/Play.png") ;
	init_BTN(&load , "assets/icons/Load.png" );
	init_BTN(&settings, "assets/icons/Settings.png");
	init_BTN(&exit, "assets/icons/Exit.png" );
	
	init_BTN(&play_a, "assets/icons/Play_active.png" );
	init_BTN(&load_a , "assets/icons/Load_active.png" );
	init_BTN(&settings_a, "assets/icons/Settings_active.png" );
	init_BTN(&exit_a, "assets/icons/Exit_active.png" );


	init_TEXT (&texte,"WITHIN",490,  240, "assets/fonts/carved.ttf" ,200 , 3,12 ,59);
	init_AUDIO(music , "assets/music/bg_music.mp3") ;
	
	//boucle de menu
	while (running && !quit){
		//fps management
		now = SDL_GetTicks();
		dt  = now - ex ;
		if (dt >fps){
		//affichege
			render_animation_BG(T , 5 ,now ,5000,  screen);
			
		
			render_BTN(screen,&play,237 ,58 , 100, SCREEN_H * 55/100);
			render_BTN(screen, &load,236 ,55 , 100,(SCREEN_H * 60/100)+60 );
			render_BTN(screen, &settings, 236, 55 , 100 , (SCREEN_H * 60/100)+120 );
			render_BTN(screen, &exit, 236, 55 , 100 ,(SCREEN_H * 60/100)+180);
			
			if (now%5000<200) render_TEXT (screen,texte );
			if (now %5000 < 40) init_SFX (mus , "assets/music/thunder1.wav" , 20);
		
			//managing events
			while (SDL_PollEvent(&event)){
				switch(event.type){
					case SDL_QUIT: {
						running = 0;
						break;
					}
					case SDL_MOUSEBUTTONDOWN :{
						if (BTN_clicked(event , settings)){
							quit=  settings_page(screen); 
						}
						if (BTN_clicked(event , play)){
							quit=  play_page(screen); 
						}
						if (BTN_clicked(event , exit)){
							running = 0; 
						}
						break;
					}
					
					
					case SDL_MOUSEMOTION :{
						if (BTN_hovered ( event , play)){
							init_SFX(mus , "assets/music/BTN_clicked.wav",20);
							render_BTN(screen,&play_a,237 ,58 , 100, SCREEN_H * 55/100);
						}
						if (BTN_hovered ( event , load)){
							init_SFX(mus , "assets/music/BTN_clicked.wav",20);
							render_BTN(screen,&load_a, 236 ,55 , 100,(SCREEN_H * 60/100)+60 );
						}
						if (BTN_hovered ( event , settings)){
							init_SFX(mus , "assets/music/BTN_clicked.wav",20);
							render_BTN(screen,&settings_a, 236, 55 , 100 , (SCREEN_H * 60/100)+120 );
						}
						if (BTN_hovered ( event , exit)){
							init_SFX(mus , "assets/music/BTN_clicked.wav",20);
							render_BTN(screen,&exit_a,236, 55 , 100 ,(SCREEN_H * 60/100)+180);
						}
					
						
						break;
					}
					case SDL_KEYDOWN:{
                            if (event.key.keysym.sym==SDLK_ESCAPE) running=0;
					break;
					}
				}
			}
		}
		else {SDL_Delay(fps-dt);}
		ex= now;
		SDL_Flip (screen); //refresh screen	
	}


	//liberation 
	
	free_animation_BG(T , 6);
	free_IMAGE(play);
	free_IMAGE(load);
	free_IMAGE(settings);
	free_IMAGE(exit);
	
	free_IMAGE(play_a);
	free_IMAGE(load_a);
	free_IMAGE(settings_a);
	free_IMAGE(exit_a);
	

	free_MUSIC(music);
	free_SFX(mus);
	free_TEXT(texte);

	return running;
}
