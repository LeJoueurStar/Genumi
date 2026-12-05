/* Faux EADK pour le simulateur hote (test de l'interface sans calculatrice).
 * Remplace eadk.h quand on compile avec -DHOST_SIM=1.
 * L'ecran est un framebuffer 320x240 en RGB565, ecrit dans un PNG a la fin. */
#ifndef EADK_H
#define EADK_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define EADK_SCREEN_WIDTH 320
#define EADK_SCREEN_HEIGHT 240

typedef uint16_t eadk_color_t;
typedef uint64_t eadk_keyboard_state_t;

typedef struct {
  uint16_t x, y, width, height;
} eadk_rect_t;

static const eadk_rect_t eadk_screen_rect = {0, 0, EADK_SCREEN_WIDTH, EADK_SCREEN_HEIGHT};

#define eadk_color_black 0x0000
#define eadk_color_white 0xFFFF

typedef enum {
  eadk_key_left = 0,
  eadk_key_up = 1,
  eadk_key_down = 2,
  eadk_key_right = 3,
  eadk_key_ok = 4,
  eadk_key_back = 5,
  eadk_key_home = 6,
  eadk_key_on_off = 8,
  eadk_key_shift = 12,
  eadk_key_alpha = 13,
  eadk_key_xnt = 14,
  eadk_key_var = 15,
  eadk_key_toolbox = 16,
  eadk_key_backspace = 17,
  eadk_key_exp = 18,
  eadk_key_ln = 19,
  eadk_key_log = 20,
  eadk_key_imaginary = 21,
  eadk_key_comma = 22,
  eadk_key_power = 23,
  eadk_key_sine = 24,
  eadk_key_cosine = 25,
  eadk_key_tangent = 26,
  eadk_key_pi = 27,
  eadk_key_sqrt = 28,
  eadk_key_square = 29,
  eadk_key_seven = 30,
  eadk_key_eight = 31,
  eadk_key_nine = 32,
  eadk_key_left_parenthesis = 33,
  eadk_key_right_parenthesis = 34,
  eadk_key_four = 36,
  eadk_key_five = 37,
  eadk_key_six = 38,
  eadk_key_multiplication = 39,
  eadk_key_division = 40,
  eadk_key_one = 42,
  eadk_key_two = 43,
  eadk_key_three = 44,
  eadk_key_plus = 45,
  eadk_key_minus = 46,
  eadk_key_zero = 48,
  eadk_key_dot = 49,
  eadk_key_ee = 50,
  eadk_key_ans = 51,
  eadk_key_exe = 52
} eadk_key_t;

static inline bool eadk_keyboard_key_down(eadk_keyboard_state_t state, eadk_key_t key) {
  return (state >> (uint8_t)key) & 1;
}

/* ---- Implémentation (tools/sim/host_sim.c) ---- */
void sim_set_capture(const char *prefix, int every_frames, int count);
void sim_dump_ascii(int y0, int y1);
void sim_dump_at(int y0, int y1, int after_frames);
void sim_display_push_rect(eadk_rect_t rect, const eadk_color_t *pixels);
void sim_display_push_rect_uniform(eadk_rect_t rect, eadk_color_t color);
eadk_keyboard_state_t sim_keyboard_scan(void);
uint64_t sim_timing_millis(void);
void sim_timing_msleep(uint32_t ms);

/* Fonctions (pas des macros) : les designated initializers composes
 * ((eadk_rect_t){...}) seraient pris pour plusieurs arguments. */
static inline void eadk_display_push_rect(eadk_rect_t r, const eadk_color_t *p) { sim_display_push_rect(r, p); }
static inline void eadk_display_push_rect_uniform(eadk_rect_t r, eadk_color_t c) { sim_display_push_rect_uniform(r, c); }
static inline eadk_keyboard_state_t eadk_keyboard_scan(void) { return sim_keyboard_scan(); }
static inline uint64_t eadk_timing_millis(void) { return sim_timing_millis(); }
static inline void eadk_timing_msleep(uint32_t ms) { sim_timing_msleep(ms); }

#endif
