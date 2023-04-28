#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>
#include "h.h"

//Image
void init_img(image *image, char url[],int p2x,int p2y,int p1h,int p1w)
{
    image->img= IMG_Load(url);

    if (image->img==NULL)
    {
        printf("Error loading background image %s \n",SDL_GetError());
        return;
    }
    	image->pos1.x=0;
    	image->pos1.y=0;
	image->pos1.h=p1h;
	image->pos1.w=p1w;
	image->pos2.x=p2x;
	image->pos2.y=p2y;
}

void afficher(image p, SDL_Surface *screen)
{
    	SDL_BlitSurface(p.img, NULL, screen, &p.pos2);
}

void init_text(text *A, int px, int py, int ph, int pw, int r, int g, int b)
{
	TTF_Init();
   	 A->font = TTF_OpenFont("./police.ttf", 100);
   	 A->position.x = px;
   	 A->position.y = py;
   	 A->position.h = ph;
   	 A->position.w = pw;
   	 //color
  	 A->textColor.r = r;
  	 A->textColor.g = g;
   	 A->textColor.b = b;
}

void display_text(text t, SDL_Surface *screen, char Text[])
{
    	t.surfaceText = TTF_RenderText_Solid(t.font, Text, t.textColor);
    	SDL_BlitSurface(t.surfaceText, NULL,screen,&t.position);
}

int obtenir_reponse(SDL_Surface *ecran)
{
    SDL_Event event;
    int running = 1;
    int reponse;
    while(running)
    {
        while(SDL_PollEvent(&event))
        {
            switch(event.type)
            {
                case SDL_QUIT:
                    running = 0;
                    break;
                case SDL_KEYDOWN:
                    if(event.key.keysym.sym==SDLK_1)
                    {
                    	reponse=1;
                    running = 0;
		    break;
		    }
		    if(event.key.keysym.sym==SDLK_2)
                    {
                    	reponse=2;
                    running = 0;
		    break;
		    }
  		    if(event.key.keysym.sym==SDLK_3)
                    {
                    	reponse=3;
                    running = 0;
		    break;
		    }
		    if(event.key.keysym.sym==SDLK_4)
                    {
                    	reponse=4;
                    running = 0;
		    break;
		    }

                default:
                break;
            }
        }
    }
    return reponse;
}

int verifier_reponse(Enigme question, int reponse)
{
    if (reponse == question.reponse_correcte)
    {
        return 1;
    }
    else
    {
        return 0;
    }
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

void initPerso(Personne *p, char url[],int Spritex,int Spritey,int Spriteh,int Spritew,int Screenx,int Screeny)
{
	p->sprite=IMG_Load(url);
	if (p->sprite==NULL)
	{
		printf("Error loading background image %s \n",SDL_GetError());
		return;
	}
	p->posSprite.x=Spritex;
	p->posSprite.y=Spritey;
	p->posSprite.w=Spriteh;
	p->posSprite.h=Spritew;
	p->posScreen.x=Screenx;
	p->posScreen.y=Screeny;
}

void afficherPerso(Personne P,SDL_Surface * screen)
{
    	SDL_BlitSurface(P.sprite,&P.posSprite,screen,&P.posScreen);
}


void movePerso(Personne *p)
{

	if (p->direction==1)
	{
		p->posScreen.x=p->posScreen.x+20;
	}
	if (p->direction==0)
	{
		p->posScreen.x=p->posScreen.x-20;
	}

}

void animate(SDL_Surface *screen, enigme *e) {
    int frame = 0;
    char *image_names[3] = {"p1.png", "p2.png", "p3.png"};

    // Load the images into the Enigme struct
    for (int i = 0; i < 3; i++) {
        e->images[i].url = image_names[i];
        e->images[i].img = IMG_Load(image_names[i]);
        e->images[i].pos_img_affiche.x = 200;
        e->images[i].pos_img_affiche.y = 300;
        e->images[i].pos_img_ecran.x = 200;
        e->images[i].pos_img_ecran.y = 200;
    }

    while (frame < 3) {
        // Blit the current image onto the screen
        SDL_BlitSurface(e->images[frame].img, NULL, screen, &e->images[frame].pos_img_ecran);
        SDL_Flip(screen);

        // Wait for some time
        SDL_Delay(1000);

        // Remove the current image from the screen

        // Free the memory allocated for the current image
        SDL_FreeSurface(e->images[frame].img);

        // Move to the next image
        frame++;
    }
}
















