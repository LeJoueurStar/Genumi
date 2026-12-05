/* Simulateur hote de Genumi : execute l'interface reelle (320x240) sur PC.
 *
 * - Le framebuffer RGB565 est ecrit dans un PNG (a la demande, touche F12 ou sortie).
 * - Les touches sont injectees par un script : "touche:touche:..." sur la ligne de commande.
 * - Le temps est simule : chaque boucle avance de 5 ms, comme sur la calculatrice.
 *
 * Usage :
 *   genumi_sim [scenario] [--out prefix.png] [--shot N] [--keys "exe:letter:..."]
 *
 * Scenarios :
 *   boot      : ecran d'accueil, aucune touche
 *   splash    : la phase d'intro (animation)
 *   chat      : envoie une question et affiche la reponse
 *   practice  : ouvre le mode entrainement (touche EE)
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "eadk.h"

#define W 320
#define H 240

static eadk_color_t fb[H][W];
static uint64_t sim_ms = 0;
static int frame = 0;

/* ---- Scenario de touches ---- */
static const char *script = "";   /* suite de touches, separees par ':' */
static int script_pos = 0;
static int script_hold = 0;       /* touches restantes de l'appui en cours */
static eadk_keyboard_state_t held = 0;

static eadk_key_t key_from_name(const char *n) {
  if (!strcmp(n, "left")) return eadk_key_left;
  if (!strcmp(n, "up")) return eadk_key_up;
  if (!strcmp(n, "down")) return eadk_key_down;
  if (!strcmp(n, "right")) return eadk_key_right;
  if (!strcmp(n, "ok")) return eadk_key_ok;
  if (!strcmp(n, "back")) return eadk_key_back;
  if (!strcmp(n, "home")) return eadk_key_home;
  if (!strcmp(n, "shift")) return eadk_key_shift;
  if (!strcmp(n, "alpha")) return eadk_key_alpha;
  if (!strcmp(n, "xnt")) return eadk_key_xnt;
  if (!strcmp(n, "var")) return eadk_key_var;
  if (!strcmp(n, "toolbox")) return eadk_key_toolbox;
  if (!strcmp(n, "backspace")) return eadk_key_backspace;
  if (!strcmp(n, "zero")) return eadk_key_zero;
  if (!strcmp(n, "dot")) return eadk_key_dot;
  if (!strcmp(n, "ee")) return eadk_key_ee;
  if (!strcmp(n, "ans")) return eadk_key_ans;
  if (!strcmp(n, "exe")) return eadk_key_exe;
  if (!strcmp(n, "plus")) return eadk_key_plus;
  if (!strcmp(n, "minus")) return eadk_key_minus;
  if (!strcmp(n, "mult")) return eadk_key_multiplication;
  if (!strcmp(n, "div")) return eadk_key_division;
  if (!strcmp(n, "lparen")) return eadk_key_left_parenthesis;
  if (!strcmp(n, "rparen")) return eadk_key_right_parenthesis;
  if (!strcmp(n, "exp")) return eadk_key_exp;
  if (!strcmp(n, "ln")) return eadk_key_ln;
  if (!strcmp(n, "log")) return eadk_key_log;
  if (!strcmp(n, "imaginary")) return eadk_key_imaginary;
  if (!strcmp(n, "comma")) return eadk_key_comma;
  if (!strcmp(n, "power")) return eadk_key_power;
  if (!strcmp(n, "sin")) return eadk_key_sine;
  if (!strcmp(n, "cos")) return eadk_key_cosine;
  if (!strcmp(n, "tan")) return eadk_key_tangent;
  if (!strcmp(n, "pi")) return eadk_key_pi;
  if (!strcmp(n, "sqrt")) return eadk_key_sqrt;
  if (!strcmp(n, "square")) return eadk_key_square;
  if (!strcmp(n, "1")) return eadk_key_one;
  if (!strcmp(n, "2")) return eadk_key_two;
  if (!strcmp(n, "3")) return eadk_key_three;
  if (!strcmp(n, "4")) return eadk_key_four;
  if (!strcmp(n, "5")) return eadk_key_five;
  if (!strcmp(n, "6")) return eadk_key_six;
  if (!strcmp(n, "7")) return eadk_key_seven;
  if (!strcmp(n, "8")) return eadk_key_eight;
  if (!strcmp(n, "9")) return eadk_key_nine;
  /* lettres : a..z sur les touches de l'azerty du clavier Genumi */
  static const struct { char c; eadk_key_t k; } letters[] = {
    {'a', eadk_key_exp},      {'b', eadk_key_ln},        {'c', eadk_key_log},
    {'d', eadk_key_imaginary}, {'e', eadk_key_comma},     {'f', eadk_key_power},
    {'g', eadk_key_sine},     {'h', eadk_key_cosine},    {'i', eadk_key_tangent},
    {'j', eadk_key_pi},       {'k', eadk_key_sqrt},      {'l', eadk_key_square},
    {'m', eadk_key_seven},    {'n', eadk_key_eight},     {'o', eadk_key_nine},
    {'p', eadk_key_left_parenthesis}, {'q', eadk_key_right_parenthesis},
    {'r', eadk_key_four},     {'s', eadk_key_five},      {'t', eadk_key_six},
    {'u', eadk_key_multiplication},   {'v', eadk_key_division},
    {'w', eadk_key_one},      {'x', eadk_key_two},       {'y', eadk_key_three},
    {'z', eadk_key_plus},
  };
  for (unsigned i = 0; i < sizeof letters / sizeof letters[0]; i++)
    if (letters[i].c == n[0]) return letters[i].k;
  if (n[0] == ' ') return eadk_key_minus;
  return eadk_key_exe;
}

