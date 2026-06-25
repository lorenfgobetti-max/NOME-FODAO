#include "render.h"
#include <allegro5/allegro_primitives.h>

void renderizar_jogo(ALLEGRO_FONT *font, Jogador *player, Inimigo inimigos[], Tiro tiros[], Tiro tiros_inimigos[], int inimigos_nesta_fase, bool game_over, bool vitoria, int estado_atual, int nfase, Chefao *chefe, ALLEGRO_BITMAP *sprite_sheet) {
    al_clear_to_color(al_map_rgb(10, 10, 20));

    // -------------------------------------------------------------------------
    // 1. DESENHO DA GAMEPLAY BASE
    // Mesmo em pause o jogo fica estatico no fundo
    // -------------------------------------------------------------------------

    // HUD - Centralizado ou alinhado corretamente
    al_draw_textf(font, al_map_rgb(255, 255, 255), 20, 20, ALLEGRO_ALIGN_LEFT, "FASE: %d", nfase);
    al_draw_textf(font, al_map_rgb(255, 50, 50), WIDTH - 20, 20, ALLEGRO_ALIGN_RIGHT, "VIDAS: %d", player->vidas);

    // Texto dinâmico do HUD dependendo da fase
    if (nfase == 4) {
        al_draw_text(font, al_map_rgb(255, 0, 50), WIDTH / 2, 20, ALLEGRO_ALIGN_CENTER, "ALERTA: CHEFAO VERMELHO DETECTADO");
    } else if (nfase == 8) {
        al_draw_text(font, al_map_rgb(0, 162, 255), WIDTH / 2, 20, ALLEGRO_ALIGN_CENTER, "ALERTA: CHEFAO AZUL DETECTADO");
    } else {
        al_draw_textf(font, al_map_rgb(0, 255, 255), WIDTH / 2, 20, ALLEGRO_ALIGN_CENTER, "INIMIGOS NESTA ONDA: %d", inimigos_nesta_fase);
    }

    // Player
    if (!game_over) {
        al_draw_filled_rectangle(player->x, player->y, player->x + player->largura, player->y + player->altura, al_map_rgb(0, 255, 100));
        al_draw_filled_triangle(player->x + (player->largura/2), player->y - 6, player->x + 10, player->y, player->x + player->largura - 10, player->y, al_map_rgb(0, 255, 100));
    }

    // CONDICIONAL DE RENDER: Inimigos normais VS Chefão
    if (nfase == 4 || nfase == 8) {
        // 1. Desenha o Chefão se ele estiver ativo
        if (chefe->ativo) {
            //-----------------
            // CHEFÃO VERMELHO
            //-----------------
            if (nfase == 4) {
                // Corpo principal do Chefe
                al_draw_filled_rectangle(chefe->x, chefe->y, chefe->x + chefe->largura, chefe->y + chefe->altura, al_map_rgb(150, 0, 30));
                al_draw_rectangle(chefe->x, chefe->y, chefe->x + chefe->largura, chefe->y + chefe->altura, al_map_rgb(255, 200, 0), 2);

                // 2. MÓDULOS AMARELOS PEQUENOS (Atiradores de projéteis)
            // Posicionados simetricamente na parte inferior do corpo
            int pos_pequenos[] = {110, 150, 230, 270};
            for(int i = 0; i < 4; i++) {
                al_draw_filled_rectangle(chefe->x + pos_pequenos[i], chefe->y + 80, chefe->x + pos_pequenos[i] + 20, chefe->y + 110, al_map_rgb(255, 215, 0));
                al_draw_rectangle(chefe->x + pos_pequenos[i], chefe->y + 80, chefe->x + pos_pequenos[i] + 20, chefe->y + 110, al_map_rgb(100, 0, 0), 2);
            }

            // 3. MÓDULOS AMARELOS GRANDES (Canhões de Laser)
            // Nas extremidades laterais
            int pos_grandes[] = {40, 330};
            for(int i = 0; i < 2; i++) {
                al_draw_filled_rectangle(chefe->x + pos_grandes[i], chefe->y + 70, chefe->x + pos_grandes[i] + 30, chefe->y + 120, al_map_rgb(255, 215, 0));
                al_draw_rectangle(chefe->x + pos_grandes[i], chefe->y + 70, chefe->x + pos_grandes[i] + 30, chefe->y + 120, al_map_rgb(100, 0, 0), 2);

                // 4. RENDERIZAÇÃO DO RAIO (Se ativo)
                if (chefe->raio_carregando) {
                    al_draw_rectangle(chefe->x + pos_grandes[i] + 5, chefe->y + 120, chefe->x + pos_grandes[i] + 25, HEIGHT + 2, al_map_rgba(0, 255, 255, 220), 2);
                }
                if (chefe->raio_ligado) {
                    // Desenha o feixe de laser descendo até o fim da tela
                    al_draw_filled_rectangle(chefe->x + pos_grandes[i] + 5, chefe->y + 120, chefe->x + pos_grandes[i] + 25, HEIGHT, al_map_rgba(0, 255, 255, 220));
                    // Brilho central do laser
                    al_draw_filled_rectangle(chefe->x + pos_grandes[i] + 12, chefe->y + 120, chefe->x + pos_grandes[i] + 18, HEIGHT, al_map_rgb(255, 255, 255));
                }
            }

                // 5. Barra de vida proporcional (max 25)
                float percentual_vida = (float)chefe->vida / 25.0;
                if (percentual_vida < 0) percentual_vida = 0;

                // Desenha o fundo da barra de vida (cinza escuro) e o preenchimento (vermelho vivo)
                al_draw_filled_rectangle(120, 43, 120 + chefe->largura, 50, al_map_rgb(50, 50, 50));
                al_draw_filled_rectangle(120, 43, 120 + (chefe->largura * percentual_vida), 50, al_map_rgb(255, 0, 0));
            }
            //------------
            // CHEFÃO AZUL
            //------------
            else if (nfase == 8) {
                    // Corpo principal do Chefão Azul
                al_draw_filled_rectangle(chefe->x, chefe->y, chefe->x + chefe->largura, chefe->y + chefe->altura, al_map_rgb(38, 52, 204));
                al_draw_rectangle(chefe->x, chefe->y, chefe->x + chefe->largura, chefe->y + chefe->altura, al_map_rgb(0, 162, 232), 2);

                // Módulos Pequenos (Desenha os 4 quadradinhos na base)
                int pos_pequenos[] = {110, 150, 230, 270};
                for (int p = 0; p < 4; p++) {
                    al_draw_filled_rectangle(chefe->x + pos_pequenos[p], chefe->y + 80, chefe->x + pos_pequenos[p] + 20, chefe->y + 110, al_map_rgb(0, 162, 232));
                    al_draw_rectangle(chefe->x + pos_pequenos[p], chefe->y + 80, chefe->x + pos_pequenos[p] + 20, chefe->y + 110, al_map_rgb(17, 18, 115), 2);
                }

                // Módulos Grandes Laterais (Desenha usando a posição dinâmica deles!)
                // Módulo Esquerdo
                if (chefe->mod_esquerdo.ativo) {
                    al_draw_filled_rectangle(chefe->mod_esquerdo.x, chefe->mod_esquerdo.y, chefe->mod_esquerdo.x + chefe->mod_esquerdo.largura, chefe->mod_esquerdo.y + chefe->mod_esquerdo.altura, al_map_rgb(0, 162, 232));
                    al_draw_rectangle(chefe->mod_esquerdo.x, chefe->mod_esquerdo.y, chefe->mod_esquerdo.x + chefe->mod_esquerdo.largura, chefe->mod_esquerdo.y + chefe->mod_esquerdo.altura, al_map_rgb(17, 18, 115), 2);

                    if (chefe->mod_esquerdo.solto) {
                        float percentual_vida = (float)chefe->mod_esquerdo.vida / 20.0;
                        if (percentual_vida < 0) percentual_vida = 0;

                        // Desenha o fundo da barra de vida (cinza escuro) e o preenchimento (vermelho vivo)
                        al_draw_filled_rectangle(chefe->mod_esquerdo.x - 10, chefe->mod_esquerdo.y - 12, chefe->mod_esquerdo.x - 10 + 100, chefe->mod_esquerdo.y - 5, al_map_rgb(50, 50, 50));
                        al_draw_filled_rectangle(chefe->mod_esquerdo.x - 10, chefe->mod_esquerdo.y - 12, chefe->mod_esquerdo.x - 10 + (100 * percentual_vida), chefe->mod_esquerdo.y - 5, al_map_rgb(255, 0, 0));
                    }
                }

                // Módulo Direito
                if (chefe->mod_direito.ativo) {
                    al_draw_filled_rectangle(chefe->mod_direito.x, chefe->mod_direito.y, chefe->mod_direito.x + chefe->mod_direito.largura, chefe->mod_direito.y + chefe->mod_direito.altura, al_map_rgb(0, 162, 232));
                    al_draw_rectangle(chefe->mod_direito.x, chefe->mod_direito.y, chefe->mod_direito.x + chefe->mod_direito.largura, chefe->mod_direito.y + chefe->mod_direito.altura, al_map_rgb(17, 18, 115), 2);

                    if (chefe->mod_direito.solto) {
                        float percentual_vida = (float)chefe->mod_direito.vida / 20.0;
                        if (percentual_vida < 0) percentual_vida = 0;

                        // Desenha o fundo da barra de vida (cinza escuro) e o preenchimento (vermelho vivo)
                        al_draw_filled_rectangle(chefe->mod_direito.x - 10, chefe->mod_direito.y - 12, chefe->mod_direito.x - 10 + 100, chefe->mod_direito.y - 5, al_map_rgb(50, 50, 50));
                        al_draw_filled_rectangle(chefe->mod_direito.x - 10, chefe->mod_direito.y - 12, chefe->mod_direito.x - 10 + (100 * percentual_vida), chefe->mod_direito.y - 5, al_map_rgb(255, 0, 0));

                    }
                }

                // Desenha os Lasers apenas enquanto não estiverem soltos
                if (chefe->raio_carregando) {
                    al_draw_rectangle(chefe->mod_esquerdo.x + 5, chefe->mod_esquerdo.y + chefe->mod_esquerdo.altura, chefe->mod_esquerdo.x + chefe->mod_esquerdo.largura - 5, HEIGHT + 2, al_map_rgba(255, 0, 0, 130), 2);
                    al_draw_rectangle(chefe->mod_direito.x + 5, chefe->mod_direito.y + chefe->mod_direito.altura, chefe->mod_direito.x + chefe->mod_direito.largura - 5, HEIGHT + 2, al_map_rgba(255, 0, 0, 130), 2);
                }
                if (chefe->raio_ligado) {
                    al_draw_filled_rectangle(chefe->mod_esquerdo.x + 5, chefe->mod_esquerdo.y + chefe->mod_esquerdo.altura, chefe->mod_esquerdo.x + chefe->mod_esquerdo.largura - 5, HEIGHT, al_map_rgba(255, 0, 0, 130));
                    al_draw_filled_rectangle(chefe->mod_esquerdo.x + 12, chefe->mod_esquerdo.y + chefe->mod_esquerdo.altura, chefe->mod_esquerdo.x + chefe->mod_esquerdo.largura - 12, HEIGHT, al_map_rgba(255, 127, 39, 130));
                    al_draw_filled_rectangle(chefe->mod_direito.x + 5, chefe->mod_direito.y + chefe->mod_direito.altura, chefe->mod_direito.x + chefe->mod_direito.largura - 5, HEIGHT, al_map_rgba(255, 0, 0, 130));
                    al_draw_filled_rectangle(chefe->mod_direito.x + 12, chefe->mod_direito.y + chefe->mod_direito.altura, chefe->mod_direito.x + chefe->mod_direito.largura - 12, HEIGHT, al_map_rgba(255, 127, 39, 130));
                }

                // 5. Barra de vida proporcional (max 40)
                float percentual_vida = (float)chefe->vida / 40.0;
                if (percentual_vida < 0) percentual_vida = 0;

                // Desenha o fundo da barra de vida (cinza escuro) e o preenchimento (vermelho vivo)
                al_draw_filled_rectangle(120, 43, 120 + chefe->largura, 50, al_map_rgb(50, 50, 50));
                if (chefe->vida <= 20 && (chefe->mod_direito.ativo || chefe->mod_esquerdo.ativo)) {

                    //ESCUDO AZUL ENQUANTO MODULOS ESTAO VIVOS
                    al_draw_filled_rectangle(120, 43, 120 + (chefe->largura * percentual_vida), 50, al_map_rgb(0, 162, 232));
                }
                else {
                    al_draw_filled_rectangle(120, 43, 120 + (chefe->largura * percentual_vida), 50, al_map_rgb(255, 0, 0));
                }
            }
        }
    } else {
        //--------------------------------------------------------
        // Desenha a Horda de Inimigos Normais
        //--------------------------------------------------------
        for (int i = 0; i < inimigos_nesta_fase; i++) {
            if (inimigos[i].ativo) {
                //SPRITES
                al_draw_bitmap_region(sprite_sheet, (inimigos[i].sprite*31), 82 - (inimigos[i].tipo*41), 30, 40, inimigos[i].x, inimigos[i].y, 0);

                //desenhos em quadradinhos travados pela nfase gigante (manter pq sla vai que)
                if (nfase == 100) {
                    if (inimigos[i].tipo == 2) {
                        // Desenha o Inimigo Roxo (Tridente)
                        al_draw_rectangle(inimigos[i].x, inimigos[i].y, inimigos[i].x + inimigos[i].largura, inimigos[i].y + inimigos[i].altura, al_map_rgb(255, 0, 255), 2);
                        al_draw_filled_rectangle(inimigos[i].x, inimigos[i].y, inimigos[i].x + inimigos[i].largura, inimigos[i].y + inimigos[i].altura, al_map_rgb(150, 0, 220));

                    } else if (inimigos[i].tipo == 1) {
                        // Desenha o Inimigo Azul (Rajada)
                        if (nfase = 100) {
                        al_draw_filled_rectangle(inimigos[i].x, inimigos[i].y, inimigos[i].x + inimigos[i].largura, inimigos[i].y + inimigos[i].altura, al_map_rgb(0, 150, 255));
                        al_draw_rectangle(inimigos[i].x, inimigos[i].y, inimigos[i].x + inimigos[i].largura, inimigos[i].y + inimigos[i].altura, al_map_rgb(17, 18, 115), 2);
                        }
                    } else {
                        // Desenha o Vermelho normal
                        al_draw_filled_rectangle(inimigos[i].x, inimigos[i].y, inimigos[i].x + inimigos[i].largura, inimigos[i].y + inimigos[i].altura, al_map_rgb(255, 50, 50));
                        al_draw_rectangle(inimigos[i].x, inimigos[i].y, inimigos[i].x + inimigos[i].largura, inimigos[i].y + inimigos[i].altura, al_map_rgb(255, 200, 0), 2);
                    }
                }
            }
        }
    }

    // Tiros Player
    for (int i = 0; i < MAX_TIROS; i++) {
        if (tiros[i].ativo) al_draw_filled_rectangle(tiros[i].x, tiros[i].y, tiros[i].x + tiros[i].largura, tiros[i].y + tiros[i].altura, al_map_rgb(255, 255, 0));
    }

    // Tiros Inimigos (Apenas fases normais usam essa lista, mas mantemos o desenho seguro)
    for (int i = 0; i < MAX_TIROS_INIMIGOS; i++) {
        if (nfase < 5) {
            if (tiros_inimigos[i].ativo) al_draw_filled_rectangle(tiros_inimigos[i].x, tiros_inimigos[i].y, tiros_inimigos[i].x + tiros_inimigos[i].largura, tiros_inimigos[i].y + tiros_inimigos[i].altura, al_map_rgb(255, 50, 50));
        }
        else if (nfase >= 5 && nfase < 9){
            if (tiros_inimigos[i].ativo) al_draw_filled_rectangle(tiros_inimigos[i].x, tiros_inimigos[i].y, tiros_inimigos[i].x + tiros_inimigos[i].largura, tiros_inimigos[i].y + tiros_inimigos[i].altura, al_map_rgb(0, 150, 255));
        }
        else {
            if (tiros_inimigos[i].ativo) al_draw_filled_rectangle(tiros_inimigos[i].x, tiros_inimigos[i].y, tiros_inimigos[i].x + tiros_inimigos[i].largura, tiros_inimigos[i].y + tiros_inimigos[i].altura, al_map_rgb(255, 0, 255));
        }
    }

    // -------------------------------------------------------------------------
    // 2. CAMADAS SUPERIORES
    // -------------------------------------------------------------------------

    // TELA DE MENU
    if (estado_atual == MENU) {
        al_clear_to_color(al_map_rgb(10, 15, 30));

        al_draw_text(font, al_map_rgb(0, 255, 100), WIDTH / 2, HEIGHT / 2 - 60, ALLEGRO_ALIGN_CENTER, "NOME FODAO");
        al_draw_text(font, al_map_rgb(255, 255, 255), WIDTH / 2, HEIGHT / 2, ALLEGRO_ALIGN_CENTER, "Pressione 'ENTER' para Iniciar");
        al_draw_text(font, al_map_rgb(150, 150, 150), WIDTH / 2, HEIGHT / 2 + 50, ALLEGRO_ALIGN_CENTER, "Setas: Mover | ESPACO: Atirar | X: Sair | ESC: Pausar");
        al_draw_textf(font, al_map_rgb(150, 150, 150), WIDTH / 2, HEIGHT / 2 + 90, ALLEGRO_ALIGN_CENTER, "<%d>", nfase);
    }

    // TELA DE PAUSE
    else if (estado_atual == PAUSE) {
        al_draw_filled_rectangle(0, 0, WIDTH, HEIGHT, al_map_rgba(0, 0, 0, 150));

        al_draw_text(font, al_map_rgb(255, 255, 0), WIDTH / 2, HEIGHT / 2 - 40, ALLEGRO_ALIGN_CENTER, "JOGO PAUSADO");
        al_draw_text(font, al_map_rgb(255, 255, 255), WIDTH / 2, HEIGHT / 2 , ALLEGRO_ALIGN_CENTER, "[ESC] Retornar ao jogo");
        al_draw_text(font, al_map_rgb(255, 255, 255), WIDTH / 2, HEIGHT / 2 + 30, ALLEGRO_ALIGN_CENTER, "[R] Reiniciar");
        al_draw_text(font, al_map_rgb(255, 255, 255), WIDTH / 2, HEIGHT / 2 + 60, ALLEGRO_ALIGN_CENTER, "[X] Sair para MENU");
    }

    // TELAS FINAIS
    else if (estado_atual == JOGANDO) {
        // Tela de Game Over
        if (game_over) {
            al_draw_filled_rectangle(0, 0, WIDTH, HEIGHT, al_map_rgba(0, 0, 0, 200));
            al_draw_text(font, al_map_rgb(255, 0, 0), WIDTH / 2, HEIGHT / 2 - 40, ALLEGRO_ALIGN_CENTER, "GAME OVER");
            al_draw_text(font, al_map_rgb(255, 255, 255), WIDTH / 2, HEIGHT / 2, ALLEGRO_ALIGN_CENTER, "[ENTER] Tentar novamente | [X] Sair para MENU");
        }

        // Tela de Vitória
        if (vitoria) {
            al_draw_filled_rectangle(0, 0, WIDTH, HEIGHT, al_map_rgba(0, 0, 0, 200));
            al_draw_text(font, al_map_rgb(0, 255, 100), WIDTH / 2, HEIGHT / 2 - 40, ALLEGRO_ALIGN_CENTER, "VITORIA");

            if (nfase % 4 == 0) {
                al_draw_text(font, al_map_rgb(255, 215, 0), WIDTH / 2, HEIGHT / 2, ALLEGRO_ALIGN_CENTER, "Voce derrotou o grande Chefe!");
            } else if ((nfase + 1) % 4 == 0) {
                al_draw_text(font, al_map_rgb(255, 215, 0), WIDTH / 2, HEIGHT / 2, ALLEGRO_ALIGN_CENTER, "Uma criatura enorme espera na Proxima Fase!");
            } else {
                al_draw_textf(font, al_map_rgb(255, 255, 255), WIDTH / 2, HEIGHT / 2, ALLEGRO_ALIGN_CENTER, "Avancar para Proxima Fase com %d Inimigos?", inimigos_nesta_fase + 5);
            }

            al_draw_text(font, al_map_rgb(0, 255, 255), WIDTH / 2, HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, "[Enter] Continuar | [R] Reiniciar | [X] Sair para MENU");
        }
    }

    al_flip_display();
}
