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


void image_animation(back *image)
{
    	char chemin[100], c[2] = "";
    	for (int i = 1; i < 6; i++)
    	{
        	strcpy(chemin, "./Assets/images/bg");
        	sprintf(c, "%d", i);
        	strcat(chemin, c);
        	strcat(chemin, ".jpg");
        	image->img[i-1] = IMG_Load(chemin);
		if (image->img[i-1]==NULL)
		{	printf("Problem in loading image %s\ n",SDL_GetError());
			return;
		}
		
    	}
}

void anim_loop(back bg,SDL_Surface *screen,int i)
{
	for (int j = 0;j < i;j++)
	{
		afficher_anim(bg.img[j],screen);
	}
}

 void btn_hovered(image p,SDL_Surface *screen)
{
	SDL_BlitSurface(p.img,NULL,screen,&p.pos2);
}


void afficher_anim(SDL_Surface *k, SDL_Surface *screen)
{
    	SDL_BlitSurface(k, NULL, screen, NULL);
}

void afficher(image p, SDL_Surface *screen)
{
    	SDL_BlitSurface(p.img, NULL, screen, &p.pos2);
}

void liberer_anim(back imggg)
{
    	SDL_FreeSurface(imggg.img);
}

void liberer_img(image imgg)
{
    	SDL_FreeSurface(imgg.img);
}

//Sounds

void init_music(Mix_Music *music)
{
	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) == -1)
    	{
        	printf("Sound problem: %s", Mix_GetError());
    	}
   	music = Mix_LoadMUS("./Assets/musics/bg_music.mp3"); //load music
    	if (music == NULL)
    	{
        	printf("Can't load music: %s \n", Mix_GetError());
   	}
    	Mix_PlayMusic(music, -1); //play music
}
void init_brief_sound(Mix_Chunk *son,char url[])
{	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) == -1)
    	{
        	printf("brief sound problem: %s \n", Mix_GetError());
    	}
	son=Mix_LoadWAV(url);
   	if (son == NULL)
    	{
        	printf("Can't load brief sound: %s \n", Mix_GetError());
   	}
	Mix_PlayChannel(-1,son,0);
}

void free_sound(Mix_Chunk *son)
{
	Mix_FreeChunk(son);
}


void liberer_music(Mix_Music *music)
{
	Mix_FreeMusic(music);
}

//Text

