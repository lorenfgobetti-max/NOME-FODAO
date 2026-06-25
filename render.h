#ifndef RENDER_H
#define RENDER_H

#include <allegro5/allegro_font.h>
#include "player.h"
#include "inimigo.h"

enum ESTADOS { MENU, JOGANDO, PAUSE };

void renderizar_jogo(ALLEGRO_FONT *font, Jogador *player, Inimigo inimigos[], Tiro tiros[], Tiro tiros_inimigos[], int inimigos_nesta_fase, bool game_over, bool vitoria, int estado_atual, int nfase, Chefao *chefe, ALLEGRO_BITMAP *sprite_sheet);

#endif
