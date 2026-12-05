/* Pilote du simulateur hote : appelle le main() de l'app, injecte les touches,
 * capture l'ecran (PNG) quand le nombre d'images demande est atteint.
 *
 * L'app (src/main.c) a une boucle infinie : elle est compilee avec -Dmain=app_main
 * et le vrai main() est ici. La capture se fait dans sim_tick(), appele une fois
 * par image de la boucle principale (via eadk_timing_msleep).
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "eadk.h"

int app_main(int argc, char **argv);
void sim_write_png(const char *path);
void sim_set_script(const char *s);
void sim_set_capture(const char *prefix, int every_frames, int count);
void sim_dump_ascii(int y0, int y1);

int main(int argc, char **argv) {
  const char *keys = "";
  const char *out = "shot";
  int every = 0, count = 3;
  int dump_y0 = -1, dump_y1 = -1, dump_after = 0;
  for (int i = 1; i < argc; i++) {
    if (!strcmp(argv[i], "--keys") && i + 1 < argc) keys = argv[++i];
    else if (!strcmp(argv[i], "--out") && i + 1 < argc) out = argv[++i];
    else if (!strcmp(argv[i], "--every") && i + 1 < argc) every = atoi(argv[++i]);
    else if (!strcmp(argv[i], "--count") && i + 1 < argc) count = atoi(argv[++i]);
    else if (!strcmp(argv[i], "--dump") && i + 1 < argc) {
      /* --dump y0:y1:after */
      int a = 0, b = 0, c = 0;
      if (sscanf(argv[++i], "%d:%d:%d", &a, &b, &c) >= 2) {
        dump_y0 = a; dump_y1 = b; dump_after = c;
      }
    }
  }
  sim_set_script(keys);
  sim_set_capture(out, every, count);
  if (dump_y0 >= 0) {
    /* dump ASCII : on laisse tourner jusqu'a l'image demandee, puis on lit l'ecran */
    sim_dump_at(dump_y0, dump_y1, dump_after);
    app_main(argc, argv);
    return 0;
  }
  app_main(argc, argv);
  return 0;
}