/* Une touche reste enfoncee 3 images (comme un vrai appui) */
#define HOLD_FRAMES 3

/* Le premier scan correspond a l'etat "precedent" de l'app : il ne doit pas
 * consommer une touche du script, sinon la premiere lettre est perdue. */
static int first_scan = 1;

eadk_keyboard_state_t sim_keyboard_scan(void) {
  if (first_scan) {
    first_scan = 0;
    return 0;
  }
  if (script_hold == 0) {
    /* cherche la prochaine touche du script */
    while (script[script_pos] == ':') script_pos++;
    if (script[script_pos] == 0) return held;
    const char *start = script + script_pos;
    const char *end = strchr(start, ':');
    size_t len = end ? (size_t)(end - start) : strlen(start);
    char name[16];
    if (len >= sizeof name) len = sizeof name - 1;
    memcpy(name, start, len);
    name[len] = 0;
    script_pos += (int)len + (end ? 1 : 0);
    held = (eadk_keyboard_state_t)1 << key_from_name(name);
    script_hold = HOLD_FRAMES;
  } else {
    script_hold--;
    if (script_hold == 0) held = 0;
  }
  return held;
}

void sim_display_push_rect(eadk_rect_t rect, const eadk_color_t *pixels) {
  for (uint16_t y = 0; y < rect.height; y++) {
    int py = rect.y + y;
    if (py < 0 || py >= H) continue;
    for (uint16_t x = 0; x < rect.width; x++) {
      int px = rect.x + x;
      if (px < 0 || px >= W) continue;
      fb[py][px] = pixels[(size_t)y * rect.width + x];
    }
  }
}

void sim_display_push_rect_uniform(eadk_rect_t rect, eadk_color_t color) {
  for (uint16_t y = 0; y < rect.height; y++) {
    int py = rect.y + y;
    if (py < 0 || py >= H) continue;
    for (uint16_t x = 0; x < rect.width; x++) {
      int px = rect.x + x;
      if (px < 0 || px >= W) continue;
      fb[py][px] = color;
    }
  }
}

/* ---- Capture d'images ---- */
void sim_write_png(const char *path);
void sim_dump_ascii(int y0, int y1);
static int dump_y0 = -1, dump_y1 = -1, dump_after = 0, dump_done = 0;

void sim_dump_at(int y0, int y1, int after_frames) {
  dump_y0 = y0;
  dump_y1 = y1;
  dump_after = after_frames;
}

static const char *cap_prefix = "shot";
static int cap_every = 0;
static int cap_count = 0;
static int cap_taken = 0;
static int cap_next = 0;
static int sim_finished = 0;

void sim_set_capture(const char *prefix, int every_frames, int count) {
  cap_prefix = prefix ? prefix : "shot";
  cap_every = every_frames;
  cap_count = count;
  cap_taken = 0;
  cap_next = every_frames;
}

void sim_tick(void) {
  if (dump_y0 >= 0 && !dump_done && frame >= dump_after) {
    dump_done = true;
    sim_dump_ascii(dump_y0, dump_y1);
    fflush(stdout);
    exit(0);
  }
  if (cap_every <= 0) return;
  if (cap_taken >= cap_count) {
    if (!sim_finished) {
      sim_finished = true;
      printf("fin du scenario (touches epuisees) a %d ms\n", (int)sim_ms);
      fflush(stdout);
      exit(0);
    }
    return;
  }
  if (frame < cap_next) return;
  cap_next += cap_every;
  char path[256];
  snprintf(path, sizeof path, "%s_%02d.png", cap_prefix, cap_taken);
  sim_write_png(path);
  cap_taken++;
}

uint64_t sim_timing_millis(void) { return sim_ms; }
void sim_timing_msleep(uint32_t ms) { sim_ms += ms ? ms : 1; frame++; sim_tick(); }

/* ---- Ecriture PNG (zlib store, sans dependance) ---- */
void sim_write_png(const char *path);

/* ---- Dump ASCII du framebuffer (ground truth, sans interpretation) ---- */
void sim_dump_ascii(int y0, int y1) {
  for (int y = y0; y <= y1 && y < H; y++) {
    char line[W + 1];
    for (int x = 0; x < W; x++) {
      uint16_t c = fb[y][x];
      int lum = (((c >> 11) & 31) * 255 / 31 + ((c >> 5) & 63) * 255 / 63 + (c & 31) * 255 / 31) / 3;
      line[x] = lum < 100 ? '#' : (lum < 200 ? '+' : '.');
    }
    line[W] = 0;
    printf("%3d|%s\n", y, line);
  }
}

