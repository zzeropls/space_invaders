#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

#define display_c al_map_rgb(230, 0, 150)
#define text_c al_map_rgb(255, 255, 255)
#define color_theme al_map_rgb(25, 250, 0)
#define color1 al_map_rgb(165, 0, 255)
#define color2 al_map_rgb(255, 0, 255)
#define color3 al_map_rgb(255, 0, 0)
#define color4 al_map_rgb(250, 255, 0)

#define START -1
#define PLAYING 0 
#define DEFEAT1 1
#define DEFEAT2 2
#define VICTORY 3

const int fps = 100;
const int sounds_n = 3;
const int screen_w = 850;
const int screen_h = 700;
const int floor_h = 80;
const int text_size = 36;
const float shot_h = 20;

//================================== criando um tipo para cada objeto ==================================//

typedef struct Ship_t {
	ALLEGRO_BITMAP *drawing;
	float x;
	float y;
	float height;
	float width;
	float speed;
	unsigned short left;
	unsigned short right;
} Ship;

typedef struct Shot_t {
	float x;
	float y;
	float speed;
	unsigned short allowed;
	unsigned short visible;
} Shot;

typedef struct Alien_t {
	ALLEGRO_BITMAP *drawing;
	ALLEGRO_COLOR color;
	float x;
	float y;
	float width;
	float height;
	unsigned short life;
} Alien;

//================================== definindo funções auxiliares ==================================//

