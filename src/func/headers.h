#ifndef HEADERS_H_ 
#define HEADERS_H_

#include <SDL/SDL.h>
#include <SDL/SDL_image.h> 
#include <SDL/SDL_mixer.h> 
#include <SDL/SDL_ttf.h> 


#define SCREEN_H 1090
#define SCREEN_W 1563


#define BACKGROUND_WIDTH 2048
#define BACKGROUND_HEIGHT 2048

#define SCREEN_BPP 32

#define MAX_SCORES 3 // Maximum number of scores to display

enum MenuState {
    MAIN_MENU,
    SETTINGS_MENU,
    LVL2_MENU,
    SCORE_MENU
};

typedef struct Background
{
    char *path;
    SDL_Surface *image;
    SDL_Surface *hud;
    SDL_Rect camera_pos;
    int direction;
} Background;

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

typedef struct {
    int score;
    int temps;
    char playerName[20];
    SDL_Surface *scoreSurface;
    SDL_Surface *playerNameSurface;
    SDL_Surface *tempsSurface;
    SDL_Rect scorePos;
    SDL_Rect playerNamePos;
    SDL_Rect tempsPos;
} ScoreInfo;


//main pages
	//menu
	int menu(SDL_Surface *screen);
		//play page
		// setting page 
	int settings_page(SDL_Surface *screen);
	int lvl2(SDL_Surface *screen);
	int letter_loop(SDL_Surface *screen);
	int score(SDL_Surface *screen);


void afficherBack(Background b, SDL_Surface * screen ,int key);
void movePerso(Personne * perso);
void scrolling(Background *fond, int direction, int speed );
void initBack(Background * fond,char path[]);
void animerPerso(Personne * p);
//image

void init_BG (image *imge ,  char url[]);
void init_animation_BG( image T[] ,int nb_img , char root_url[]);
void init_animation_back( Background T[] ,int nb_img , char root_url[]);
void init_BTN(image *imgbtn ,char url[] );

void render_animation_back(Background T[],int nb_img ,  int time , int hold , SDL_Surface *screen );
void render_animation_BG(image T[],int nb_img ,  int time , int hold , SDL_Surface *screen );
void render_back(SDL_Surface *screen, Background fond);
void render_BG(SDL_Surface *screen, image imge);
void render_BTN(SDL_Surface *screen, image *imge , int w , int h , int x ,int y);
void render_back(SDL_Surface *screen, Background imge);

int BTN_clicked(SDL_Event event , image img);
int BTN_hovered(SDL_Event event , image img);

void free_IMAGE(image imge);
void free_animation_back(Background T[], int num);
void free_imgback (Background imge);
void free_animation_BG (image T[] , int num);
//audio
void init_AUDIO (Mix_Music *music , char url[]);
void init_music(Mix_Music *music);
void free_MUSIC (Mix_Music *music);

void init_SFX(Mix_Chunk *music , char url[] , int volume);

void free_SFX (Mix_Chunk *music); 

//texte
void init_TEXT( text *txte , char text[],int pos_x , int pos_y, char font[] , int size , int r ,int g ,int b);
void render_TEXT (SDL_Surface *screen, text txte); 
void free_TEXT(text txte);

//score
void saveScore(ScoreInfo s, char *fileName) ;
void bestScore(char *filename, ScoreInfo trois[]);
void afficherBest(SDL_Surface *screen, ScoreInfo top3Scores[], text txte[]) ;


void init_text(text *A, int px, int py, int ph, int pw, int r, int g, int b);
void display_text(text t, SDL_Surface *screen, char Text[]);
void generer_enigme(Enigme *p,char nomfichier[]);
int count_lines(const char *fichier) ;

#endif
