#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL/SDL.h>
#include <SDL/SDL_image.h> 
#include <SDL/SDL_mixer.h> 
#include <SDL/SDL_ttf.h> 
#include "headers.h"
#include "NPC.h"
#include <time.h>

SDL_Color getPixel(SDL_Surface *surface, int x, int y){
    int bpp = surface->format->BytesPerPixel;
    /* Here p is the address to the pixel we want to retrieve */
    Uint8*p = (Uint8 *)surface->pixels + y * surface->pitch + x * bpp;
    Uint32 new_p = * (Uint32 *) p;
    SDL_Color rgb;
    SDL_GetRGB(new_p, surface->format, &rgb.r, &rgb.g, &rgb.b);
   	return rgb ; 
}

void init_NPC(NPC *npc ,char url[] , int width , int height ,int start_x , int start_y  ){

	//chargement de l'image
	npc->sprite.url=url;
	npc->sprite.img=IMG_Load(url);
	npc->sprite.pos_mask.x=0;
	npc->sprite.pos_mask.y=0;
	npc->sprite.pos_mask.w=width;
	npc->sprite.pos_mask.h=height;
	npc->sprite.pos_screen.x= start_x; 
	npc->sprite.pos_screen.y=start_y;
	
	npc ->direction = 4 ;
	if (npc->sprite.img == NULL) {
	printf("unable to load background image %s \n", SDL_GetError()); return;}
}

int random_dir(){
	srand(time(NULL));
	return ( rand() %4 ); 
}

void animate_NPC(NPC *npc ,int frames){
	npc->sprite.pos_mask.y = npc -> direction *npc->sprite.pos_mask.h;
	if ( npc->sprite.pos_mask.x <  frames*npc->sprite.pos_mask.w - 10 )  npc->sprite.pos_mask.x +=npc->sprite.pos_mask.w ;  //frames is the number of  frames per animation (to be determined)
	else npc->sprite.pos_mask.x =0 ;
}



void move_NPC(NPC *npc  ){
	int pas = 5; 
	switch (npc->direction ){
				case 0 : {
					npc->sprite.pos_screen.x= npc->sprite.pos_screen.x +pas; 
					break ; 
				}
				case 1 : {
					npc->sprite.pos_screen.y= npc->sprite.pos_screen.y +pas; 
					break ; 
				}
				case 2 : {
					npc->sprite.pos_screen.x= npc->sprite.pos_screen.x -pas; 
					break ; 
				}
				case 3: {
					npc->sprite.pos_screen.y= npc->sprite.pos_screen.y-pas; 
					break ; 
				}
				default : break ; 
			}
}

int collision_npc_map(SDL_Surface *pSurface , NPC *npc){
	//contact points
	ContactPoint T[4] ;
	
	T[3].x = npc -> sprite.pos_screen.x  ;
	T[0].x = T[2].x = npc -> sprite.pos_screen.x+ npc -> sprite.pos_mask.w/2 ;
	T[1].x =  npc -> sprite.pos_screen.x  + npc -> sprite.pos_mask.w ;
	
	T[0].y = npc -> sprite.pos_screen.y  ;
	T[1].y = T[3].y = npc -> sprite.pos_screen.y + npc -> sprite.pos_mask.h/2;
	T[2].y = npc -> sprite.pos_screen.y  + npc -> sprite.pos_mask.h;
	
	SDL_Color color ; 
		color = getPixel(pSurface, T[(npc->direction+1)%4].x , T[(npc->direction+1)%4].y) ; 
		if ((color.r >=0 && color.r <10 && color.g >=0&& color.g <10  && color.b>=0 && color.b <10) || (npc->direction == 2 && T[3].x ==0) ||  (npc->direction == 3 && T[0].y ==0) ||  (npc->direction == 1 && T[2].y ==SCREEN_H ) ||  (npc->direction == 0 && T[1].y ==SCREEN_W )   ) {
			return 1;
		}else return 0;
}

int collision_caracter_npc (Personne perso  , NPC npc){
	if ((perso.posScreen.x + perso.posSprite.w < npc.sprite.pos_screen.x) || (perso.posScreen.x >  npc.sprite.pos_screen.x + npc.sprite.pos_mask.w) || (perso.posScreen.y + perso.posSprite.h< npc.sprite.pos_screen.y) || (perso.posScreen.y >  npc.sprite.pos_screen.y +  npc.sprite.pos_mask.h )) return 0 ;
	else return 1 ;
}

void random_movement(SDL_Surface *screen , NPC *npc){
	int collision ;
		npc -> direction =	random_dir() ; 
		collision =  collision_npc_map(screen , npc);
		if (collision) npc -> direction = 4;
		printf("direction = %d \n", npc -> direction );
}


void chase (SDL_Surface *screen ,ContactPoint car_center_point  , NPC * npc ){

	ContactPoint npc_center_point;
	npc_center_point.x = npc->sprite.pos_screen.x + npc->sprite.pos_mask.w/2 ;
	npc_center_point.y = npc->sprite.pos_screen.y + npc-> sprite.pos_mask.h/2 ;
	
	if ((npc_center_point.x < car_center_point.x+ 25 && npc_center_point.x > car_center_point.x - 25 ) || (collision_npc_map(screen , npc))){
		if (npc_center_point.y < car_center_point.y) npc->direction = 1;
		else {
		if (npc_center_point.y > car_center_point.y +10)npc->direction = 3 ; 
		else npc->direction = 4;
		}
	}else {
		if (npc_center_point.x < car_center_point.x-25) npc->direction = 0;
		else npc->direction = 2;
	}
}



//assuming  caracter has the same shit as an npc
void watch_caracter(SDL_Surface *screen,Personne caracter , NPC *npc , int zone){
	//making npc's proximity box 
	ContactPoint T[4] ;
	
	T[3].x = npc -> sprite.pos_screen.x  - zone;
	T[0].x = T[2].x = npc -> sprite.pos_screen.x+ npc -> sprite.pos_mask.w/2 ;
	T[1].x =  npc -> sprite.pos_screen.x  + npc -> sprite.pos_mask.w +zone ;
	
	T[0].y = npc -> sprite.pos_screen.y  -zone ;
	T[1].y = T[3].y = npc -> sprite.pos_screen.y + npc -> sprite.pos_mask.h/2;
	T[2].y = npc -> sprite.pos_screen.y  + npc -> sprite.pos_mask.h +zone;
	
	
	
	ContactPoint car_center_point ;
	car_center_point.x = caracter.posScreen.x + caracter.posSprite.w/2 ;
	car_center_point.y = caracter.posScreen.y + caracter.posSprite.h/2 ;
	
	if ((car_center_point.x < T[1].x && car_center_point.x > T[3].x ) && (car_center_point.y < T[2].y && car_center_point.y > T[0].y)) 
	chase(screen ,car_center_point , npc); 
	else npc ->direction = 4;
}


void afficher_perso(SDL_Surface *screen,Personne p)
{	
	SDL_BlitSurface(p.sprite,&p.posSprite,screen,&p.posScreen);
}
		
void render_NPC(SDL_Surface *screen, NPC *npc,int frames){
	move_NPC (npc);
	//animate_NPC(npc,frames);

	//Coller et Afficher l'image du back dans screen
	SDL_BlitSurface (npc->sprite.img,&(npc->sprite.pos_mask), screen, &(npc->sprite.pos_screen));
}

void free_NPC (NPC npc){
	SDL_FreeSurface (npc.sprite.img);
}

