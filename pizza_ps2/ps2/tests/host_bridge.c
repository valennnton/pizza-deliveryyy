/* Prueba del puente C <-> C++ y de los bloqueos de la historia (puerta 'Cube', escalera 'upstairBlocker'), con los datos reales de level1.
 * g++ -std=gnu++11 -c src/story.cpp -Isrc -o story.o && g++ -std=gnu++11 -c src/story_c.cpp -Isrc -o story_c.o
 * gcc -Isrc -Igenerated tests/host_bridge.c src/pz_solids.c -c ... y enlazar con g++ */
#include "story_c.h"
#include "pz_solids.h"
#include "pz_grid.h"
#include "level1_colliders.h"
#include <stdio.h>
#include <string.h>
static unsigned char on[LEVEL1_NBOXES]; static pz_solids S; static int fails = 0, last_level_requests = 0; static char last_level[32];
void ps2_set_solid(const char *name, int v) { pz_solids_set(&S, name, v); }
void ps2_request_level(const char *name) { strncpy(last_level, name, 31); last_level_requests++; }
#define CHECK(c, msg) do { if (c) printf("ok: %s\n", msg); else { printf("FALLO: %s\n", msg); fails++; } } while (0)
static void advance(float s) { for (float t = 0; t < s; t += 0.05f) story_update(0.05f); }
int main(void)
{
    pz_solids_init(&S, level1_boxes, level1_names, on, LEVEL1_NBOXES);
    story_init();
    /* puntos de prueba: justo sobre la lamina de la puerta ('Cube') y en la base de la escalera ('upstairBlocker') */
    float door[3] = { 90.06f, 0.2f, 89.98f }, stair[3] = { 88.10f, 0.2f, 91.13f };
    CHECK(pz_solids_block(&S, door[0], door[1], door[2]), "al empezar la puerta esta cerrada (bloquea)");
    CHECK(pz_solids_block(&S, stair[0], stair[1], stair[2]), "al empezar la escalera esta bloqueada");
    { int zi = -1, mi = -1; for (int i = 0; i < LEVEL1_NBOXES; i++) { if (strstr(level1_names[i], "Zombie")) zi = i; if (strstr(level1_names[i], "MiaStuck")) mi = i; }
      CHECK(zi >= 0 && mi >= 0 && on[zi] == 0 && on[mi] == 0, "las cajas de personajes (Zombie, MiaStuckOnWall) empiezan apagadas"); }
    CHECK(pz_solids_set(&S, "NoExiste", 1) == 0, "un nombre inexistente no rompe nada");

    int script_door = PZ_SCRIPT_DOOROPENCLOSE, script_lobby = PZ_SCRIPT_LOBBYTRIGGER, script_table = PZ_SCRIPT_PLACEPIZZA;
    story_trigger_enter(script_door, 0); advance(13.5f);
    CHECK(!pz_solids_block(&S, door[0], door[1], door[2]), "tras el dialogo la puerta se abre y deja de bloquear");
    story_trigger_enter(script_lobby, 0); advance(0.1f);
    CHECK(pz_solids_block(&S, door[0], door[1], door[2]), "al entrar al vestibulo la puerta se cierra detras (bloquea)");
    CHECK(strcmp(story_subtitle(), "(Better place the pizza on the table)") == 0, "subtitulo disponible desde C: recordatorio de la pizza");
    story_trigger_enter(script_table, 0); advance(30.5f);          /* dejar la pizza y vivir el horror */
    CHECK(pz_solids_block(&S, stair[0], stair[1], stair[2]), "con la luz cortada la escalera sigue bloqueada hasta tomar la vela");
    story_trigger_enter(script_table, 0);                            /* tomar la vela */
    CHECK(!pz_solids_block(&S, stair[0], stair[1], stair[2]), "al tomar la vela se libera la escalera");
    CHECK(pz_solids_block(&S, door[0], door[1], door[2]), "y la puerta principal sigue cerrada");
    story_trigger_enter(PZ_SCRIPT_ATTENDPHONE, 0);                   /* sin telefono sonando: no debe pasar nada */
    advance(1.0f); CHECK(last_level_requests == 0, "el telefono no hace nada antes de sonar");
    story_escape(); CHECK(last_level_requests == 1 && strcmp(last_level, "Menu") == 0, "Esc pide cargar 'Menu' a traves del puente");
    printf(fails ? "RESULTADO: %d fallos\n" : "RESULTADO: todo ok\n", fails); return fails != 0;
}
