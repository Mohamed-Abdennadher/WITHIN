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
	SDL_Surface* img;
} image;

typedef struct
{
    char *question;
    char *reponse1;
    char *reponse2;
    char *reponse3;
    char *reponse4;
    int reponse_correcte;
} Enigme;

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
void liberer_img(image A);
void afficher(image p, SDL_Surface* screen);
void generer_enigme(Enigme *p,char nomfichier[]);
int obtenir_reponse(SDL_Surface *ecran);
void poser_question(Enigme question, SDL_Surface *ecran);

void movePerso(Personne *p);
void afficherPerso(Personne P,SDL_Surface * screen);
void initPerso(Personne *p, char url[],int Spritex,int Spritey,int Spriteh,int Spritew,int Screenx,int Screeny);



#endif
