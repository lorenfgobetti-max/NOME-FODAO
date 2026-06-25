#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_audio.h>

#define WIDTH 640
#define HEIGHT 480
#define MAX_TIROS 5

enum TECLAS { ESQUERDA, DIREITA, ESPACO };

typedef struct {
    float x;
    float y;
    float velocidade;
    int largura;
    int altura;
    int vidas;
} Jogador;

typedef struct {
    float x;
    float y;
    float vel_x;
    float vel_y;
    bool ativo;
    int largura;
    int altura;
} Tiro;

void inicializar_player(Jogador *player, Tiro tiros[]);
void atualizar_player(Jogador *player, Tiro tiros[], bool teclas[], ALLEGRO_SAMPLE *som_tiro);

#endif
