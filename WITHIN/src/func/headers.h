#ifndef HEADERS_H_ 
#define HEADERS_H_
#include <SDL/SDL.h>
#include <SDL/SDL_image.h> 
#include <SDL/SDL_mixer.h> 
#include <SDL/SDL_ttf.h> 
#define SCREEN_H 1090
#define SCREEN_W 1536 


enum MenuState {
    MAIN_MENU,
    SETTINGS_MENU
};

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


//main pages
	//menu
	int menu(SDL_Surface *screen);
		//play page
		int play_page(SDL_Surface *screen) ; 


//main pages
	//menu
	int menu(SDL_Surface *screen);
		//play page
		// setting page 
	int settings_page(SDL_Surface *screen);
	
	int play_page(SDL_Surface *screen);


//image

void init_BG (image *imge ,  char url[]);
void render_BG(SDL_Surface *screen, image imge);

void init_animation_BG( image T[] ,int nb_img , char root_url[]);
void render_animation_BG(image T[],int nb_img ,  int time , int hold , SDL_Surface *screen );
void free_animation_BG (image T[] , int num);

void init_BTN(image *imgbtn ,char url[] );
void render_BTN(SDL_Surface *screen, image *imge , int w , int h , int x ,int y);




int BTN_clicked(SDL_Event event , image img);
int BTN_hovered(SDL_Event event , image img);




void free_IMAGE(image imge);

//audio
void init_AUDIO (Mix_Music *music , char url[]);
void free_MUSIC (Mix_Music *music);

void init_SFX(Mix_Chunk *music , char url[] , int volume);

void free_SFX (Mix_Chunk *music); 

//texte
void init_TEXT( text *txte , char text[],int pos_x , int pos_y, char font[] , int size , int r ,int g ,int b);
void render_TEXT (SDL_Surface *screen, text txte); 
void free_TEXT(text txte);


#endif
