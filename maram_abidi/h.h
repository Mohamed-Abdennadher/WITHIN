#ifndef collisionparfaite_H_INCLUDED
#define collisionparfaite_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_ttf.h>

 
typedef struct
{
  	SDL_Surface *image_p;
  	SDL_Rect pos_perso;
}personne;

typedef struct  {
    SDL_Surface* textSurface;
    SDL_Rect positionText;
    char txt[20];
    SDL_Color couleurTxt;
    TTF_Font* police;
}Text;


typedef struct
{
    int tempsdebut;
    int mm; 
    int ss;
    Text temps;
    
} Time;
typedef struct 
{	
	SDL_Surface *map ;
	SDL_Rect pos_map;
	SDL_Surface *mini_perso;
	SDL_Rect perso_pos_map;

}map;

	void initialiser_map (map *m,SDL_Surface *screen) ;
	void perso_map(map *m,personne *p,SDL_Surface *screen ,int x);
	void affiche_map(map m, SDL_Surface *screen);
	void incrimenter(int *x);

SDL_Color getpixel(SDL_Surface *psurface,int x,int y);
int collisionparfaite(SDL_Surface *psurface,personne perso);
void collision(SDL_Surface *psurface,personne *perso);


void initialiserperso(personne *p);
void deplacer_perso(personne *p,SDL_Event event);
void afficher_perso(SDL_Surface *screen,personne p);
void free_perso(personne p);



void inittemps(Time *t);
void Timer(int *tempsdebut);
int initTexttime(Text* T);
int loadFonttime(Text* T, char* angelina);
void update_time(Time* T);
void displaytime(Time T,SDL_Surface *screen);
void freeTexttime(Text T); 



#endif
