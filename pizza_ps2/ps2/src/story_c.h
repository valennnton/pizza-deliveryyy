/* story_c.h - Puente C <-> C++ entre el motor (ps2_main.c) y la historia (story.cpp). */
#ifndef PZ_STORY_C_H
#define PZ_STORY_C_H
#ifdef __cplusplus
extern "C" {
#endif

/* ---- lo que ofrece la historia al motor ---- */
void story_init(void);                              /* MainScript.Start */
void story_update(float dt);                        /* avanza las secuencias 'dt' segundos reales */
void story_trigger_enter(int script, int who);      /* who: 0 = jugador, 1 = enemigo */
void story_trigger_exit(int script, int who);
void story_escape(void);                            /* escape.Update */
const char *story_subtitle(void);                   /* texto del subtitulo ("" = ninguno) */

/* ---- lo que el motor (ps2_main.c) debe implementar para la historia ---- */
void ps2_set_solid(const char *name, int on);       /* enciende/apaga una caja solida por su nombre (puerta, escalera...) */
void ps2_request_level(const char *name);           /* Application.LoadLevel("Scene2") */

#ifdef __cplusplus
}
#endif
#endif
