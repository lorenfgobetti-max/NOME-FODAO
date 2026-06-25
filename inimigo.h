#ifndef INIMIGO_H
#define INIMIGO_H

#include <stdbool.h>
#include "player.h" // Necessário por causa do struct Jogador nas colisões

#define LIMITE_MAX_INIMIGOS 30
#define MAX_TIROS_INIMIGOS 15

typedef struct {
    float x;
    float y;
    float vel_x;
    float vel_y;
    int largura;
    int altura;
    bool ativo;
    bool surgiu;

    int tipo; //0 = vermelho, 1 = azul, 2 = roxo

    int tiros_restantes; //importantes pro azul
    int intervalo_rajada;

    int sprite;
} Inimigo;

//Modulo liberável do chefao azul (TALVEZ APAGAR E REFAZER PELO STRUCT INIMIGO)
typedef struct {
    float x;
    float y;
    float vel_y;
    float vel_x;
    int largura;
    int altura;
    int vida;
    bool ativo;
    bool solto;       // True se o chefe chegou a 1/3 da vida e o módulo desgeledou
    int cooldown_tiro;// Tempo entre os tiros que ele dá direto no jogador
} ModuloGrande;

typedef struct {
    float x;
    float y;
    float vel_x;
    int largura;
    int altura;
    int vida;
    bool ativo;

    int cooldown_tiro_comum;
    int cooldown_carregamento; //COOLDOWN - CARREGAMENTO - RAIO ATIVO - COOLDOWN
    int tempo_raio_ativo;
    int tempo_carregamento;
    bool raio_carregando;
    bool raio_ligado;

    int tipo;               // 1 ou 2
    int disparos_rajada;
    int cooldown_rajada;

    ModuloGrande mod_esquerdo;
    ModuloGrande mod_direito;
} Chefao;

void inicializar_inimigos(Inimigo inimigos[], Tiro tiros_inimigos[], int *inimigos_lancados, int *cooldown_spawn, int *cooldown_tiro);
void atualizar_inimigos(Inimigo inimigos[], Tiro tiros_inimigos[], int inimigos_nesta_fase, int *inimigos_lancados, int *cooldown_spawn, int *cooldown_tiro, Jogador *player, Tiro tiros[], bool *game_over, bool *vitoria, ALLEGRO_SAMPLE *som_explosao, int max_tiros_inimigos, int nfase);

void inicializar_chefao(Chefao *chefe, int nfase);
void atualizar_chefao(Chefao *chefe, Tiro tiros[], Tiro tiros_inimigos[], Jogador *player, bool *game_over, bool *vitoria, ALLEGRO_SAMPLE *som_explosao, int nfase);

#endif
