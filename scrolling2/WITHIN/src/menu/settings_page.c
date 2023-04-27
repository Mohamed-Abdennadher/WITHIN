
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../func/headers.h"

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>



int settings_page(SDL_Surface *screen) {
	
	image BG,  toggle, toggle_a, back, back_a , volume_bar , volume_box , bscore ;
	Mix_Chunk *mus;
	text video_mode , volume  ;
	SDL_Event event;
	ScoreInfo scores[3];
	
	
	int quit = 0;
	int exit = 0 ;
	
	int running =1;
	int toggle_on =0;
	int current_volume =75 ;    // % relative to 100 (max)
	
	
	int now=0 ;
	int ex=0;
	int fps =17;
	int dt =0;
	//initiation
	
	
	
	init_BG(&BG , "assets/images/bg_menu0.jpg");
	init_BTN(&back, "assets/icons/Back.png" );
	init_BTN(&back_a, "assets/icons/Back_active.png");
	
	init_BTN(&toggle, "assets/icons/toggle_red.png");
	init_BTN(&toggle_a, "assets/icons/toggle_green.png" );
	
	init_BTN(&volume_bar, "assets/icons/volume_bar.png");
	init_BTN(&volume_box, "assets/icons/volume_box.png" );
	
	init_BTN(&bscore, "assets/icons/score.png" );
	

	init_TEXT (&video_mode,"Full Screen",SCREEN_W *20/100,  SCREEN_H * 25/100, "assets/fonts/1920font.ttf" ,75 , 164, 164 ,164);
	
	
	init_TEXT (&volume,"Volume",SCREEN_W *20/100, SCREEN_H * 50/100, "assets/fonts/1920font.ttf" ,75, 164,164,164);
	
	
	//boucle de menu
	while (running){
		//fps management
		now = SDL_GetTicks();
		dt  = now - ex ;
		if (dt >fps){
		//affichege
			render_BG(screen,BG);
			
			render_BTN(screen,&bscore, 237 ,58 ,SCREEN_W *50/100- 237/2 , SCREEN_H * 70/100);
			
			render_TEXT (screen,video_mode );
			render_TEXT (screen,volume );
			toggle_on == 0 ? render_BTN(screen,&toggle, 109 ,51 , SCREEN_W *70/100- 100, SCREEN_H * 27/100)  : render_BTN(screen,&toggle_a,109 ,51 , SCREEN_W *70/100- 100, SCREEN_H * 27/100);
			
			render_BTN(screen,&volume_bar,410,23 , SCREEN_W *50/100 , SCREEN_H * 53/100);
			render_BTN(screen,&volume_box,35,35 ,  SCREEN_W *50/100 +volume_bar.pos_mask.w * current_volume/100, SCREEN_H * 53/100-8);
			
			
			render_BTN(screen,&back, 237 ,58 , SCREEN_W *50/100- 237/2, SCREEN_H * 80/100);
			
			
		
			//managing events
			while (SDL_PollEvent(&event)){
				switch(event.type){
					case SDL_QUIT: {
						running = 0;
						exit = 1;
						break;
					}
					case SDL_MOUSEBUTTONDOWN :{
						if (BTN_clicked(event ,back)){
							running = 0 ;
						}
						if (BTN_clicked(event ,toggle)){
							toggle_on = (toggle_on == 0 ? 1 :   0) ;
							 SDL_WM_ToggleFullScreen(screen);
							 init_SFX(mus , "assets/music/BTN_clicked.wav",20);
						}
						if (event.button.button == SDL_BUTTON_LEFT && (event.motion.y >= SCREEN_H * 50/100 +10 && event.motion.y <= SCREEN_H * 50/100 +45 ) && (event.motion.x >=  SCREEN_W *50/100   && event.motion.x <=  SCREEN_W *50/100 +volume_bar.pos_mask.w *10/100 )){
									current_volume = 0;
									Mix_VolumeMusic (0);
						}
						if (event.button.button == SDL_BUTTON_LEFT && (event.motion.y >= SCREEN_H * 50/100 +10 && event.motion.y <= SCREEN_H * 50/100 +45 ) && (event.motion.x >=  SCREEN_W *50/100 +volume_bar.pos_mask.w*10/100  && event.motion.x <=  SCREEN_W *50/100 +volume_bar.pos_mask.w *35/100 )){
									current_volume = 25;
									Mix_VolumeMusic (5);
						}
						if (event.button.button == SDL_BUTTON_LEFT && (event.motion.y >= SCREEN_H * 50/100 +10 && event.motion.y <= SCREEN_H * 50/100 +45 ) && (event.motion.x >=  SCREEN_W *50/100 +volume_bar.pos_mask.w*40/100  && event.motion.x <=  SCREEN_W *50/100 +volume_bar.pos_mask.w *60/100 )){
									current_volume = 50;
									Mix_VolumeMusic (10);
						}
						if (event.button.button == SDL_BUTTON_LEFT && (event.motion.y >= SCREEN_H * 50/100 +10 && event.motion.y <= SCREEN_H * 50/100 +45 ) && (event.motion.x >=  SCREEN_W *50/100 +volume_bar.pos_mask.w*60/100  && event.motion.x <=  SCREEN_W *50/100 +volume_bar.pos_mask.w *80/100 )){
									current_volume = 75;
									Mix_VolumeMusic (15);
						}
						if (event.button.button == SDL_BUTTON_LEFT && (event.motion.y >= SCREEN_H * 50/100 +10 && event.motion.y <= SCREEN_H * 50/100 +45 ) && (event.motion.x >=  SCREEN_W *50/100 +volume_bar.pos_mask.w*80/100  && event.motion.x <=  SCREEN_W *50/100 +volume_bar.pos_mask.w *100/100 )){
									current_volume = 95;
									Mix_VolumeMusic (20);
						}
						
						if (BTN_clicked(event,bscore))
						{
							quit=score(screen);
							
							
						}
						break;
					}
					
					case SDL_MOUSEMOTION :{
						if (BTN_hovered ( event , back)){
							init_SFX(mus , "assets/music/BTN_clicked.wav",20);
							render_BTN(screen,&back_a, 237 ,58 , SCREEN_W *50/100- 237/2, SCREEN_H * 80/100);
						}

						break;
					}
					case SDL_KEYDOWN:{
                            if (event.key.keysym.sym==SDLK_ESCAPE) running=0;
                         
                   			if (event.key.keysym.sym==SDLK_f)
                           {
                                    SDL_WM_ToggleFullScreen(screen);
                            }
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
	free_IMAGE(BG);
	free_IMAGE(back);
	free_IMAGE(back_a);
	free_IMAGE(bscore);
	free_IMAGE(toggle);
	free_IMAGE(toggle_a);
	free_IMAGE(volume_bar);
	free_IMAGE(volume_box);
	
	
	
	free_TEXT(video_mode);
	free_TEXT(volume);

	return exit;
}