//inicializa os campos da struct 
void init_ship(Ship *ship) {
	ship->drawing = al_load_bitmap("../assets/imagens/nave.png");
	ship->height = al_get_bitmap_height(ship->drawing);
	ship->width = al_get_bitmap_width(ship->drawing);
	ship->x = screen_w/2;
	ship->y = screen_h - floor_h - ship->height/2;
	ship->left = 0;
	ship->right = 0;
}
//inicializando a matriz de inimigos (cada linha com um tipo diferente de alien)
void init_aliens(Alien alien[4][5]) {
	for(int i=0; i<4; i++) {
		for(int j=0; j<5; j++) {
			switch (i) {
				case 0:
					alien[i][j].drawing = al_load_bitmap("../assets/imagens/alien1.png");
					alien[i][j].color = color1;
					break;
				case 1:
					alien[i][j].drawing = al_load_bitmap("../assets/imagens/alien2.png");
					alien[i][j].color = color2;
					break;
				case 2:
					alien[i][j].drawing = al_load_bitmap("../assets/imagens/alien3.png");
					alien[i][j].color = color3;
					break;
				case 3:					
					alien[i][j].drawing = al_load_bitmap("../assets/imagens/alien4.png");
					alien[i][j].color = color4;
					break;
			}			
			alien[i][j].height = al_get_bitmap_height(alien[i][j].drawing);
			alien[i][j].width = al_get_bitmap_width(alien[i][j].drawing);
			alien[i][j].life = 1;
			alien[i][j].x = (j==0) ?  0 : alien[i][j-1].x + 30 + alien[i][j-1].width;
			alien[i][j].y = (i==0) ?  50 : alien[i-1][j].y + 30 + alien[i-1][j].height;
		}
	}
}
//inicializa a posição do tiro
void init_shot(Shot *shot, Ship ship) {
	shot->x = ship.x;
	shot->y = ship.y - shot_h;
	shot->visible = 0;
	shot->allowed = 1;
}
//desenhando o cenário e o texto da tela inicial
void draw_starting_scenario(ALLEGRO_BITMAP *starting_background, ALLEGRO_FONT *font) {
	al_draw_bitmap(starting_background, 0, 0, 0);

	al_draw_text (font,
				  color_theme, 
				  screen_w/2, 
				  375 + text_size/2, 
				  ALLEGRO_ALIGN_CENTER,
				  "FACIL");
	al_draw_text (font,
				  color_theme, 
				  screen_w/2, 
				  460 + text_size/2, 
				  ALLEGRO_ALIGN_CENTER,
				  "MEDIO");
	al_draw_text (font,
				  color_theme, 
				  screen_w/2, 
				  545 + text_size/2, 
				  ALLEGRO_ALIGN_CENTER,
				  "DIFICIL");
}
//desenha o cenário (estático)
void draw_scenario(ALLEGRO_BITMAP *background) {
	al_draw_bitmap(background, 0, 0, 0);
	al_draw_line(       0, screen_h - floor_h,
				 screen_w, screen_h - floor_h, 
				 color_theme, 
				 4.5);
}
//exibe a pontuaçao atual na tela
void draw_score(ALLEGRO_FONT *font, int score) {
	al_draw_textf (font,
				   text_c, 
				   20, 
				   5 + (text_size/2), 
				   ALLEGRO_ALIGN_LEFT,
				   "score: %d",
				   score);
}
//atualiza e exibe a nave na tela
void draw_ship(Ship *ship) {
	//caso a tecla 'a' (e apenas ela) tenha sido pressionada e os limites da tela não foram atingidos
	if(ship->left && ship->right == 0 && (ship->x >= ship->width/2 + 20) )
		ship->x -= ship->speed;
	//caso a tecla 'd' (e apenas ela) tenha sido pressionada e os limites da tela não foram atingidos
	if(ship->right && ship->left == 0 && (ship->x <= (screen_w - (ship->width/2) - 20)) )
		ship->x += ship->speed;

	al_draw_tinted_bitmap(ship->drawing,
						  color_theme,
				  		  ship->x - (ship->width/2),
				 	 	  ship->y,
				 		  0);
	
}
//converte o valor recebido pelo contador em segundos para min:seg
void sec_to_min(int *sec, int *min, int count) {
	*min = count / (fps*60);
	*sec = (count / fps) - (*min*60);
}
//exibe o tempo de jogo na tela
void draw_clock(ALLEGRO_FONT *font, int sec, int min) {
	al_draw_textf (font,
				   text_c, 
				   screen_w - 20, 
				   5 + (text_size/2), 
				   ALLEGRO_ALIGN_RIGHT,
				   "%02d:%02d",
				   min,
				   sec);
}
//desenha o tiro caso ele ainda seja valido (esteja dentro do limite vertical da tela)
//caso contrario, a variavel shot.visible indica que o tiro acabou (não é mais visível)
void draw_shot(Shot *shot) {
	if((shot->y - shot->speed) > 0) {
		shot->y -= shot->speed;
		al_draw_line(shot->x, shot->y + shot_h,
					 shot->x, shot->y,
					 color_theme,
					 3);
	} else {
		shot->visible = 0;
	}
}
//verifica se algum alien chegou no limite horizontal da tela (ou seja, deve descer e mudar de direçao)
int aliens_down(Alien alien[4][5], float alien_speed) {
	for(int i=0; i<4; i++) 
		for(int j=0; j<5; j++) 
			if(alien[i][j].life == 1) 
				if((alien[i][j].x + alien[i][j].width + alien_speed >= screen_w)||(alien[i][j].x + alien_speed <= 0))
					return 1;
	return 0;
}
//desenha a matriz de inimigos em movimento
//caso alguma condição de fim de jogo seja atinjida, define o tipo de final de jogo
void draw_aliens(Alien alien[4][5], float *alien_speed, Ship ship, Shot *shot, int *type_of_ending, int *score) {
	int down = aliens_down(alien, *alien_speed);

	if(down)
		*alien_speed *= -1;

	for(int i=0; i<4; i++) {
		for(int j=0; j<5; j++) {
			if(alien[i][j].life == 1)  {

				//caso algum tiro esteja percorrendo a tela, verifica se ele atingiu o alienígena
				//em caso afirmativo, elimina o alienígena do jogo
				if(shot->visible == 1 && (alien[i][j].y + alien[i][j].height >= shot->y) && (alien[i][j].y <= shot->y) && (alien[i][j].x <= shot->x) && (alien[i][j].x + alien[i][j].width >= shot->x)) {
					shot->visible = 0;
					alien[i][j].life = 0;
					al_destroy_bitmap(alien[i][j].drawing);
					*score += 1;
					continue;
				}

				if(down) 
					alien[i][j].y += 40;
				
				alien[i][j].x += *alien_speed;

				//desenhando aliens na posição atual
				al_draw_tinted_bitmap(alien[i][j].drawing,
									  alien[i][j].color,
									  alien[i][j].x,
									  alien[i][j].y,
									  0);

				//calculando as distâncias entre o alien e a nave
				float dist_x, dist_y;
				dist_y = ship.y - alien[i][j].y - alien[i][j].height;
				//se o alien estiver à direita da nave
				if(alien[i][j].x >= (ship.x + ship.width/2))
					dist_x = alien[i][j].x - (ship.x + ship.width/2);
				else
					dist_x = (ship.x - ship.width/2) - (alien[i][j].x + alien[i][j].width);

				//caso o alienígena tenha tocado o solo, fim de jogo
				if(alien[i][j].y >= screen_h - floor_h - alien[i][j].height) 
					*type_of_ending = DEFEAT1; // vitória dos alienígenas
				//caso o alienígena esteja muito próximo da nave, fim de jogo
				else if((dist_x <= 0) && (dist_y <= 25)) 
					*type_of_ending = DEFEAT2; // vitória dos alienígenas
			}
		}
	}
	//caso todos os alienígenas tenham sido derrotados, fim de jogo
	if(*score == 20) {
		*type_of_ending = VICTORY; // vitória do jogador
	}
} 
//armazena recorde nas variáveis de recorde
//retorna 1 se hover novo recorde e 0 caso contrário 
int get_new_record(int sec, int min, int score, int *sec_r, int *min_r, int *score_r) {
	FILE *file = fopen("../record.txt", "r");
	fscanf(file, "%d %d %d", sec_r, min_r, score_r);
	fclose(file);
	//se a pontuação atual for maior que o último recorde
	if(score > *score_r) {
		*sec_r = sec;
		*min_r = min;
		*score_r = score;
		return 1;

	//se as pontuações atual e recorde são iguais, mas o tempo atual for menor que o recorde
	} else if(score == *score_r && ( (min < *min_r) || ((min == *min_r)&&(sec < *sec_r)) )) {
		*sec_r = sec;
		*min_r = min;
		return 1;
	}
	return 0;
}
//denenha o cenário da tela final
void draw_ending_scenario(ALLEGRO_BITMAP *ending_background) {
	al_draw_bitmap(ending_background, 0, 0, 0);

	al_draw_line(screen_w/2, screen_h/2,
				 screen_w/2, screen_h/2 + 170, 
				 text_c, 
				 1.75);
}
//exibe o texto da tela final
void draw_ending_text(ALLEGRO_FONT *text, ALLEGRO_FONT *title, ALLEGRO_FONT *subtitle, int game_status) {
	al_draw_text (title,
				  text_c, 
				  screen_w/2, 
				  screen_h/6 - 50, 
				  ALLEGRO_ALIGN_CENTER,
				  "FIM DE JOGO");

	char *status, *cause;
	switch(game_status) {
		case DEFEAT1:
			status = "VOCE PERDEU!";
			cause = "Os alienigenas tocaram o solo.";
			break;
		case DEFEAT2:
			status = "VOCE PERDEU!";
			cause = "Os alienigenas se aproximaram demais da nave.";
			break;
		case VICTORY:
			status = "VOCE GANHOU!";
			cause = "Todos os alienigenas foram derrotados.";
			break;
	}
	al_draw_text (subtitle,
				  text_c, 
				  screen_w/2, 
				  screen_h/6 + 45, 
				  ALLEGRO_ALIGN_CENTER,
				  status);
	al_draw_text (text,
				  text_c, 
				  screen_w/2, 
				  screen_h/6 + 135, 
				  ALLEGRO_ALIGN_CENTER,
				  cause);
}
//exibe a pontuação/tempo final e os recordes na tela
void draw_ending_score(ALLEGRO_FONT *font, int score, int sec, int min, int sec_r, int min_r, int score_r) {
	//exibindo resultados atuais
	al_draw_textf (font,
				   text_c, 
				   (screen_w/2) - 40, 
				   (screen_h/2) + 30, 
				   ALLEGRO_ALIGN_RIGHT,
				   "pontuacao atual: %d",
				   score);
	al_draw_textf (font,
				   text_c, 
				   (screen_w/2) - 40, 
				   (screen_h/2) + 100, 
				   ALLEGRO_ALIGN_RIGHT,
				   "tempo atual: %02d:%02d",
				   min,
				   sec);

	//exibindo resultados recorde
	al_draw_textf (font,
				   text_c, 
				   (screen_w/2) + 40, 
				   (screen_h/2) + 30, 
				   ALLEGRO_ALIGN_LEFT,
				   "pontuacao recorde: %d",
				   score_r);
	al_draw_textf (font,
				   text_c, 
				   (screen_w/2) + 40, 
				   (screen_h/2) + 100, 
				   ALLEGRO_ALIGN_LEFT,
				   "tempo recorde: %02d:%02d",
				   min_r,
				   sec_r);
}

