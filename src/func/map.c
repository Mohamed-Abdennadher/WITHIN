#include "h.h"
#include "headers.h"

void initialiser_map (map *m,SDL_Surface *screen)
{
	m->map=IMG_Load("./assets/images/minimap.png");
	m->pos_map.x = 700;
	m->pos_map.y = 100;
	m->mini_perso=SDL_CreateRGBSurface(SDL_HWSURFACE|SDL_DOUBLEBUF,7,7,32,0,0,0,0);
	SDL_FillRect(m->mini_perso,NULL,SDL_MapRGB(screen->format,255,255,255));
	m->perso_pos_map.x=840;
	m->perso_pos_map.y=240;

}


void perso_map(map *m,Personne *p,SDL_Surface *screen ,int x)
{
	SDL_FillRect(m->mini_perso,NULL,SDL_MapRGB(screen->format,x,x,40));
}



void affiche_map(map m , SDL_Surface *screen)
{
	SDL_BlitSurface(m.map, NULL, screen,&m.pos_map);
	SDL_BlitSurface(m.mini_perso, NULL, screen,&m.perso_pos_map);
}

void incrimenter(int *x)
{if(*x<255)
{
*x=*x+20;
}
else
{
*x=0;
}
}


SDL_Color getpixel(SDL_Surface *pSurface,int x,int y)
{	
	SDL_Color color;
	Uint32 col=0;
	char* pPosition=(char* ) pSurface->pixels;
	pPosition+= (pSurface->pitch * y);
	pPosition+= (pSurface->format->BytesPerPixel *x);
	memcpy(&col ,pPosition ,pSurface->format->BytesPerPixel);
	SDL_GetRGB(col,pSurface->format, &color.r, &color.g, &color.b);
	return (color);
}
int  collisionparfaite(SDL_Surface *psurface,Personne p)
{	
	int tabx[7],taby[7],i;
	SDL_Color color1,color;
	
	color1.r = 0;
	color1.g = 0;
	color1.b = 0; 
	tabx[0]=p.posScreen.x;
	tabx[1]=(p.posScreen.x)+((p.posScreen.w)/2);
	tabx[2]=(p.posScreen.x+p.posScreen.w);
	tabx[3]=p.posScreen.x;
	tabx[4]=p.posScreen.x;
	tabx[5]=(p.posScreen.x)+((p.posScreen.w)/2);
	tabx[6]=(p.posScreen.x+p.posScreen.w);
	tabx[7]=(p.posScreen.x+p.posScreen.w);
	taby[0]=p.posScreen.y;
	taby[1]=p.posScreen.y;
	taby[2]=p.posScreen.y;
	taby[3]=(p.posScreen.y)+((p.posScreen.h)/2);
	taby[4]=(p.posScreen.y+p.posScreen.h);
	taby[5]=(p.posScreen.y+p.posScreen.h);
	taby[6]=(p.posScreen.y+p.posScreen.h);
	taby[7]=(p.posScreen.y)+((p.posScreen.h)/2);
	
	for(i=0;i<8;i++)
	{
	color=getpixel(psurface,tabx[i],taby[i]);
	if(color.r==color1.r && color.b==color1.b && color.g==color1.g)
	{
		return i;

	}
	}
	return 10;
	
}	


void collision(SDL_Surface *psurface,Personne *p)
{  	int i;
	i=collisionparfaite(psurface,*p);

	switch (i)
	{
		case 0 :p->posScreen.y=p->posScreen.y+20;
			break;
		case 1 :p->posScreen.y=p->posScreen.y+20;
			 break;
		case 2 :p->posScreen.y=p->posScreen.y+20;
			break;
		case 3 :p->posScreen.x=p->posScreen.x+20;
			break;
	        case 4 :p->posScreen.y=p->posScreen.y-20;
			break;
		case 5 :p->posScreen.y=p->posScreen.y-50; 
			break;
		case 6 :p->posScreen.y=p->posScreen.y-30; 
			break;
		case 7 :p->posScreen.x=p->posScreen.x-20;
			break;
		

	}
}



void Timer(int *tempsdebut)
{
    
   if( SDL_GetTicks() - *tempsdebut >= 1000 )
    {
        *tempsdebut = SDL_GetTicks() ;
      
      
    }
  
}

void inittemps(Time *t)
{   int test; 
	t->tempsdebut=SDL_GetTicks();
	t->mm=0;
	t->ss=0;
	test=initTexttime(&t->temps);
}

int initTexttime(Text* T)
{ int testload;
    T->couleurTxt.r = 255; 
    T->couleurTxt.g = 255; 
    T->couleurTxt.b = 255;

    strcpy(T->txt,"");
    T->positionText.x = 1250;
    T->positionText.y = 20; 
    testload=loadFonttime(T,"./assets/fonts/1920font.ttf");
    T->textSurface=NULL;
    return testload;   
}

int loadFonttime(Text* T, char* path)
{
    if(TTF_Init() == -1) {
        printf("Erreur d'initialisation de TTF_Init : %s\n", TTF_GetError());
        return -1;
    }
    T->police= TTF_OpenFont(path,40);
    if (T->police == NULL) {
        printf("Unable to load Font: %s\n", SDL_GetError());
        return (-1);
    }
    return (0);
}

void update_time(Time* T)
{   int ts;
    Timer(&T->tempsdebut);
    ts=T->tempsdebut/1000;
    T->mm=ts/60;
    T->ss=ts % 60;
    if(T->mm<10&&T->ss<10)
       sprintf(T->temps.txt,"*** time :0%d:0%d  ***",T->mm,T->ss);
    else if(T->mm<10&&T->ss>10)
        sprintf(T->temps.txt,"*** time :0%d:%d  ***",T->mm,T->ss);
    else if(T->mm>10&&T->ss<10)
          sprintf(T->temps.txt,"*** time :%d:0%d  ***",T->mm,T->ss);
    else
         sprintf(T->temps.txt,"*** time :%d:%d  ***",T->mm,T->ss); 
  
    T->temps.textSurface=TTF_RenderText_Solid(T->temps.police,T->temps.txt,T->temps.couleurTxt);
}

void displaytime(Time T,SDL_Surface *screen)
{
    
     
     SDL_BlitSurface(T.temps.textSurface,NULL,screen,&(T.temps.positionText));

}

void freeTexttime(Text T)
{
    TTF_CloseFont(T.police); 
    TTF_Quit();    
}





