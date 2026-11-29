#include <stdio.h>
#include <string.h>
#include "engine.h"
#include "dict.h"

static int failures = 0;
static char g_dummy[640];

static void expect_contains(const char *question, const char *needle) {
  char out[640];
  answer_for(question, out, sizeof out, false);
  if (!strstr(out, needle)) {
    fprintf(stderr, "FAIL: %s\n  attendu: %s\n  recu: %s\n", question, needle, out);
    failures++;
  }
}

static void expect_dict(const char *text, const char *needle) {
  char out[640];
  answer_for(text, out, sizeof out, false);
  if (!strstr(out, needle)) {
    fprintf(stderr, "FAIL dict: %s\n  attendu: %s\n  recu: %s\n", text, needle, out);
    failures++;
  }
}

int main(void) {
  expect_contains("cours de maths", "equations");
  expect_contains("cours de maths : calcul littéral", "a^2");
  expect_contains("génère 3 exercices de maths", "Exercice 1");
  expect_contains("P(A)=0.4, P(B)=0.5, P(A et B)=0.2, probabilité de A sachant B ?", "0,4");
  expect_contains("Un article coûte 80 € et est soldé à 25 %. Nouveau prix ?", "60");
  expect_contains("intégrale de x^2 de 0 à 3", "9");
  expect_dict("traduis l'ordinateur et la souris en anglais", "computer");
  expect_dict("traduis le clavier et l'écran en anglais", "keyboard");
  if (!failures) puts("features: OK");
  return failures ? 1 : 0;
}
