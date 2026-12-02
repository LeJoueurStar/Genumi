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
  expect_dict("traduis le chlore en anglais", "chlorine");
  expect_contains("f(x)=2x+1 calculer f(3)", "f(3)=7");
  expect_contains("triangle rectangle cotes 3 et 4 hypotenuse ?", "5");
  expect_contains("P(A)=0.7, P(B)=0.4, P(A et B)=0.3, P(A ou B) ?", "0,8");
  expect_contains("aller retour : aller a 80 km/h et retour a 100 km/h, vitesse moyenne ?", "88,88");
  expect_contains("combien de moles dans 36 g d'eau, M=18 ?", "2");
  expect_contains("U=12 V, I=0.5 A, resistance ?", "24");
  expect_contains("aide", "STI2D");
  expect_contains("que sais tu faire", "exercices");
  expect_contains("zzzz qwerty", "Je ne suis pas sûr");
  expect_contains("cours de mathematiques", "calcul litteral");
  expect_contains("1", "Calcul litteral");
  expect_contains("cours", "STI2D");
  expect_contains("123456789012345678901234567890+1", "123456789012345678901234567891");
  expect_contains("99999999999999999999*99999999999999999999", "9999999999999999999800000000000000000001");
  {
    char e1[640], e2[640];
    answer_for("génère 2 exercices de maths", e1, sizeof e1, false);
    answer_for("génère 2 exercices de maths", e2, sizeof e2, false);
    if (!strcmp(e1, e2)) { fprintf(stderr, "FAIL: exercices identiques pour la même demande\n"); failures++; }
  }
  if (!failures) puts("features: OK");
  return failures ? 1 : 0;
}
