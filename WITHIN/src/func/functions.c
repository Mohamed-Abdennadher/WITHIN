#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL/SDL.h>
#include <SDL/SDL_image.h> 
#include <SDL/SDL_mixer.h> 
#include <SDL/SDL_ttf.h> 
#include "headers.h"


//TRAITEMENT DES IMAGES*

void init_animation_BG( image T[] ,int nb_img , char root_url[]){
	char buffer[200];
	char num[3];
		for (int i = 0 ; i <nb_img ; i++){
		strcpy(buffer , root_url);
			sprintf(  num , "%d" ,i );
			strcat(buffer , num);
			strcat(buffer , ".jpg");
			init_BG (&(T[i]), buffer);
	}
}

void render_animation_BG(image T[],int nb_img ,  int time , int hold , SDL_Surface *screen ){
	if (time%hold < 50){
			render_BG(screen , T[1]);	
	}
	else{
		if (time%hold < 100) render_BG(screen , T[2]);	
		else{
			if (time%hold < 150) render_BG(screen , T[3]);	
			else{
				if (time%hold < 200) render_BG(screen , T[4]);	
				else render_BG(screen , T[0]);	
		}
		}
	}
}

void free_animation_BG(image T[], int num){
	for (int i=0 ; i<num; i++){
		free_IMAGE(T[i]);
		free(T);
	}
}





void init_BG (image *imge ,  char url[] ){

	//chargement de l'image

	imge->url= url;
	imge->img = IMG_Load(imge->url);

	if (imge->img == NULL) {
	printf("unable to load background image %s\n", SDL_GetError());
	return;}

	imge->pos_screen.x=0;
	imge->pos_screen.y=0;
	imge->pos_mask.x=1500;
	imge->pos_mask.y=1500;
	imge->pos_mask.h=SCREEN_H;
	imge->pos_mask.w=SCREEN_W;

}
void render_BG(SDL_Surface *screen, image imge){
	SDL_BlitSurface (imge.img,NULL, screen, &imge.pos_screen);
}

//test 
void init_BTN(image *imgbtn ,char url[] ){

	//chargement de l'image
	imgbtn->url=url;
	imgbtn->img=IMG_Load(imgbtn->url);
	if (imgbtn->img == NULL) {
	printf("unable to load background image %s \n", SDL_GetError()); return;}
	
	
}

void render_BTN(SDL_Surface *screen, image *imge , int w , int h , int x ,int y){
	imge->pos_mask.x=0;
	imge->pos_mask.y=0;
	imge->pos_mask.w=w;
	imge->pos_mask.h=h;
	imge->pos_screen.x= x; 
	imge->pos_screen.y= y;
	
	//Coller et Afficher l'image du back dans screen
	SDL_BlitSurface (imge->img,NULL, screen, &(imge->pos_screen));
}

void free_IMAGE (image imge){
	SDL_FreeSurface (imge.img);
}


int BTN_clicked(SDL_Event event , image img){
		if (event.button.button == SDL_BUTTON_LEFT && (event.motion.y >= img.pos_screen.y && event.motion.y <= img.pos_screen.y +img.pos_mask.h ) && (event.motion.x >= img.pos_screen.x && event.motion.x <= img.pos_screen.x + img.pos_mask.w ))  return 1 ;
		else return 0;
}

int BTN_hovered(SDL_Event event , image img){
	if ((event.motion.y >= img.pos_screen.y && event.motion.y <= img.pos_screen.y +img.pos_mask.h ) && (event.motion.x >= img.pos_screen.x && event.motion.x <= img.pos_screen.x +img.pos_mask.w ))  return 1 ; 
	else return 0 ;
}





//*******TRAITEMENT MUSIQUE*******

void init_AUDIO (Mix_Music *music , char url[]){
	//initialiser les fonction audio de SDL mixer
	if (Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024)==-1){ 
		printf("%s", SDL_GetError());
	}
	music=Mix_LoadMUS (url); //chargement de la musique 
	Mix_PlayMusic (music, -1);//jouer la musique
	Mix_VolumeMusic (15);
}



void free_MUSIC(Mix_Music *music){
	Mix_FreeMusic (music);
}


void init_SFX(Mix_Chunk *music , char url[] , int volume){
	Mix_OpenAudio(44100,MIX_DEFAULT_FORMAT,2,2048);
	music = Mix_LoadWAV(url);
	if (music==NULL) printf("%s", SDL_GetError());
	Mix_VolumeChunk(music, volume);
	Mix_PlayChannel ( 1,music, 0);
}



void free_SFX(Mix_Chunk *music){
	Mix_FreeChunk (music);
}



//*****TRAITEMENT TEXTE*******
void init_TEXT( text *txte  ,char text[],int pos_x , int pos_y, char font[] , int size , int r ,int g ,int b){
TTF_Init(); //initialiser SDL_ttf
	txte->police = TTF_OpenFont (font, size);    //chargement d'une police et initialiser la taille
	txte->color_txt.r=r;
	txte->color_txt.g=g;
	txte->color_txt.b=b;
	txte->pos_txt.x=pos_x;
	txte->pos_txt.y=pos_y;
	txte->txt=TTF_RenderText_Blended(txte->police,text, txte->color_txt); //écrire le message "Bienvenu" 
}

void render_TEXT (SDL_Surface *screen, text txte){
	SDL_BlitSurface (txte.txt, NULL, screen, &(txte.pos_txt)); //coller la surface
}


void free_TEXT (text txte){
	TTF_CloseFont (txte.police); //fermer la police
	TTF_Quit(); //arreter la SDL_ttf
}














