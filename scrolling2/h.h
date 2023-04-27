#ifndef HEAD_H
#define HEAD_H

//screen dimention 
#define SCREEN_H 1090
#define SCREEN_W 1000
//bg image dimension 

#define BACKGROUND_WIDTH 2048
#define BACKGROUND_HEIGHT 2048

#define SCREEN_BPP 32
#include "../func/headers.h"
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h> 

enum MenuState {
    MAIN_MENU,
    SETTINGS_MENU,
    LVL2_MENU
};

typedef struct Background
{
    char *path;
    SDL_Surface *image;
    SDL_Surface *hud;
    SDL_Rect camera_pos;
    int direction;
} Background;


typedef struct {
    SDL_Surface *sprite;
    SDL_Rect posScreen;
    SDL_Rect posSprite;
    int direction; // 0 for right, 1 for left
} Personne;

typedef struct{
	char *url;
	SDL_Surface *img;
	SDL_Rect pos_mask; //partie de l'image qui doit etre affichée 
	SDL_Rect pos_screen; // position de l'image par rapport l'écran 			
}image;

typedef struct{
	SDL_Surface *txt;
	SDL_Rect pos_txt;
	SDL_Colour color_txt; 
	TTF_Font *police;
}text;

//Menu 
int lvl2(SDL_Surface *screen);
//int settings_page(SDL_Surface *screen);
//int menu(SDL_Surface *screen);
void afficherBack(Background b, SDL_Surface * screen);
void movePerso(Personne * perso);
void scrolling(Background *fond, int direction, int speed);
void initBack(Background * fond,char path[]);
/*void init_music(Mix_Music *music);

void init_BTN(image *imgbtn ,char url[] );
void render_BTN(SDL_Surface *screen, image *imge , int w , int h , int x ,int y);
int BTN_clicked(SDL_Event event , image img);
void free_IMAGE (image imge);

void init_TEXT( text *txte  ,char text[],int pos_x , int pos_y, char font[] , int size , int r ,int g ,int b);
void render_TEXT (SDL_Surface *screen, text txte);
void free_TEXT (text txte);
int BTN_hovered(SDL_Event event , image img);
void init_SFX(Mix_Chunk *music , char url[] , int volume);
void init_BG (image *imge ,  char url[] );
void render_BG(SDL_Surface *screen, image imge);
void animerPerso(Personne * p);

void init_animation_BG( image T[] ,int nb_img , char root_url[]);
void render_animation_BG(image T[],int nb_img ,  int time , int hold , SDL_Surface *screen );
void free_animation_BG(image T[], int num);*/
#endif
