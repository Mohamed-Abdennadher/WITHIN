#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL/SDL.h>
#include <SDL/SDL_image.h> 
#include <SDL/SDL_mixer.h> 
#include <SDL/SDL_ttf.h> 
#include "headers.h"
#include "NPC.h"


void movePerso(Personne *p)
{

    if (p->direction==0 && p->posScreen.x+500/4 <SCREEN_W)
    {
        p->posScreen.x=p->posScreen.x+20;
    }
    if (p->direction==2)
    {
        p->posScreen.x=p->posScreen.x-20;
    }
    if (p->direction==1 && p->posScreen.y+384/2<SCREEN_H)
    {
    	p->posScreen.y=p->posScreen.y+20;
    }
    if (p->direction==3 )
    {
    	p->posScreen.y=p->posScreen.y-20;
    }

}


void scrolling(Background *fond, int direction, int pas )
{
    switch (direction)
    {
        case 0: // scroll right
            fond->camera_pos.x += pas;
            
            break;
        case 2: // scroll left
            fond->camera_pos.x -= pas;
           
            break;
        default:
            break;
        case 1 : //scroll up
	    fond->camera_pos.y += pas;

            break;
        case 3 : //scroll down 
            fond->camera_pos.y -=pas;
	
            break;
    }
}
	//bg
void initBack(Background *fond, char path[])
{
	    fond->path=path;
	    fond->image = IMG_Load(fond->path);


    SDL_Rect *camera = malloc(sizeof(SDL_Rect));
    if (fond->image == NULL) {
        printf("SDL_Load failed! SDL_Error: %s\n", SDL_GetError());
        //return EXIT_FAILURE;
    }
    
    fond->camera_pos.x=0;
    fond->camera_pos.y=0;
    fond->camera_pos.w =SCREEN_W; 
    fond->camera_pos.h =SCREEN_H; 
 	
}


void afficherBack(Background b, SDL_Surface * screen , int key)
{
	//hud
	if (!key) b.hud = IMG_Load("assets/icons/hud.png");
	else  b.hud = IMG_Load("assets/icons/hud_key.png");
	if (b.hud == NULL) {
		printf("SDL_Load failed! SDL_Error: %s\n", SDL_GetError());
		//return EXIT_FAILURE;
	    }
	    
	    b.camera_pos.x=-50;
	    b.camera_pos.y=-50;
	    b.camera_pos.w =1000; 
	    b.camera_pos.h =1000;
	 

	    // Copy the background image onto the screen
	    SDL_BlitSurface(b.hud, &b.camera_pos, screen, NULL);
	    
	    // Update the screen
	    SDL_Flip(screen);
	    
	    
	    // Free the background image surface
	    SDL_FreeSurface(b.hud);
	    	    
}

	//Animation 
void animerPerso(Personne * p)
{
    if (p->posSprite.x>=200)
    {
        p->posSprite.x=0;
    }
    else
    {
        p->posSprite.x=p->posSprite.x+106;
    }
	p->posSprite.y=p->direction*150;
}


//TRAITEMENT DES IMAGES*

void init_animation_BG( image T[] ,int nb_img , char root_url[]){
	char buffer[200];
	char num[3];
		for (int i = 0 ; i <nb_img ; i++){
		strcpy(buffer , root_url);
			sprintf(  num , "%d" ,i );
			strcat(buffer , num);
			strcat(buffer , ".jpg");
			init_BG (&T[i],buffer);
			
	}
}

void init_animation_back( Background T[] ,int nb_img , char root_url[])
{
	char buffer[200];
	char num[3];
		for (int i = 0 ; i <nb_img ; i++){
		strcpy(buffer , root_url);
			sprintf(  num , "%d" ,i );
			strcat(buffer , num);
			strcat(buffer , ".jpg");
			initBack(&T[i],buffer);
			
	}
}

