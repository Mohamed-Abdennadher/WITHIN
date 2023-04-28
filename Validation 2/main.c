#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>
#include "h.h"
 



SDL_Surface * screen=NULL;
SDL_Surface * quit=NULL;
image bg,bt1,bt2,bt3,bt4,bt1a,bt2a,bt3a,bt4a;
SDL_Event event;
Mix_Music *music;
Mix_Chunk *btn_sound;
text t;
Personne p,p2;


int main()
{	

	int running=1;
	int now=0;
	int ex=0;
	Uint32 prev_time = SDL_GetTicks();
	int periodfps=20;//20ms soit fps=50 
	int dt=0;
	float delta_s=0;
	int k=1;
	int check=1;
	int mouseX,mouseY;
	int arrow_down,arrow_up;
	int posx1,posx2,pos2x1,pos2x2;
	int second_player=0;
	int left_arrow_down,right_arrow_down,up_arrow_down,left_arrow_down2,right_arrow_down2,up_arrow_down2;
	int i=0;
	

	//init SDL

	if (SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO)!=0)

    	{
        	printf("can't initialize SDL : %s\n",SDL_GetError());
        	return 1;
   	}

	//bpp?


	const SDL_VideoInfo* pinfo=SDL_GetVideoInfo();
	int ecran_w=pinfo->current_w;
	int ecran_h=pinfo->current_h;
	int bpp=pinfo->vfmt->BitsPerPixel;

	printf("ecran_w=%d, ecran_h=%d,bpp=%d\n",ecran_w,ecran_h,bpp);
	SDL_WM_SetCaption("Within",NULL);


	screen=SDL_SetVideoMode(1536,1090,bpp,SDL_SWSURFACE | SDL_SRCALPHA | SDL_DOUBLEBUF |  SDL_RESIZABLE);	

	
	init_img(&bg, "./Assets/images/bg.jpg",0,0,0,0);
	init_img(&bt1, "./Assets/images/Play.png",60,674,55,92);
	init_img(&bt1a, "./Assets/images/Play_active.png",60,674,55,92);
	init_img(&bt2, "./Assets/images/Load.png",60,780,46,233);
	init_img(&bt2a, "./Assets/images/Load_active.png",60,780,46,233);
	init_img(&bt3, "./Assets/images/Settings.png",60,852,56,154);
	init_img(&bt3a, "./Assets/images/Setting_active.png",60,852,56,154);
	init_img(&bt4, "./Assets/images/Exit.png",60,924,45,78);
	init_img(&bt4a, "./Assets/images/Exit_active.png",60,924,45,78);
	
	//sound
	init_music(music);
	//text
	init_text(&t,483,230,0,0,0,0,0);
	

	//boucle
    	while (running)
    	{
		Uint32 current_time = SDL_GetTicks();
		Uint32 elapsed_time = current_time - prev_time;
		Uint32 mouseState = SDL_GetMouseState(&mouseX, &mouseY);
		prev_time = current_time;
		now=SDL_GetTicks();
		dt=now -ex;
		afficher(bg,screen);
		afficher(bt1,screen);
		afficher(bt2,screen);
		afficher(bt3,screen);
		afficher(bt4,screen);
		SDL_Delay(100);

		//display text
		display_text(t,screen,"Within");

		//hovering on buttons
		if (position(mouseX,mouseY,bt1)==1)
		{
			if (check==1)
			{
				init_brief_sound(btn_sound, "./Assets/sounds/Btn_sound.wav");
				check=0;
				arrow_up=4;
				arrow_down=2;
			}
			btn_hovered(bt1a,screen);	
		}
		if (position(mouseX,mouseY,bt2)==1)
			{
			if (check==1)
			{
				init_brief_sound(btn_sound, "./Assets/sounds/Btn_sound.wav");
				check=0;
				arrow_up=1;
				arrow_down=3;
			}
			btn_hovered(bt2a,screen);	
		}
		if (position(mouseX,mouseY,bt3)==1)
		{
			if (check==1)
			{
				init_brief_sound(btn_sound, "./Assets/sounds/Btn_sound.wav");
				check=0;
				arrow_up=2;
				arrow_down=4;
			}
			btn_hovered(bt3a,screen);	
		}
		if (position(mouseX,mouseY,bt4)==1)
		{
			if (check==1)
			{
				init_brief_sound(btn_sound, "./Assets/sounds/Btn_sound.wav");
				check=0;
				arrow_up=3;
				arrow_down=1;
			}
			btn_hovered(bt4a,screen);	
			}
		if (position(mouseX,mouseY,bt4)==0 && position(mouseX,mouseY,bt3)==0 && position(mouseX,mouseY,bt2)==0 && position(mouseX,mouseY,bt1)==0)
		{
			check=1;
		}

		while(SDL_PollEvent(&event))
		{
			now=SDL_GetTicks();
			dt=now -ex;
		    	if (elapsed_time > periodfps)
		    	{

				delta_s=dt/1000.0; 

			

		        	switch(event.type)
		        	{
		           		case SDL_QUIT:
		            		running=0;
		          		break;
			   
			
					case SDL_MOUSEBUTTONDOWN:
						
						if (Btn_clicked(event,bt1)==1)
						{
							initPerso(&p,"./Assets/images/Lerion5.png",0,0,50,50,90,463);
							initPerso(&p2,"./Assets/images/Hero.png",0,0,50,50,90,463);
							int s=1;
							while (s)
							{
								afficher(bg,screen);
								afficherPerso(p,screen);
								if (second_player==1)
								{
									afficherPerso(p2,screen);
								}

								while(SDL_PollEvent(&event))
								{
									switch(event.type)
									{
										case SDL_QUIT:
				    							s=0;
				  							break; 
											
										case SDL_KEYDOWN:
										if (event.key.keysym.sym==SDLK_p)
				    						{
				    		   					s=0;
				    						}
										if (event.key.keysym.sym==SDLK_a)
				    						{
				    		   					second_player=1;
				    						}
										if (event.key.keysym.sym==SDLK_LEFT)
										{
											left_arrow_down=1;
											posx1=p.posScreen.x;
										}
										if (event.key.keysym.sym==SDLK_RIGHT)
										{
											right_arrow_down=1;
											posx1=p.posScreen.x;
										}
										if (event.key.keysym.sym==SDLK_UP)
										{
											if  ((pos2x1-pos2x2)>300 || ((pos2x2-pos2x1)>300))
											{
												if (left_arrow_down==1 || right_arrow_down==1)
												{
													saut2(&p,&p2,second_player,bg,screen);
												}
												else
												{
													saut_ver2(&p,&p2,second_player,bg,screen);
												}
											}
											else
											{
												if (left_arrow_down==1 || right_arrow_down==1)
												{
													saut2(&p,&p2,second_player,bg,screen);
												}
												else 
												{
													saut_ver2(&p,&p2,second_player,bg,screen);
												}
											}
										}
										if (second_player==1)
										{
											if (event.key.keysym.sym==SDLK_q)
											{
												left_arrow_down2=1;
												pos2x1=p2.posScreen.x;
											}
											if (event.key.keysym.sym==SDLK_d)
											{
												right_arrow_down2=1;
												pos2x1=p2.posScreen.x;
											}
											if (event.key.keysym.sym==SDLK_z)
											{
												if  ((pos2x1-pos2x2)>300 || ((pos2x2-pos2x1)>300))
												{
													if (left_arrow_down2==1 || right_arrow_down2==1)
													{
														saut22(&p,&p2,bg,screen);
													}
													else
													{
														saut_ver22(&p,&p2,bg,screen);
													}
												}
												else
												{
													if (left_arrow_down2==1 || right_arrow_down2==1)
													{
														saut22(&p,&p2,bg,screen);
													}
													else 
													{
														saut_ver22(&p,&p2,bg,screen);
													}
												}
											}
										}
										break;

										case SDL_KEYUP:
											if (event.key.keysym.sym == SDLK_LEFT)
											{
												left_arrow_down=0;
											}
											if (event.key.keysym.sym == SDLK_RIGHT)
											{
												right_arrow_down=0;
											}
											if (event.key.keysym.sym == SDLK_q)
											{
												left_arrow_down2=0;
											}
											if (event.key.keysym.sym == SDLK_d)
											{
												right_arrow_down2=0;
											}
										break;
									}
								}
								if (left_arrow_down==1)
								{
									posx2=p.posScreen.x;
									if ((posx1-posx2)>300)
									{
										p.direction = 0;
										movePerso(&p,i);
										animerPerso(&p);
										SDL_Delay(10);
									}
									else
									{
										p.direction = 0;
										movePerso(&p,i);
										animerPerso(&p);
										SDL_Delay(100);
									}	
								
								}
								if (right_arrow_down==1)
								{
									posx2=p.posScreen.x;
									if ((posx2-posx1)>300)
									{
										p.direction = 1;
										movePerso(&p,i);
										animerPerso(&p);
										SDL_Delay(10);
									}
									else
									{
										p.direction = 1;
										movePerso(&p,i);
										animerPerso(&p);
										SDL_Delay(100);	
									}								
								}
								if (left_arrow_down2==1)
								{
									posx2=p.posScreen.x;
									if ((pos2x1-pos2x2)>300)
									{
										p2.direction = 0;
										movePerso(&p2,i);
										animerPerso(&p2);
										SDL_Delay(10);
									}
									else
									{
										p2.direction = 0;
										movePerso(&p2,i);
										animerPerso(&p2);
										SDL_Delay(100);
									}	
								
								}
								if (right_arrow_down2==1)
								{
									pos2x2=p2.posScreen.x;
									if ((pos2x2-pos2x1)>300)
									{
										p2.direction = 1;
										movePerso(&p2,i);
										animerPerso(&p2);
										SDL_Delay(10);
									}
									else
									{
										p2.direction = 1;
										movePerso(&p2,i);
										animerPerso(&p2);
										SDL_Delay(100);	
									}								
								}
								
								SDL_Flip(screen);
							}
							SDL_FreeSurface(p.sprite);
							SDL_FreeSurface(p2.sprite);
							
						}
						second_player=0;
						
						if (Btn_clicked(event,bt3)==1)
						{
							int s=1;
							while (s)
							{
								afficher(bg,screen);
								while(SDL_PollEvent(&event))
								{
									switch(event.type)
									{
										case SDL_QUIT:
				    							s=0;
				  							break; 
											
										case SDL_KEYDOWN:
										if (event.key.keysym.sym==SDLK_p)
				    						{
				    		   					s=0;
				    						}
										break;
									}
								}
								SDL_Flip(screen);
							}
						}
					break;

		           		case SDL_KEYDOWN:
		            		if (event.key.keysym.sym==SDLK_ESCAPE)
		            		{
		            		    running=0;
		            		}
					if (event.key.keysym.sym==SDLK_f)
		           		{
		            	    		SDL_WM_ToggleFullScreen(screen);
		            		}
					if (event.key.keysym.sym==SDLK_k)
					{
						if (Mix_VolumeMusic(-1)==0)
						{
							Mix_VolumeMusic(128);
						}
						else
						{
							Mix_VolumeMusic(0);
						}							
					}
					if (event.key.keysym.sym==SDLK_DOWN)
					{
						if (arrow_down==4)
						{
							btn_hovered(bt4a,screen);
							arrow_down=1;	
							arrow_up=3;		
						}
						else if (arrow_down==3)
						{
							btn_hovered(bt3a,screen);
							arrow_down=4;	
							arrow_up=2;		
							
						}
						else if (arrow_down==2)
						{
							btn_hovered(bt2a,screen);
							arrow_down=3;	
							arrow_up=1;			
						}
						else if (arrow_down==1)
						{
							btn_hovered(bt1a,screen);
							arrow_down=2;
							arrow_up=4;		
						}
					}
					if (event.key.keysym.sym==SDLK_UP)
					{
						if (arrow_up==1)
						{
							btn_hovered(bt1a,screen);
							arrow_up=4;
							arrow_down=2;	
						}
						else if (arrow_up==2)
						{
							btn_hovered(bt2a,screen);
							arrow_up=1;
							arrow_down=3;	
							
						}
						else if (arrow_up==3)
						{
							btn_hovered(bt3a,screen);
							arrow_up=2;	
							arrow_down=4;	
						}
						else if (arrow_up==4)
						{
							btn_hovered(bt4a,screen);
							arrow_up=3;
							arrow_down=1;		
						}
					}


		            		break;

		            		default:

		            		break;
		        	}
		        	ex=now;	
			}
		    	else 
			{
				SDL_Delay(periodfps - elapsed_time);
			}
		}
		SDL_Flip(screen);
    	}

	liberer_img(bg);
	liberer_img(bt1);
	liberer_img(bt2);
	liberer_img(bt3);
	liberer_img(bt4);
	SDL_FreeSurface(p.sprite);

	liberer_music(music);
	liberer_music(btn_sound);

	free_text(t);

	SDL_Quit();


	return 0;

	}

