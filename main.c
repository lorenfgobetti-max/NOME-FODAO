#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <allegro5/allegro_image.h>

// Headers
#include "player.h"
#include "inimigo.h"
#include "render.h"

// Função auxiliar local para reiniciar o estado das variáveis e structs
void reiniciar_jogo(Jogador *player, Inimigo inimigos[], Tiro tiros[], Tiro tiros_inimigos[], int *inimigos_lancados, int *cooldown_spawn, int *cooldown_tiro, bool *game_over, bool *vitoria, bool teclas[]) {
    *game_over = false;
    *vitoria = false;
    inicializar_player(player, tiros);
    inicializar_inimigos(inimigos, tiros_inimigos, inimigos_lancados, cooldown_spawn, cooldown_tiro);
    teclas[ESQUERDA] = false; teclas[DIREITA] = false; teclas[ESPACO] = false;
}

int main() {
    srand(time(NULL));

    al_init();
    al_init_font_addon();
    al_init_ttf_addon();
    al_init_primitives_addon();
    al_init_image_addon();
    al_install_keyboard();
    al_install_audio();
    al_init_acodec_addon();

    ALLEGRO_DISPLAY *display = al_create_display(WIDTH, HEIGHT);
    ALLEGRO_EVENT_QUEUE *queue = al_create_event_queue();
    ALLEGRO_TIMER *timer = al_create_timer(1.0 / 60.0);

    al_register_event_source(queue, al_get_display_event_source(display));
    al_register_event_source(queue, al_get_timer_event_source(timer));
    al_register_event_source(queue, al_get_keyboard_event_source());

    ALLEGRO_FONT *font = al_load_ttf_font("../../fontes/arial.ttf", 20, 0);
    if (!font) {
        font = al_create_builtin_font();
    }

    al_reserve_samples(2);
    ALLEGRO_SAMPLE *som_tiro = al_load_sample("../../sons/laser.wav");
    ALLEGRO_SAMPLE *som_explosao = al_load_sample("../../sons/explosion.wav");

    ALLEGRO_BITMAP *sprite_sheet = al_load_bitmap("../../sprites/inimigos.png");
    if (!sprite_sheet) { printf("Erro ao carregar sprite.\n"); return -1; }
    al_convert_mask_to_alpha(sprite_sheet, al_map_rgb(255, 0, 255));

    bool running = true;
    bool redraw = true;
    int nfase = 1;
    bool game_over = false;
    bool vitoria = false;
    ALLEGRO_EVENT ev;
    bool teclas[3] = {false, false, false};

    Jogador player;
    Inimigo inimigos[LIMITE_MAX_INIMIGOS];
    Tiro tiros[MAX_TIROS];
    Tiro tiros_inimigos[MAX_TIROS_INIMIGOS];
    int inimigos_lancados;
    int cooldown_spawn_inimigo;
    int cooldown_tiro_inimigo;

    Chefao chefe;
    bool chefao_inicializado = false;

    // Controla o estado inicial do jogo
    int estado_atual = MENU;

    al_start_timer(timer);

    while (running) {
        al_wait_for_event(queue, &ev);

        //define o número de inimigos
        int inimigos_nesta_fase;
        if (nfase < 4) {
            inimigos_nesta_fase = 5 + 5 * nfase;
        } else if (nfase == 4 || nfase == 8) {
            inimigos_nesta_fase = 1;
        } else if (nfase >= 5 && nfase  < 8) {
            inimigos_nesta_fase = 10 + 5 * (nfase - 5);
        } else {
            inimigos_nesta_fase = 15 + 5 * (nfase - 9);
        }

        // --- max de tiros dependendo da fase ---
        int max_tiros_fase = 5 + 2 * (nfase - 1);
        if (max_tiros_fase > MAX_TIROS_INIMIGOS) {
            max_tiros_fase = MAX_TIROS_INIMIGOS; // Segurança para não estourar a memoria
        }

        switch (ev.type) {
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                running = false;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
                if (ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                    if (estado_atual == JOGANDO) {
                        estado_atual = PAUSE;
                    } else if (estado_atual == PAUSE) {
                        estado_atual = JOGANDO;
                    }
                }

                if (estado_atual == MENU && ev.keyboard.keycode == ALLEGRO_KEY_RIGHT) {
                    if (nfase < 12) {
                        nfase++;
                    } else {
                        nfase = 1;
                    }
                }

                if (estado_atual == MENU && ev.keyboard.keycode == ALLEGRO_KEY_ENTER) {
                    player.vidas = 3;
                    chefao_inicializado = false;
                    reiniciar_jogo(&player, inimigos, tiros, tiros_inimigos, &inimigos_lancados, &cooldown_spawn_inimigo, &cooldown_tiro_inimigo, &game_over, &vitoria, teclas);
                    estado_atual = JOGANDO;
                }

                if (ev.keyboard.keycode == ALLEGRO_KEY_X) {
                    if (estado_atual == MENU) {
                        running = false;
                    }
                    if (estado_atual == PAUSE || (estado_atual == JOGANDO && (vitoria || game_over))) {
                        estado_atual = MENU;
                        nfase = 1;
                    }
                }

                if (ev.keyboard.keycode == ALLEGRO_KEY_R) {
                    if ((estado_atual == PAUSE) || (estado_atual == JOGANDO && (vitoria || game_over))) {
                        estado_atual = JOGANDO;
                        player.vidas = 3;
                        nfase = 1;
                        chefao_inicializado = false;
                        reiniciar_jogo(&player, inimigos, tiros, tiros_inimigos, &inimigos_lancados, &cooldown_spawn_inimigo, &cooldown_tiro_inimigo, &game_over, &vitoria, teclas);
                    }
                }

                if (estado_atual == JOGANDO && (vitoria || game_over) && ev.keyboard.keycode == ALLEGRO_KEY_ENTER) {
                    if (vitoria) {
                        player.vidas++;
                        nfase++;
                        chefao_inicializado = false;
                        if (inimigos_nesta_fase > LIMITE_MAX_INIMIGOS) {
                            inimigos_nesta_fase = LIMITE_MAX_INIMIGOS;
                        }
                    } else {
                        player.vidas = 3;
                        nfase = 1;
                        chefao_inicializado = false;
                    }

                    for (int i = 0; i < MAX_TIROS_INIMIGOS; i++) {
                        tiros_inimigos[i].ativo = false;
                    }
                    for (int i = 0; i < MAX_TIROS; i++) {
                        tiros[i].ativo = false;
                    }

                    reiniciar_jogo(&player, inimigos, tiros, tiros_inimigos, &inimigos_lancados, &cooldown_spawn_inimigo, &cooldown_tiro_inimigo, &game_over, &vitoria, teclas);
                }

                if (estado_atual == JOGANDO && !game_over && !vitoria) {
                    if (ev.keyboard.keycode == ALLEGRO_KEY_LEFT) teclas[ESQUERDA] = true;
                    if (ev.keyboard.keycode == ALLEGRO_KEY_RIGHT) teclas[DIREITA] = true;
                    if (ev.keyboard.keycode == ALLEGRO_KEY_SPACE) {
                        teclas[ESPACO] = true;
                        for (int i = 0; i < MAX_TIROS; i++) {
                            if (!tiros[i].ativo) {
                                tiros[i].x = player.x + (player.largura / 2.0) - 2;
                                tiros[i].y = player.y;
                                tiros[i].ativo = true;
                                if (som_tiro) al_play_sample(som_tiro, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                                break;
                            }
                        }
                    }
                }
                break;

            case ALLEGRO_EVENT_KEY_UP:
                if (ev.keyboard.keycode == ALLEGRO_KEY_LEFT) teclas[ESQUERDA] = false;
                if (ev.keyboard.keycode == ALLEGRO_KEY_RIGHT) teclas[DIREITA] = false;
                if (ev.keyboard.keycode == ALLEGRO_KEY_SPACE) teclas[ESPACO] = false;
                break;

            case ALLEGRO_EVENT_TIMER:
                if (estado_atual == JOGANDO && !game_over && !vitoria) {
                    atualizar_player(&player, tiros, teclas, som_tiro);

                    if (nfase == 4 || nfase == 8) {
                        if (!chefao_inicializado) {
                            for (int i = 0; i < MAX_TIROS_INIMIGOS; i++) {
                                tiros_inimigos[i].ativo = false;
                            }
                            inicializar_chefao(&chefe, nfase);
                            chefao_inicializado = true;
                        }
                        atualizar_chefao(&chefe, tiros, tiros_inimigos, &player, &game_over, &vitoria, som_explosao, nfase);
                    } else {
                        atualizar_inimigos(inimigos, tiros_inimigos, inimigos_nesta_fase, &inimigos_lancados, &cooldown_spawn_inimigo, &cooldown_tiro_inimigo, &player, tiros, &game_over, &vitoria, som_explosao, max_tiros_fase, nfase);
                    }
                }
                redraw = true;
                break;
        }

        if (redraw && al_is_event_queue_empty(queue)) {
            redraw = false;
            renderizar_jogo(font, &player, inimigos, tiros, tiros_inimigos, inimigos_nesta_fase, game_over, vitoria, estado_atual, nfase, &chefe, sprite_sheet);
        }
    }

    if (som_tiro) al_destroy_sample(som_tiro);
    if (som_explosao) al_destroy_sample(som_explosao);
    al_destroy_font(font);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);
    al_destroy_display(display);

    return 0;
}