void render_animation_back(Background T[],int nb_img ,  int time , int hold , SDL_Surface *screen )
{
	if (time%hold < 50)
	{
		render_back(screen , T[1]);	
	}
	else{
		if (time%hold < 100) 
		{render_back(screen , T[2]);}	
		else{
			if (time%hold < 150)
			{ render_back(screen , T[3]);}
			else{
				if (time%hold < 200) 
					{render_back(screen , T[4]);}	
				else { render_back(screen , T[0]);}	
		}
		}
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

void free_animation_back(Background T[], int num){
	for (int i=0 ; i<num; i++){
		free_imgback(T[i]);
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
	imge->pos_mask.x=0;
	imge->pos_mask.y=0;
	imge->pos_mask.h=SCREEN_H;
	imge->pos_mask.w=SCREEN_W;

}
void render_BG(SDL_Surface *screen, image imge){
	SDL_BlitSurface (imge.img,NULL, screen, &imge.pos_screen);
}

void render_back(SDL_Surface *screen, Background fond){
	SDL_BlitSurface(fond.image,&fond.camera_pos ,screen ,NULL);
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

void free_imgback (Background imge){
	SDL_FreeSurface (imge.image);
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

void init_music(Mix_Music *music)
{
	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) == -1)
    	{
        	printf("Sound problem: %s", Mix_GetError());
    	}
   	music = Mix_LoadMUS("assets/music/lvl2.mp3"); //load music
    	if (music == NULL)
    	{
        	printf("Can't load music: %s \n", Mix_GetError());
   	}
    	Mix_PlayMusic(music, -1); //play music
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


//score 

void saveScore(ScoreInfo s, char *fileName) {
    FILE *fp = fopen("score.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%s %d %d\n", s.playerName, s.score, s.temps);
        fclose(fp);
    }
}

void bestScore(char *filename, ScoreInfo trois[]) {
    FILE *fp = fopen("score.txt", "r");
    int i = 0;
    if (fp != NULL) {
        ScoreInfo scores[3];
        char line[100];
        
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (i >= MAX_SCORES) break;
            sscanf(line, "%s %d %d\n", scores[i].playerName, &(scores[i].score), &(scores[i].temps));
            i++;
        }
        fclose(fp);
        int num_scores = i;
        // Sort scores by score and then by temps
        for (i = 0; i < num_scores - 1; i++) {
            for (int j = i + 1; j < num_scores; j++) {
                if (scores[i].score < scores[j].score ||
                    (scores[i].score == scores[j].score && scores[i].temps > scores[j].temps)) {
                    ScoreInfo temp = scores[i];
                    scores[i] = scores[j];
                    scores[j] = temp;
                }
            }
        }
        // Copy the top 3 scores into the trois array
        for (i = 0; i < MAX_SCORES && i < num_scores; i++) {
            trois[i] = scores[i];
	printf("%s %d %d\n",trois[i].playerName, trois[i].score, trois[i].temps);
        }
    }
}

void afficherBest(SDL_Surface *screen, ScoreInfo top3Scores[], text txte[]) {
	  char ch[100];
	  for (int i = 0; i < 3; i++) {
           	sprintf(ch, "%s - %d - %d", top3Scores[i].playerName, top3Scores[i].score, top3Scores[i].temps);
           	TTF_Init(); //initialiser SDL_ttf
           	 init_TEXT(&txte[i], ch, 100,i*100, "assets/fonts/carved.ttf", 24, 255, 255, 255);
           	printf("%s\n",ch);
        } 
}

void init_text(text *A, int px, int py, int ph, int pw, int r, int g, int b)
{
	TTF_Init();
   	 A->police = TTF_OpenFont("assets/fonts/carved.ttf", 100);
   	 A->pos_txt.x = px;
   	 A->pos_txt.y = py;
   	 A->pos_txt.h = ph;
   	 A->pos_txt.w = pw;
   	 //color
  	 A->color_txt.r = r;
  	 A->color_txt.g = g;
   	 A->color_txt.b = b;
}

void display_text(text t, SDL_Surface *screen, char Text[])
{
    	t.txt = TTF_RenderText_Solid(t.police, Text, t.color_txt);
    	SDL_BlitSurface(t.txt, NULL,screen,&t.pos_txt);
}

void generer_enigme(Enigme *p,char nomfichier[])
{

    printf("Le nom du fichier est: %s\n", nomfichier);
    // Ouvre le fichier en lecture seule
    FILE *fichier = fopen(nomfichier, "r");
    if (fichier == NULL) {
        fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", nomfichier);
        exit(EXIT_FAILURE);
    }
    
    // Compte le nombre de questions dans le fichier
    int nb_questions = count_lines(nomfichier);
    int x;
    // Génère un nombre aléatoire entre 1 et le nombre de questions
    srand(time(NULL));
    int num_question;
    do 
    {num_question = rand() % nb_questions + 1;}
    while (num_question % 6 != 0);

    printf("Generated random number: %d\n", num_question);
    // Se replace au début du fichier


    // Récupère l'énigme correspondant à la ligne choisie aléatoirement
    char *ligne = malloc(nb_questions * sizeof(char));
    Enigme question;

    for (int i = 1; i <= num_question; i++) 
{
        if (fgets(ligne, 100, fichier) == NULL) {
            fprintf(stderr, "Erreur lors de la lecture du fichier %s\n", nomfichier);
            exit(EXIT_FAILURE);
        }
	question.question = strdup(ligne);
}



            fgets(ligne, 100, fichier);
            question.question = strdup(ligne);
 printf("Read line %s\n", ligne);
            fgets(ligne, 100, fichier);
            question.reponse1 = strdup(ligne);
 printf("Read line %s\n", ligne);
            fgets(ligne, 100, fichier);
            question.reponse2 = strdup(ligne);
 printf("Read line %s\n", ligne);
            fgets(ligne, 100, fichier);
            question.reponse3 = strdup(ligne);
 printf("Read line %s\n", ligne);	
            fgets(ligne, 100, fichier);
            question.reponse4 = strdup(ligne);
 printf("Read line %s\n", ligne);
	    fscanf(fichier,"%d\n",&x);
	    question.reponse_correcte = x;
 printf("Read int  %d\n", x);	
	


    // Met à jour le pointeur d'énigme passé en paramètre
    *p = question;
    
    // Ferme le fichier et libère la mémoire allouée
    fclose(fichier);
    free(ligne);
}

int count_lines(const char *fichier) 
{
    int lines = 0;
    FILE* file = fopen(fichier, "r");
    if (file == NULL) {
        perror("Erreur lors de l'ouverture du fichierrrrrrr");
        exit(EXIT_FAILURE);
    }
    char c;
    while ((c = fgetc(file)) != EOF) {
        if (c == '\n') {
            lines++;
        }
    }
    fclose(file);
    printf("%d\n",lines);
    return lines;
}











