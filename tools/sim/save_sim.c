/* Stockage simule (RAM) pour l'hote : remplace src/save.c. */
#include <stdbool.h>
#include <string.h>

#include "save.h"

#define REC_MAX 16
#define REC_SIZE 4096

typedef struct {
  char name[32];
  int len;
  unsigned char data[REC_SIZE];
} Rec;

static Rec recs[REC_MAX];
static int rec_n = 0;

void app_begin(void) {}

int app_end(void) { return 0; }

int rec_load(const char *name, char *buf, int cap) {
  for (int i = 0; i < rec_n; i++) {
    if (!strcmp(recs[i].name, name)) {
      if (recs[i].len >= cap) return 0;
      memcpy(buf, recs[i].data, recs[i].len);
      buf[recs[i].len] = 0;
      return recs[i].len;
    }
  }
  return 0;
}

bool rec_store(const char *name, const char *buf, int len) {
  if (len < 0 || len > REC_SIZE) return false;
  for (int i = 0; i < rec_n; i++) {
    if (!strcmp(recs[i].name, name)) {
      memcpy(recs[i].data, buf, len);
      recs[i].len = len;
      return true;
    }
  }
  if (rec_n >= REC_MAX) return false;
  strncpy(recs[rec_n].name, name, sizeof recs[0].name - 1);
  recs[rec_n].name[sizeof recs[0].name - 1] = 0;
  memcpy(recs[rec_n].data, buf, len);
  recs[rec_n].len = len;
  rec_n++;
  return true;
}
