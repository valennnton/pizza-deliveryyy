/* story_c.cpp - Anfitrion (StoryHost) para la PS2 + puente C. Por ahora los objetos y sonidos solo se anuncian
 * por consola ("[historia] ..."): cuando se agreguen los objetos inactivos y el audio, se conectan aqui.
 * Lo que SI tiene efecto real: los bloqueos de la puerta y de la escalera (cajas solidas) y el cambio de escena. */
#include "story.h"
#include "story_c.h"
#include <stdio.h>
#include <new>      /* solo para 'placement new' (no usa biblioteca) */

using namespace pz;

static const char *const OBJ_NAME[] = {
    "PIZZA_ON_HAND", "PIZZA_BOX", "PIZZA_OPENED", "CANDLE_WITH_PLAYER", "CANDLE_ON_TABLE", "ELECTRICITY", "CORPSE_OF_MIA",
    "MIA_CORPSE", "CORPSE_OF_MAN", "BLOCK1", "MAIN_DOOR", "TV_NOISE", "CELL_PHONE", "CELL_PHONE_BODY", "LURKER", "JEEP",
    "PIZZA_PIECES", "OPEN_PIZZA" };
static const char *const SND_NAME[] = {
    "PIZZA_PLACE", "SHOT", "CANDLE", "DING_DONG", "DOOR_OPEN", "KNOCK", "DOOR_SHOT", "CELL_RING", "VIBRATION", "DOOR_CLOSE",
    "PHONE_RING", "BUILD_UP", "PSYCHO", "BASS", "CELL_ANSWER", "BODY_FALL", "TURN_AROUND" };

/* h_setActive: la historia enciende/apaga un objeto. Solo BLOCK1 tiene efecto fisico: es el bloqueo de la escalera
 * (SUPUESTO: corresponde a la caja 'upstairBlocker'; se quita al tomar la vela). */
static void h_setActive(void *, int obj, int on)
{
    printf("[historia] objeto %s -> %s\n", OBJ_NAME[obj], on ? "ENCENDIDO" : "apagado");
    if (obj == OBJ_BLOCK1) ps2_set_solid("upstairBlocker", on);
}
/* h_play / h_stop: sonidos (todavia sin audio: solo se anuncian). */
static void h_play(void *, int snd, int loop) { printf("[historia] sonido %s%s\n", SND_NAME[snd], loop ? " (en bucle)" : ""); }
static void h_stop(void *, int snd) { printf("[historia] detener sonido %s\n", SND_NAME[snd]); }
/* h_playAnimation: la puerta principal. SUPUESTO: la caja 'Cube' es la lamina de la puerta: cerrada = solida. */
static void h_playAnimation(void *, int obj, const char *clip)
{
    printf("[historia] animacion %s de %s\n", clip, OBJ_NAME[obj]);
    if (obj == OBJ_MAIN_DOOR) ps2_set_solid("Cube", clip[4] == 'C');   /* "DoorClose" -> solida; "DoorOpen" -> libre */
}
static void h_setGravity(void *, int obj, int on) { printf("[historia] gravedad de %s -> %s\n", OBJ_NAME[obj], on ? "si" : "no"); }
/* h_setVortex: efecto de torbellino de la camara (VortexEffect.angle). Se omite en la PS2 por ahora. */
static void h_setVortex(void *, float angle) { printf("[historia] torbellino angulo=%g (efecto omitido)\n", (double)angle); }
static void h_loadLevel(void *, const char *name) { printf("[historia] CARGAR ESCENA %s\n", name); ps2_request_level(name); }

static StoryHost g_host = { 0, h_setActive, h_play, h_stop, h_playAnimation, h_setGravity, h_setVortex, h_loadLevel };
/* La historia vive en memoria estatica y se construye a mano (sin constructores globales: no dependemos del arranque de C++). */
static char g_storage[sizeof(Story)] __attribute__((aligned(16)));
static Story *g_story = 0;

extern "C" {
void story_init(void)                               { g_story = new (g_storage) Story(); g_story->Start(&g_host); }
void story_update(float dt)                         { if (g_story) g_story->Update(dt); }
void story_trigger_enter(int script, int who)       { if (g_story) g_story->OnTriggerEnter(script, who); }
void story_trigger_exit(int script, int who)        { if (g_story) g_story->OnTriggerExit(script, who); }
void story_escape(void)                             { if (g_story) g_story->OnEscapePressed(); }
const char *story_subtitle(void)                    { return g_story ? g_story->Subtitle() : ""; }
}
