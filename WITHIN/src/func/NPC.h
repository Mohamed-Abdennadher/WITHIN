#ifndef NPC_H_ 
#define NPC_H_
#include <SDL/SDL.h>
#include <SDL/SDL_image.h> 
#include <SDL/SDL_mixer.h> 
#include <SDL/SDL_ttf.h> 
#include "headers.h"

typedef struct {
	image sprite ; 
	int direction ;   // 0-right   1-down  2- left  3- up
}NPC;

typedef struct {
	int x ;
	int y ;
}ContactPoint;

SDL_Color getPixel(SDL_Surface *surface, int x, int y);
void init_NPC(NPC *npc ,char url[] , int width , int height ,int start_x , int start_y );
void render_NPC(SDL_Surface *screen, NPC *npc ,int frames);
void animate_NPC(NPC *npc,int frames);
void move_NPC(NPC *npc  );
void free_NPC (NPC npc);
int collision_npc_map(SDL_Surface *pSurface , NPC * npc);
int collision_caracter_npc (Personne p  , NPC npc);
void random_movement(SDL_Surface *screen , NPC *npc);

void deplacer_perso(Personne *p,SDL_Event event) ; 
// "AI" Shit 
void afficher_perso(SDL_Surface *screen,Personne p);

void chase (SDL_Surface *screen ,ContactPoint car_center_point  , NPC * npc );
void watch_caracter(SDL_Surface *screen , Personne caracter , NPC *npc , int zone); 































#endif
