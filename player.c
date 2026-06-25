#include "player.h"

void inicializar_player(Jogador *player, Tiro tiros[]) {
    player->largura = 40;
    player->altura = 20;
    player->x = (WIDTH - player->largura) / 2.0;
    player->y = HEIGHT - player->altura - 30;
    player->velocidade = 5.0;

    for (int i = 0; i < MAX_TIROS; i++) {
        tiros[i].ativo = false;
        tiros[i].vel_y = 7.0;
        tiros[i].largura = 4;
        tiros[i].altura = 10;
    }
}

void atualizar_player(Jogador *player, Tiro tiros[], bool teclas[], ALLEGRO_SAMPLE *som_tiro) {
    if (teclas[ESQUERDA]) player->x -= player->velocidade;
    if (teclas[DIREITA]) player->x += player->velocidade;

    if (player->x < 0) player->x = 0;
    if (player->x > WIDTH - player->largura) player->x = WIDTH - player->largura;

    for (int i = 0; i < MAX_TIROS; i++) {
        if (tiros[i].ativo) {
            tiros[i].y -= tiros[i].vel_y;
            if (tiros[i].y < 0) tiros[i].ativo = false;
        }
    }
}