static void put32(FILE *f, uint32_t v) {
  fputc(v >> 24 & 0xFF, f); fputc(v >> 16 & 0xFF, f);
  fputc(v >> 8 & 0xFF, f);  fputc(v & 0xFF, f);
}

static void crc_table(uint32_t *t) {
  for (uint32_t n = 0; n < 256; n++) {
    uint32_t c = n;
    for (int k = 0; k < 8; k++) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
    t[n] = c;
  }
}

static uint32_t crc_of(const unsigned char *buf, size_t len, uint32_t *t) {
  uint32_t c = 0xFFFFFFFFu;
  for (size_t i = 0; i < len; i++) c = t[(c ^ buf[i]) & 0xFF] ^ (c >> 8);
  return c ^ 0xFFFFFFFFu;
}

static void chunk(FILE *f, const char *type, const unsigned char *data, size_t len) {
  uint32_t t[256];
  crc_table(t);
  put32(f, (uint32_t)len);
  size_t start = (size_t)ftell(f);
  fwrite(type, 1, 4, f);
  if (len) fwrite(data, 1, len, f);
  uint32_t c = crc_of((const unsigned char *)type, 4, t);
  /* CRC sur type+data : on relit le bloc */
  unsigned char *tmp = malloc(len + 4);
  memcpy(tmp, type, 4);
  if (len) memcpy(tmp + 4, data, len);
  c = crc_of(tmp, len + 4, t);
  free(tmp);
  (void)start;
  put32(f, c);
}

void sim_write_png(const char *path) {
  FILE *f = fopen(path, "wb");
  if (!f) { fprintf(stderr, "PNG impossible: %s\n", path); return; }
  static const unsigned char sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
  fwrite(sig, 1, 8, f);

  unsigned char ihdr[13];
  ihdr[0] = W >> 24; ihdr[1] = W >> 16; ihdr[2] = W >> 8; ihdr[3] = W;
  ihdr[4] = H >> 24; ihdr[5] = H >> 16; ihdr[6] = H >> 8; ihdr[7] = H;
  ihdr[8] = 8;    /* profondeur */
  ihdr[9] = 2;    /* couleur RGB */
  ihdr[10] = 0; ihdr[11] = 0; ihdr[12] = 0;
  chunk(f, "IHDR", ihdr, 13);

  /* lignes filtrees : 1 octet de filtre (0) + 3 octets par pixel */
  size_t raw_len = (size_t)H * (1 + (size_t)W * 3);
  unsigned char *raw = malloc(raw_len);
  size_t o = 0;
  for (int y = 0; y < H; y++) {
    raw[o++] = 0;
    for (int x = 0; x < W; x++) {
      uint16_t c = fb[y][x];
      raw[o++] = (unsigned char)(((c >> 11) & 31) * 255 / 31);
      raw[o++] = (unsigned char)(((c >> 5) & 63) * 255 / 63);
      raw[o++] = (unsigned char)((c & 31) * 255 / 31);
    }
  }

  /* zlib "stored" (deflate sans compression) */
  size_t nblocks = (raw_len + 65534) / 65535;
  size_t zlen = 2 + nblocks * 5 + raw_len + 4;
  unsigned char *z = malloc(zlen);
  size_t zo = 0;
  z[zo++] = 0x78; z[zo++] = 0x01;
  size_t off = 0;
  while (off < raw_len) {
    size_t blk = raw_len - off > 65535 ? 65535 : raw_len - off;
    int final = (off + blk >= raw_len);
    z[zo++] = (unsigned char)(final ? 1 : 0);
    z[zo++] = (unsigned char)(blk & 0xFF);
    z[zo++] = (unsigned char)(blk >> 8 & 0xFF);
    z[zo++] = (unsigned char)(~blk & 0xFF);
    z[zo++] = (unsigned char)((~blk >> 8) & 0xFF);
    memcpy(z + zo, raw + off, blk);
    zo += blk; off += blk;
  }
  uint32_t a = 1, b = 0;
  for (size_t i = 0; i < raw_len; i++) { a = (a + raw[i]) % 65521u; b = (b + a) % 65521u; }
  uint32_t adler = (b << 16) | a;
  z[zo++] = (unsigned char)(adler >> 24 & 0xFF);
  z[zo++] = (unsigned char)(adler >> 16 & 0xFF);
  z[zo++] = (unsigned char)(adler >> 8 & 0xFF);
  z[zo++] = (unsigned char)(adler & 0xFF);
  chunk(f, "IDAT", z, zo);
  chunk(f, "IEND", NULL, 0);
  fclose(f);
  free(raw); free(z);
  printf("PNG ecrit: %s\n", path);
}

/* ---- Interface avec l'app ---- */
int sim_argc;
char **sim_argv;
void sim_set_script(const char *s);
void sim_write_png(const char *path);
int sim_frame(void);

void sim_set_script(const char *s) { script = s ? s : ""; }
int sim_frame(void) { return frame; }