void init_text(text *A, int px, int py, int ph, int pw, int r, int g, int b)
{
	TTF_Init();
   	 A->font = TTF_OpenFont("./Assets/fonts/CARVEDWOODRegular.ttf", 200);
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

void free_text(text A)

{
	SDL_FreeSurface(A.surfaceText);
}
int position(int x,int y,image img)
{
	if ((y <= img.pos2.y+img.pos1.h && y >=img.pos2.y) && (x <= img.pos2.x+img.pos1.w && x >= img.pos2.x)) {

		return 1;
	}
	else {
		return 0;	
	}
}

int Btn_clicked(SDL_Event event,image bt)
{
	if ((event.button.button == SDL_BUTTON_LEFT) && (event.motion.y <= bt.pos2.y+bt.pos1.h && event.motion.y >=bt.pos2.y) && (event.motion.x <= bt.pos2.x+bt.pos1.w && event.motion.x >= bt.pos2.x))
	{
		return 1;
	}
	else 
	{
		return 0;		
	}
}



void frame(float delta)
{
	static int i=0;
	i++;
	printf("frame = %d, delta_s=%.4f \n",i,delta);
} 


//animation perso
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

void movePerso(Personne *p,int i)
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
void saut22(Personne *p,Personne *p2,image bg,SDL_Surface * screen)
{
	if (p2->direction==1)
	{
		for (int j=0;j<30;j++)
		{
			p2->posScreen.y=p2->posScreen.y-1;
			p2->posScreen.x=p2->posScreen.x+1;
			afficher(bg,screen);
			afficherPerso(*p2,screen);
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
		for (int j=0;j<30;j++)
		{
			p2->posScreen.y=p2->posScreen.y+1;
			p2->posScreen.x=p2->posScreen.x+1;
			afficher(bg,screen);
			afficherPerso(*p2,screen);
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
			
	}
	else if (p2->direction==0)
	{
		for (int j=0;j<30;j++)
		{
			p2->posScreen.y=p2->posScreen.y-1;
			p2->posScreen.x=p2->posScreen.x-1;
			afficher(bg,screen);
			afficherPerso(*p2,screen);
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
		for (int j=0;j<30;j++)
		{
			p2->posScreen.y=p2->posScreen.y+1;
			p2->posScreen.x=p2->posScreen.x-1;
			afficher(bg,screen);
			afficherPerso(*p2,screen);
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
	}
}

void saut2(Personne *p,Personne *p2,int second,image bg,SDL_Surface * screen)
{
	if (p->direction==1)
	{
		for (int j=0;j<30;j++)
		{
			p->posScreen.y=p->posScreen.y-1;
			p->posScreen.x=p->posScreen.x+1;
			afficher(bg,screen);
			if (second==1)
			{
				afficherPerso(*p2,screen);
			}
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
		for (int j=0;j<30;j++)
		{
			p->posScreen.y=p->posScreen.y+1;
			p->posScreen.x=p->posScreen.x+1;
			afficher(bg,screen);
			if (second==1)
			{
				afficherPerso(*p2,screen);
			}
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
			
	}
	else if (p->direction==0)
	{
		for (int j=0;j<30;j++)
		{
			p->posScreen.y=p->posScreen.y-1;
			p->posScreen.x=p->posScreen.x-1;
			afficher(bg,screen);
			if (second==1)
			{
				afficherPerso(*p2,screen);
			}
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
		for (int j=0;j<30;j++)
		{
			p->posScreen.y=p->posScreen.y+1;
			p->posScreen.x=p->posScreen.x-1;
			afficher(bg,screen);
			if (second==1)
			{
				afficherPerso(*p2,screen);
			}
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
	}
}

void saut(Personne *p,int i)
{

	if (p->direction==1)
	{
		p->posScreen.y=p->posScreen.y-i;
		p->posScreen.x=p->posScreen.x+1;
	}
	else if (p->direction==0)
	{
		p->posScreen.y=p->posScreen.y-i;
		p->posScreen.x=p->posScreen.x-1;
	}

}

void saut_ver22(Personne *p,Personne *p2,image bg,SDL_Surface * screen)
{
	if (p2->direction==1)
	{
		for (int j=0;j<30;j++)
		{
			p2->posScreen.y=p2->posScreen.y-1;
			afficher(bg,screen);
			afficherPerso(*p2,screen);
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
		for (int j=0;j<30;j++)
		{
			p2->posScreen.y=p2->posScreen.y+1;
			afficher(bg,screen);
			afficherPerso(*p2,screen);
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
			
	}
	else if (p2->direction==0)
	{
		for (int j=0;j<30;j++)
		{
			p2->posScreen.y=p2->posScreen.y-1;
			afficher(bg,screen);
			afficherPerso(*p2,screen);
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
		for (int j=0;j<30;j++)
		{
			p2->posScreen.y=p2->posScreen.y+1;
			afficher(bg,screen);
			afficherPerso(*p2,screen);
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
	}
}
void saut_ver2(Personne *p,Personne *p2,int second,image bg,SDL_Surface * screen)
{
	if (p->direction==1)
	{
		for (int j=0;j<30;j++)
		{
			p->posScreen.y=p->posScreen.y-1;
			afficher(bg,screen);
			if (second==1)
			{
				afficherPerso(*p2,screen);
			}
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
		for (int j=0;j<30;j++)
		{
			p->posScreen.y=p->posScreen.y+1;
			afficher(bg,screen);
			if (second==1)
			{
				afficherPerso(*p2,screen);
			}
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
			
	}
	else if (p->direction==0)
	{
		for (int j=0;j<30;j++)
		{
			p->posScreen.y=p->posScreen.y-1;
			afficher(bg,screen);
			if (second==1)
			{
				afficherPerso(*p2,screen);
			}
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
		for (int j=0;j<30;j++)
		{
			p->posScreen.y=p->posScreen.y+1;
			afficher(bg,screen);
			if (second==1)
			{
				afficherPerso(*p2,screen);
			}
			afficherPerso(*p,screen);
			SDL_Flip(screen);
		}
	}
}

void saut_ver(Personne *p,int i)
{
	if (p->direction==1)
	{
		p->posScreen.y=p->posScreen.y-i;

	}
	else if (p->direction==0)
	{
		p->posScreen.y=p->posScreen.y-i;

	}
}

void animerPerso(Personne *p)
{
	if (p->posSprite.x>=p->posSprite.w )
	{
		p->posSprite.x=0;	
	}
	else
	{
		p->posSprite.x=p->posSprite.x+50;
	}
	p->posSprite.y=p->direction * 50;
}








