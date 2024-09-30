#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../func/headers.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>

int score(SDL_Surface *screen) 
{
	image back;
	text player, tscore;
	SDL_Event event;
	ScoreInfo scores[3];
	int running = 1;
	int exit = 0 ;
	image BG;



	

	init_BG(&BG , "assets/images/bg_menu0.jpg");
	//init_BTN(&back, "assets/icons/Back.png" );

	// Define a ScoreInfo variable to save the current score
	ScoreInfo currentScore;
	currentScore.score = 100;
	currentScore.temps = 50;
	strcpy(currentScore.playerName, "Player1");

	// Save the current score to file
	saveScore(currentScore, "score.txt");

	// Load the top 3 scores from file and render them on screen
	ScoreInfo top3Scores[3];
	bestScore("score.txt", top3Scores);
	init_TEXT (&player, "Player", SCREEN_W * 20 / 100,  SCREEN_H * 25 / 100, "assets/fonts/1920font.ttf", 75, 164, 164, 164);
	init_TEXT (&tscore, "Score", SCREEN_W * 20 / 100, SCREEN_H * 50 / 100, "assets/fonts/1920font.ttf", 75, 164, 164, 164);
	
	
	text txte[3];
	afficherBest(screen, top3Scores , txte);
	
	
	
        
	  
	  
	
	
	
	
	
	
	

	while (running) {
		// Affichage
		render_BG(screen, BG);
		render_TEXT(screen, player);
		render_TEXT(screen, tscore);
		//render_BTN(screen, &back, 237, 58, SCREEN_W * 50 / 100 - 237 / 2, SCREEN_H * 80 / 100);
		for (int i =0 ;i<3 ;i++){
			render_TEXT (screen, txte[i]);
		}

		while (SDL_PollEvent(&event)) {
			switch(event.type) {
				case SDL_QUIT: {
					running = 0;
					exit = 1;
					break;
				}
				/*case SDL_MOUSEBUTTONDOWN :
				{
					if (BTN_clicked(event ,back))
					{
						running = 0 ;
					}*/
			}
		}SDL_Flip(screen);

	}

	// Free resources and quit SDL and TTF libraries
	SDL_FreeSurface(screen);
	free_IMAGE(BG);
	TTF_Quit();
	SDL_Quit();

	return 0;
    	
}
