#ifndef FUNCTIONS_H_
#define FUNCTIONS_H_

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h> 
#include <SDL/SDL_ttf.h> 

#define SCREEN_H 1090
#define SCREEN_W 1536 

typedef struct {

	char *url;
	SDL_Rect pos1; 
	SDL_Rect pos2;
	SDL_Surface* img[6];
} back;

typedef struct {

	char *url;
	SDL_Rect pos1; 
	SDL_Rect pos2;
	SDL_Surface* img;
} image;

typedef struct {

	char *url;
	SDL_Rect pos1; 
	SDL_Rect pos2;
	SDL_Surface* img[10];
} button;

typedef struct {
	SDL_Rect position;
	TTF_Font *font;
	SDL_Surface *surfaceText;
	SDL_Color textColor;
	char text [50];
} text;

typedef struct {
	SDL_Surface *sprite;
	SDL_Rect posScreen;
	SDL_Rect posSprite;
	int direction; //0: droite 1:gauche
}Personne;


//image
void init_img(image* backg, char url[],int p2x,int p2y,int p1h,int p1w);
void image_animation(back *img);

void btn_hovered(image p,SDL_Surface *screen);
int Btn_clicked(SDL_Event event,image bt4);

//void initBTN(image* bt1, char url[]);
void afficher_anim(SDL_Surface *k,SDL_Surface *screenn);
void anim_loop(back bg,SDL_Surface *screen,int i);
void liberer_anim(back B);
void liberer_img(image A);
void afficher(image p, SDL_Surface* screen);

//sounds
void init_music(Mix_Music* music);
void init_brief_sound(Mix_Chunk *son,char url[]);
void liberer_music(Mix_Music* music);
void free_sound(Mix_Chunk *son);

//text
void init_text(text *t,int px,int py,int ph,int pw,int r,int g,int b);
void display_text(text t,SDL_Surface *screen,char Text[]);
void free_text(text A);


//perso
void initPerso(Personne *p,char url[],int Spritex,int Spritey,int Spriteh,int Spritew,int Screenx,int Screeny);
void movePerso(Personne *p,int i);
void saut(Personne *P,int i);
void animerPerso(Personne *p);
void afficherPerso(Personne P,SDL_Surface * screen);
void saut2(Personne *p,Personne *p2,int second,image bg,SDL_Surface * screen);
void saut22(Personne *p,Personne *p2,image bg,SDL_Surface * screen);

void frame(float delta);

#endif