//destroi o bitmap associado a cada alien vivo
void destroy_aliens(Alien alien[4][5]) {
	for(int i=0; i<4; i++) 
		for(int j=0; j<5; j++) 
			if(alien[i][j].life == 1)
				al_destroy_bitmap(alien[i][j].drawing);
} 
//destroi as trilhas sonoras
void destroy_sound(ALLEGRO_SAMPLE *soundtrack[], ALLEGRO_SAMPLE_INSTANCE *soundtrack_i[]) {
	for (int i = 0; i < sounds_n; i++) {
		al_stop_sample_instance(soundtrack_i[i]);
		al_set_sample(soundtrack_i[i], NULL);
		al_destroy_sample(soundtrack[i]);
		al_destroy_sample_instance(soundtrack_i[i]);
	}
}
//================================== iniciando função main  ==================================//

int main() {
	ALLEGRO_DISPLAY *display = NULL;
	ALLEGRO_EVENT_QUEUE *queue = NULL;
	ALLEGRO_TIMER *timer = NULL;
	ALLEGRO_TIMER *timer2 = NULL;
	ALLEGRO_BITMAP *background = NULL, *ending_background = NULL, *starting_background;
	ALLEGRO_SAMPLE *soundtrack[3] = {NULL};
	ALLEGRO_SAMPLE_INSTANCE *soundtrack_i[3] = {NULL};

//================================== rotinas de inicialização ==================================//

	//inicializa o Allegro
	if(!al_init()) {
		fprintf(stderr, "failed to initialize allegro!\n");
		return -1;
	}
	
    //inicializa o módulo de primitivas do Allegro
    if(!al_init_primitives_addon()){
		fprintf(stderr, "failed to initialize primitives!\n");
        return -1;
    }	

	//cria um temporizador que incrementa uma unidade a cada 1.0/FPS segundos
    timer = al_create_timer(1.0 / (float)fps);
    //criando temporizador para contar de 1 em 1 segundo
    timer2 = al_create_timer(1);
    if(!timer || !timer2) {
		fprintf(stderr, "failed to create timer!\n");
		return -1;
	}
	
	//instala o teclado
	if(!al_install_keyboard()) {
		fprintf(stderr, "failed to install keyboard!\n");
		return -1;
	}
	
	//instala o mouse
	if(!al_install_mouse()) {
		fprintf(stderr, "failed to initialize mouse!\n");
		return -1;
	}

	//inicializa o modulo que permite carregar imagens no jogo
	if(!al_init_image_addon()){
		fprintf(stderr, "failed to initialize image module!\n");
		return -1;
	}

//================================== criando fontes para os textos ==================================//

	//inicializa o modulo allegro que carrega as fontes
	al_init_font_addon();

	//inicializa o modulo allegro que entende arquivos tff de fontes
	if(!al_init_ttf_addon()) {
		fprintf(stderr, "failed to load tff font module!\n");
		return -1;
	}
	
	//carrega o arquivo arial.ttf da fonte Arial e define que sera usado o tamanho text_size
    ALLEGRO_FONT *arial = al_load_ttf_font("../assets/fontes/arial.ttf", text_size, 0);   
	if(arial == NULL) {
		fprintf(stderr, "font file does (arial) not exist or cannot be accessed!\n");
	}
	ALLEGRO_FONT *title = al_load_ttf_font("../assets/fontes/arial.ttf", 72, 0);
	if(arial == NULL) {
		fprintf(stderr, "font file (title) does not exist or cannot be accessed!\n");
	}
	ALLEGRO_FONT *subtitle = al_load_ttf_font("../assets/fontes/arial.ttf", 48, 0); 
	if(arial == NULL) {
		fprintf(stderr, "font file (subtitle) does not exist or cannot be accessed!\n");
	}

//================================== criando janela e backgrounds ==================================//

	//cria uma tela com dimensoes de screen_w, screen_h pixels
	display = al_create_display(screen_w, screen_h);
	if(!display) {
		fprintf(stderr, "failed to create display!\n");
		al_destroy_timer(timer);
		return -1;
	}
	//definindo o título da janela
	al_set_window_title(display, "Space Invaders");

	//definindo icon da janela
	al_set_display_icon(display, al_load_bitmap("../assets/imagens/icon.png"));

	//definindo background da tela inicial
	starting_background = al_load_bitmap("../assets/imagens/starting_background.png");

	//definindo background do jogo
	background = al_load_bitmap("../assets/imagens/background.png");

	//definindo background da tela final
	ending_background = al_load_bitmap("../assets/imagens/ending_background.png");

//================================== instalando e inicializando audio ==================================//

	//instalando audio
	if(!al_install_audio()){
		fprintf(stderr, "failed to initialize audio subsystem!\n");
		return -1;
	}
	al_init_acodec_addon();

	//reserva n canais de som
	al_reserve_samples(sounds_n);

	for (int i = 0; i < sounds_n; i++) {
	    char *filename;
	    switch(i) {
	    	case 0:
	    		filename = "../assets/audio/soundtrack.ogg";
	    		break;
	  		case 1:
	     		filename = "../assets/audio/ending_soundtrack.wav";
	     		break;
	    	case 2:
	    		filename = "../assets/audio/death_sound.ogg";
	    		break;
	    }
	    //carregando arquivo de áudio
	    soundtrack[i] = al_load_sample(filename);
	    if (!soundtrack[i]) {
	    	fprintf(stderr, "Could not load sample from '%s'!\n", filename);
	    	return -1;
	    }
	    //criando instância sonora
	    soundtrack_i[i] = al_create_sample_instance(NULL);
	    if (!soundtrack_i[i]) {
	        fprintf(stderr, "Could not create sample instance from '%s'!\n", filename);
	     	return -1;
	    }
	    if (!al_set_sample(soundtrack_i[i], soundtrack[i])) {
	        fprintf(stderr, "Could not set sample from '%s'!\n", filename);
	     	return -1;
	    }
	    //configurando mixagem para a padrão
	    al_attach_sample_instance_to_mixer(soundtrack_i[i], al_get_default_mixer());
	}
	al_set_sample_instance_gain(soundtrack_i[0], 0.4);
	al_set_sample_instance_playmode(soundtrack_i[0], ALLEGRO_PLAYMODE_LOOP);
	al_set_sample_instance_gain(soundtrack_i[1], 0.4);
	al_set_sample_instance_playmode(soundtrack_i[1], ALLEGRO_PLAYMODE_LOOP);
	al_set_sample_instance_gain(soundtrack_i[2], 0.6);
	al_set_sample_instance_playmode(soundtrack_i[2], ALLEGRO_PLAYMODE_ONCE);

//================================== criando objetos ==================================//

	//criando e inicializando a nave
	Ship ship;
	init_ship(&ship);

	//criando o tiro
	Shot shot;
	//condições para o primeiro tiro
	shot.allowed = 1;
	shot.visible = 0;

	//criando os inimigos
	Alien alien[4][5];
	init_aliens(alien);

//================================== criando fila de enventos ==================================//

 	//cria a fila de eventos
	queue = al_create_event_queue();
	if(!queue) {
		fprintf(stderr, "failed to create event_queue!\n");
		al_destroy_display(display);
		al_destroy_timer(timer);
		al_destroy_bitmap(background);
		return -1;
	}

	//registra na fila os eventos de tela (ex: clicar no X na janela)
	al_register_event_source(queue, al_get_display_event_source(display));
	//registra na fila os eventos de tempo: quando o tempo altera de t para t+1
	al_register_event_source(queue, al_get_timer_event_source(timer));
	//registra na fila os eventos de teclado (ex: pressionar uma tecla)
	al_register_event_source(queue, al_get_keyboard_event_source());
	//registra na fila os eventos de mouse (ex: clicar em um botao do mouse)
	al_register_event_source(queue, al_get_mouse_event_source());  

//================================== iniciando jogo ==================================//

	//variáveis a serem utilizadas no jogo
	int sec=0, min=0, count, game_status = START, score=0, sec_r, min_r, score_r;
	float alien_speed;

	//inicia o temporizador
	al_start_timer(timer);

	while(1) {
		ALLEGRO_EVENT ev;
		//espera por um evento e o armazena na variavel de evento ev
		al_wait_for_event(queue, &ev);

		//se o tipo de evento for o fechamento da tela (clique no x da janela)
		if(ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
			break;
		//================================== tela inicial do jogo ==================================//

		if(game_status == START) {
			if(ev.type == ALLEGRO_EVENT_TIMER) {
				draw_starting_scenario(starting_background, arial);
				al_flip_display();
			} 
			else if(ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && ev.mouse.x <= 600 && ev.mouse.x >= 245) {
				//caso o botão "fácil" seja pressionado
				if(ev.mouse.y <= 430 && ev.mouse.y >= 390) {
					alien_speed = 0.5;
					ship.speed = 2.2;
					shot.speed = 1.5;
					game_status = PLAYING;
				} 
				//caso o botão "médio" seja pressionado
				else if(ev.mouse.y <= 520 && ev.mouse.y >= 475) {
					alien_speed = 0.75;
					ship.speed = 1.5;
					shot.speed = 1.1;
					game_status = PLAYING;
				}
				//caso o botão "difícil" seja pressionado
				else if(ev.mouse.y <= 600 && ev.mouse.y >= 560) {
					alien_speed = 0.85;
					ship.speed = 1;
					shot.speed = 0.85;
					game_status = PLAYING;
				}
			}

		}

		//================================== execução do jogo ==================================//
		//se o jogo tiver iniciado e não finalizado
		else if(game_status == PLAYING) {
			//tocando soundtrack
			al_play_sample_instance(soundtrack_i[0]);

			//se o tipo de evento for um evento do temporizador, ou seja, se o tempo passou de t para t+1
			if(ev.type == ALLEGRO_EVENT_TIMER) {
				draw_scenario(background);
				draw_score(arial, score);
				draw_ship(&ship);

				//verifica se passou 1 segundo
				if((count = al_get_timer_count(timer)) % fps == 0) {
					//calcula o tempo de jogo
					sec_to_min(&sec, &min, count);
				}
				draw_clock(arial, sec, min);
				
				//desenha o tiro caso haja algum a ser desenhado
				if(shot.visible)
					draw_shot(&shot);

				draw_aliens(alien, &alien_speed, ship, &shot, &game_status, &score);

				//atualiza a tela
				al_flip_display();

				//caso alguma condição de fim de jogo seja verdadeira, realiza procedimentos de fim de jogo
				if(game_status != PLAYING) {
					//calculando recorde
					//caso haja novo recorde, armazena os novos valores
					if(get_new_record(sec, min, score, &sec_r, &min_r, &score_r) == 1) {
						FILE *file = fopen("../record.txt", "w");
						fprintf(file, "%d %d %d", sec_r, min_r, score_r);
						fclose(file);
					}
					//interrompendo a trilha sonora
					al_stop_sample_instance(soundtrack_i[0]);
					//tocando efeito de morte
					al_play_sample_instance(soundtrack_i[2]);
					//resetando temporizador
					al_start_timer(timer2);
				}
			//se o evento for o pressionamento de uma tecla
			} else if(ev.type == ALLEGRO_EVENT_KEY_DOWN) {
				switch(ev.keyboard.keycode) {
					case ALLEGRO_KEY_A: 
						ship.left = 1;
						break;
					case ALLEGRO_KEY_D: 
						ship.right = 1;
						break;
					case ALLEGRO_KEY_W:
						//se for permitido atirar (1 tiro por pressionamento da tecla w) e ...
						//... se o tiro anterior não for mais visível
						if(shot.allowed && shot.visible == 0) {
							init_shot(&shot, ship);
							shot.allowed = 0;
							shot.visible = 1;
						}
						break;
				}
			//se o evento for a "liberação" de uma tecla
			} else if(ev.type == ALLEGRO_EVENT_KEY_UP) {
				switch(ev.keyboard.keycode) {
					case ALLEGRO_KEY_A: 
						ship.left = 0;
						break;
					case ALLEGRO_KEY_D: 
						ship.right = 0;
						break;
					case ALLEGRO_KEY_W:
						shot.allowed = 1;
						break;
				}
			}
		}
		//================================== finalização do jogo ==================================//

		//congela a tela por 6 segundos e executa a finalização
		else if(al_get_timer_count(timer2) > 6) { 
			//parando a musica de morte
			al_stop_sample_instance(soundtrack_i[2]);
			//tocando musica final
			al_play_sample_instance(soundtrack_i[1]);

			if(ev.type == ALLEGRO_EVENT_TIMER) {
				draw_ending_scenario(ending_background); 
				draw_ending_text(arial, title, subtitle, game_status);
				draw_ending_score(arial, score, sec, min, sec_r, min_r, score_r);

				al_flip_display();
			}
		}

	}

	//================================== finalizando programa ==================================//
     
	//procedimentos de fim de programa (fecha a tela, limpa a memoria, etc..)

	//caso nem todos os alienígenas tenham sido derrotados
	if(game_status != VICTORY) 
		destroy_aliens(alien);

	destroy_sound(soundtrack, soundtrack_i);
	al_destroy_timer(timer);
	al_destroy_timer(timer2);
	al_destroy_font(arial);
	al_destroy_font(title);
	al_destroy_font(subtitle);
	al_destroy_display(display);
	al_destroy_event_queue(queue);
	al_destroy_bitmap(background);
	al_destroy_bitmap(starting_background);
	al_destroy_bitmap(ending_background);
	al_destroy_bitmap(ship.drawing);
 
	return 0;
}