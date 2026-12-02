/* Mode cours : liste les chapitres d'une matière, ouvre un chapitre, génère des exercices. */
#include <string.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include "courses.h"
#include "advanced.h"

typedef struct { const char *title; const char *body; } Lesson;
typedef struct { const char *key; const char *name; const Lesson *lessons; int n; } Subject;

static const Lesson L_MATHS[] = {
  {"calcul litteral", "Calcul litteral|But : remplacer des nombres par des lettres puis simplifier.|Identites remarquables : (a+b)^2=a^2+2ab+b^2 ; (a-b)^2=a^2-2ab+b^2 ; a^2-b^2=(a-b)(a+b).|Exemple : (x+3)^2 = x^2+6x+9."},
  {"equations et inequations", "Equations|1er degre : ax+b=c -> ax=c-b -> x=(c-b)/a.|2e degre : ax^2+bx+c=0, delta=b^2-4ac ; si delta>0 : x1=(-b-rac(delta))/2a, x2=(-b+rac(delta))/2a.|Inequation : on garde le sens, on inverse en multipliant par un negatif."},
  {"fonctions et probabilites", "Fonctions|Une fonction f associe a chaque x un unique f(x). Image, antecedent, variations, signe.|Probabilites : P(A)=cas favorables/cas possibles.|Conditionnelle : P(A sachant B)=P(A et B)/P(B) si P(B)>0."},
  {"geometrie et statistiques", "Geometrie|Triangles : Pythagore a^2+b^2=c^2 ; Thales rapports conserves.|Aires : rectangle Lxl, triangle (b*h)/2, disque pi*r^2.|Stats : moyenne, mediane, ecart type, probabilites."},
};
static const Lesson L_PHY[] = {
  {"cinematique et forces", "Cinematique|v=d/t, d=v*t, t=d/v. Unite SI : m, s, m/s.|Forces : P=m*g (g=9,81 N/kg) ; F=m*a (2e loi de Newton)."},
  {"electricite et energie", "Electricite|Loi d'Ohm : U=R*I. Puissance P=U*I, energie E=P*t.|R serie : R=R1+R2 ; parallele : 1/R=1/R1+1/R2.|Rendement : eta=E utile/E recue."},
  {"ondes et lumiere", "Ondes|f=1/T ; lambda=v/f. Son ~340 m/s, lumiere ~3e8 m/s.|Lentilles : 1/f=1/do+1/di ; grandissement gamma=di/do."},
  {"mecanique et gravitation", "Travail et energie|W=F*d*cos(alpha) ; Ec=1/2*m*v^2 ; Ep=m*g*h.|Gravitation : F=G*m1*m2/r^2. Periode pendule simple T=2*pi*rac(L/g)."},
};
static const Lesson L_CHIM[] = {
  {"structure de la matiere", "Atome : noyau (protons+, neutrons) + electrons-. Z protons, A nucleons, isotope meme Z.|Ions : cation perd e-, anion gagne e-. Molecule = assemblage d'atomes."},
  {"reactions chimiques", "Equation bilan : conservation des atomes et des charges.|Reactifs -> produits. Exemple : 2 H2 + O2 -> 2 H2O.|Avancement, reactif limitant, tableau d'avancement."},
  {"solutions et ph", "Concentration C=n/V (mol/L) ; n=m/M.|pH=-log[H3O+] ; acide donne H3O+, base capte H3O+.|Titrage, equivalence."},
  {"chimie organique", "Familles : alcane CnH2n+2, alcene, alcool, acide carboxylique.|Nomenclature, chaines carbonees, isomerie.|Reactions : combustion, addition, substitution, esterification."},
};
static const Lesson L_SVT[] = {
  {"cellule et genetique", "Cellule : membrane, cytoplasme, noyau (ADN).|ADN : double helice, bases A,T,G,C ; gene = portion d'ADN.|Division : mitose (2 cellules identiques), meiose (gametes)."},
  {"evolution et biodiversite", "Evolution : variation + selection naturelle + derive genetique.|Speciation, arbre du vivant, biodiversite et menaces."},
  {"corps humain et sante", "Systemes : nerveux, musculaire, circulatoire, respiratoire, digestif, immunitaire.|Homeostasie, nutrition, maladies, prevention."},
  {"ecologie et climat", "Ecosysteme : biotope + biocenose, chaines alimentaires, cycles (C,N,O).|Changement climatique : effet de serre, consequences, solutions."},
};
static const Lesson L_HIST[] = {
  {"revolution et empire", "1789 : prise de la Bastille, Droits de l'Homme, fin de l'Ancien Regime.|Napoleon : Empire 1804, Code civil, guerres, chute 1815."},
  {"guerres mondiales et guerre froide", "1914-1918 : tranchées, traite de Versailles 1919.|1939-1945 : WWII, Shoah, Resistance, Liberation 1944, ONU.|Guerre froide 1947-1991 : USA/URSS, mur de Berlin 1989."},
  {"decolonisation et monde contemporain", "Decolonisation apres 1945 : independances, non-alignement.|Mondialisation, ONU, UE, enjeux ecologiques et numeriques."},
  {"citoyennete", "Republique : liberte, egalite, fraternite ; laicite, droits et devoirs.|Institutions francaises et europeennes, vote, engagement."},
};
static const Lesson L_GEO[] = {
  {"mondialisation", "Flux de marchandises, capitaux, informations, personnes.|Acteurs : etats, multinationales, ONG, villes globales.|Inégalités et territoires gagnants/perdants."},
  {"villes et territoires", "Urbanisation, metropolisation, periurbanisation.|Amenagements, transports, logements, mixite sociale."},
  {"france et europe", "Territoires francais, regions, outre-mer.|UE : 27 etats, marche unique, euro, politiques communes."},
  {"risques et amenagements", "Risques naturels et technologiques, vulnerabilite, prevention.|Amenagement durable : sobriete, energies renouvelables, mobilites."},
};
static const Lesson L_FR[] = {
  {"grammaire et conjugaison", "Classes de mots : nom, verbe, adjectif, determinant, pronom, adverbe.|Temps : present, imparfait, passe simple, futur, conditionnel, subjonctif.|Accords : sujet/verbe, participe passe avec etre/avoir."},
  {"analyse litteraire", "Genre : theatre (comedie/tragedie), roman, poesie, essai.|Figures de style : comparaison, metaphore, hyperbole, antithese.|Arguments : these, exemples, refutation."},
  {"expression ecrite", "Redaction : introduction (accroche, these), developpement (2-3 parties), conclusion.|Connecteurs logiques, registre de langue, relecture."},
  {"lecture et interpretation", "Lire un texte : contexte, genre, enonciation, champs lexicaux.|Comprendre l'implicite, les points de vue, les valeurs."},
};
static const Lesson L_ANG[] = {
  {"vocabulaire et grammaire", "The, a/an, pluriels, comparatif/superlatif, prepositions.|Present simple/continuous, past simple/continuous, present perfect."},
  {"verbes irreguliers", "be/was/were, have/has/had, do/did/done, go/went/gone, eat/ate/eaten...|Methode : apprendre par familles phonetiques."},
  {"comprehension et expression", "Reading : skimming, scanning, inference.|Writing : mail, article, story : structure claire, connecteurs."},
  {"culture anglophone", "UK/USA : institutions, fetes, symboles, medias, diversite.|English as a global language."},
};
static const Lesson L_PHI[] = {
  {"bonheur et liberte", "Bonheur : Epicure, stoiciens, Kant (devoir), utilitarisme.|Liberte : libre arbitre, determinisme, Spinoza, Sartre (existence precede l'essence)."},
  {"connaissance et verite", "Raison vs experience : Descartes, Hume, Kant.|Science : hypothese, experimentation, falsifiabilite (Popper)."},
  {"ethique et politique", "Devoir (Kant) vs morale des vertus (Aristote).|Contrat social : Hobbes, Locke, Rousseau ; etat de droit."},
  {"art et existence", "Art et technique : Platon, Hegel, Benjamin.|Beauté, sublime, art engage ; sens de la vie, absurde (Camus)."},
};
static const Lesson L_STI[] = {
  {"i2d", "I2D|Information et numerique : donnees, capteurs, actionneurs, chaine d'information, traitement, objets connectes.|Codage binaire/hexadecimal, reseaux, protocoles, cloud, securite."},
  {"itec", "ITEC|Innovation technologique et eco-conception : besoin, fonctions, contraintes, choix materiaux, cout, cycle de vie, eco-conception."},
  {"ac", "AC|Architecture et construction : structure porteuse, enveloppe, confort thermique/acoustique, energie du batiment, plans, maquette, chantier."},
  {"ee", "EE|Energie et environnement : sources, production, transport, stockage, reseaux, rendement, empreinte carbone, sobriete.|Grandeurs : P=U*I, E=P*t, rendement = utile/recue."},
  {"sin", "SIN|Signaux et information : capteur -> conditionneur -> CAN -> traitement -> actionneur.|Echantillonnage, filtrage, modulation, quantification, traitement numerique du signal."}
};
static const Subject SUBJECTS[] = {
  {"maths", "Maths", L_MATHS, 4},
  {"sti2d", "STI2D", L_STI, 5},
  {"physique chimie", "Physique-Chimie", L_PHY, 4},
  {"physique", "Physique", L_PHY, 4},
  {"chimie", "Chimie", L_CHIM, 4},
  {"svt", "SVT", L_SVT, 4},
  {"histoire", "Histoire", L_HIST, 4},
  {"geographie", "Geographie", L_GEO, 4},
  {"francais", "Francais", L_FR, 4},
  {"anglais", "Anglais", L_ANG, 4},
  {"philo", "Philosophie", L_PHI, 4},
};
#define NSUB (int)(sizeof SUBJECTS / sizeof SUBJECTS[0])

static char g_subj[32] = "";
static int g_lesson = -1;
static int g_off = 0;
static uint32_t g_ex_seq = 0;
void course_set_ex_seq(uint32_t v) { g_ex_seq = v; }
__attribute__((weak)) void course_ex_persist_hook(uint32_t seq) { (void)seq; }

void course_reset(void) { g_subj[0] = 0; g_lesson = -1; g_off = 0; }

static void put(char *o, int cap, const char *s) { int n=(int)strlen(s); if(n>cap-1)n=cap-1; memcpy(o,s,n); o[n]=0; }
static void add(char *o, int cap, const char *s) { int l=(int)strlen(o), n=(int)strlen(s); if(l+n>cap-1)n=cap-1-l; if(n>0){memcpy(o+l,s,n); o[l+n]=0;} }
static bool has(const char *q, const char *k) { return strstr(q, k) != NULL; }
static const Subject *find_key(const char *key) {
  for (int i = 0; i < NSUB; i++) if (!strcmp(SUBJECTS[i].key, key)) return &SUBJECTS[i];
  return NULL;
}
static const Subject *find_subject(const char *q) {
  if (strstr(q, "mathematique")) { const Subject *s = find_key("maths"); if (s) return s; }
  if (has(q, " sti2d ") || has(q, " i2d ") || has(q, " itec ") || has(q, " sin ") || has(q, " ee ") || has(q, " ac ")) {
    const Subject *s = find_key("sti2d"); if (s) return s;
  }
  if (has(q, " physique-chimie ") || has(q, " physique chimie ")) { const Subject *s = find_key("physique chimie"); if (s) return s; }
  for (int i = 0; i < NSUB; i++) if (strstr(q, SUBJECTS[i].key)) return &SUBJECTS[i];
  if (g_subj[0]) for (int i = 0; i < NSUB; i++) if (!strcmp(SUBJECTS[i].key, g_subj)) return &SUBJECTS[i];
  return NULL;
}
static const char *after_key(const char *q, const char *key) {
  const char *p = strstr(q, key);
  return p ? p + strlen(key) : q;
}
static void trim(const char **p) { while (**p == ' ') (*p)++; }
static bool title_in(const char *r, const char *t) {
  if (strlen(t) <= 5) { char k[64]; snprintf(k, sizeof k, " %s ", t); return strstr(r, k) != NULL; }
  return strstr(r, t) || strstr(t, r);
}

bool course_answer(const char *q, char *out, int cap) {
  if (!has(q, "cours") && g_subj[0]) {
    const Subject *gs = find_subject(q);
    if (gs) {
      const char *r = q; trim(&r); int idx = -1;
      if (r[0] >= '1' && r[0] <= '9' && (r[1] == ' ' || r[1] == 0)) idx = r[0] - '1';
      else for (int i = 0; i < gs->n && idx < 0; i++) if (title_in(r, gs->lessons[i].title)) idx = i;
      if (idx >= 0 && idx < gs->n) {
        put(out, cap, "Cours "); add(out, cap, gs->name); add(out, cap, " : "); add(out, cap, gs->lessons[idx].title); add(out, cap, "|");
        const char *body = gs->lessons[idx].body; int len = (int)strlen(body);
        int room = cap - 1 - (int)strlen(out); if (room < 0) room = 0; if (room > len) room = len;
        add(out, cap, body);
        strncpy(g_subj, gs->key, sizeof g_subj - 1); g_subj[sizeof g_subj - 1] = 0; g_lesson = idx; g_off = room;
        if (room < len) add(out, cap, "|... (tape « suite »)"); else g_lesson = -1;
        return true;
      }
    }
  }
  if (advanced_answer(q, out, cap)) return true;
  if (has(q, "suite") && g_lesson >= 0 && g_subj[0]) {
    const Subject *s = find_subject(g_subj);
    const char *body = s->lessons[g_lesson].body;
    int len = (int)strlen(body);
    int start = g_off;
    if (start >= len) { put(out, cap, "Fin du chapitre."); g_lesson = -1; g_off = 0; return true; }
    int n = cap - 1 - start; if (n < 0) n = 0; if (start + n > len) n = len - start;
    if (n > cap - 1) n = cap - 1;
    memcpy(out, body + start, n); out[n] = 0; g_off = start + n;
    if (g_off < len) add(out, cap, "|... (tape « suite »)");
    else { g_lesson = -1; g_off = 0; }
    return true;
  }
  bool course_word = has(q, "cours");
  bool any_key = strstr(q, "mathematique") != NULL;
  for (int i = 0; i < NSUB; i++) if (strstr(q, SUBJECTS[i].key)) any_key = true;
  if (has(q, " sti2d ") || has(q, " i2d ") || has(q, " itec ") || has(q, " sin ") || has(q, " ee ") || has(q, " ac ")) any_key = true;
  if (course_word && !any_key) {
    put(out, cap, "Cours disponibles :|");
    for (int i = 0; i < NSUB; i++) { char num[8]; num[0]='1'+i; num[1]=0; add(out, cap, num); add(out, cap, ") "); add(out, cap, SUBJECTS[i].name); if (i+1<NSUB) add(out, cap, "|"); }
    add(out, cap, "|Tape « cours de <matiere> » pour ouvrir une matiere.");
    return true;
  }
  const Subject *s = find_subject(q);
  bool bare = false;
  if (!course_word && s) {
    const char *r = q; trim(&r);
    if (r[0] >= '1' && r[0] <= '9' && (r[1] == ' ' || r[1] == 0)) bare = true;
    else for (int i = 0; i < s->n; i++) if (title_in(r, s->lessons[i].title)) { bare = true; break; }
  }
  if (!s || (!course_word && !bare)) return false;
  const char *rest = after_key(q, s->key); trim(&rest);
  if (!strstr(q, s->key)) rest = q;
  int idx = -1;
  if (rest[0] >= '1' && rest[0] <= '9' && (rest[1] == ' ' || rest[1] == 0)) idx = rest[0] - '1';
  else for (int i = 0; i < s->n && idx < 0; i++) if (title_in(rest, s->lessons[i].title)) idx = i;
  bool list = (!*rest || has(rest, "liste") || has(rest, "titre") || has(rest, "quels"));
  if (!list && idx < 0 && course_word && !strstr(q, s->key)) list = true;
  if (list) {
    put(out, cap, "Cours de "); add(out, cap, s->name); add(out, cap, " :|");
    for (int i = 0; i < s->n; i++) { char num[8]; num[0]='1'+i; num[1]=0; add(out, cap, num); add(out, cap, ") "); add(out, cap, s->lessons[i].title); if (i+1<s->n) add(out, cap, "|"); }
    add(out, cap, "|Tape un numero ou un titre. « exercices de "); add(out, cap, s->key); add(out, cap, " » pour t'entraîner.");
    strncpy(g_subj, s->key, sizeof g_subj - 1); g_subj[sizeof g_subj - 1] = 0; g_lesson = -1; g_off = 0;
    return true;
  }
  if (idx < 0 || idx >= s->n) return false;
  put(out, cap, "Cours "); add(out, cap, s->name); add(out, cap, " : "); add(out, cap, s->lessons[idx].title); add(out, cap, "|");
  const char *body = s->lessons[idx].body; int len = (int)strlen(body);
  int room = cap - 1 - (int)strlen(out); if (room < 0) room = 0; if (room > len) room = len;
  add(out, cap, body);
  strncpy(g_subj, s->key, sizeof g_subj - 1); g_subj[sizeof g_subj - 1] = 0; g_lesson = idx; g_off = room;
  if (room < len) add(out, cap, "|... (tape « suite »)");
  else g_lesson = -1;
  return true;
}

static uint32_t hash_str(const char *s) { uint32_t h = 2166136261u; for (; *s; s++) h = (h ^ (uint8_t)*s) * 16777619u; return h; }
static int rnd(uint32_t *s) { *s = *s * 1664525u + 1013904223u; return (int)((*s >> 16) % 1000); }

bool exercise_answer(const char *q, char *out, int cap) {
  if (!has(q, "exercice")) return false;
  const Subject *s = find_subject(q);
  const char *key = s ? s->key : "maths";
  int count = 3; const char *p = strstr(q, "exercice"); if (p) { p += 8; while (*p == ' ') p++; if (*p >= '1' && *p <= '9') count = *p - '0'; }
  if (count < 1) count = 1; if (count > 5) count = 5;
  uint32_t seed = hash_str(q) ^ (0x9e3779b9u * (++g_ex_seq));
  course_ex_persist_hook(g_ex_seq);
  put(out, cap, "Exercices de "); add(out, cap, s ? s->name : "Maths"); add(out, cap, " :|");
  for (int i = 0; i < count; i++) {
    int a = 2 + rnd(&seed) % 8, b = rnd(&seed) % 17 - 8, x = rnd(&seed) % 9 - 4, c = a * x + b;
    int pc = 5 + rnd(&seed) % 95, base = 20 + rnd(&seed) % 980;
    int L = 2 + rnd(&seed) % 20, W = 2 + rnd(&seed) % 15;
    int v = 30 + rnd(&seed) % 90, t = 1 + rnd(&seed) % 5;
    char line[160]; line[0] = 0;
    if (strstr(key, "math")) {
      int k = rnd(&seed) % 3;
      if (k == 0) { char b2[16]; b2[0]='+'; b2[1]=0; if (b<0){b2[0]='-';b2[1]=0;} snprintf(line,sizeof line,"Exercice %d : resoudre %dx%s=%d. Solution : x=%d.", i+1,a,b>=0?"+":"",b<0?-b:b,c,x); }
      else if (k == 1) snprintf(line,sizeof line,"Exercice %d : calculer %d%% de %d. Solution : %d.", i+1,pc,base,(pc*base)/100);
      else snprintf(line,sizeof line,"Exercice %d : aire d'un rectangle %d m x %d m. Solution : %d m^2.", i+1,L,W,L*W);
    } else if (strstr(key, "phys")) {
      int k = rnd(&seed) % 3;
      if (k == 0) snprintf(line,sizeof line,"Exercice %d : distance a %d km/h pendant %d h. Solution : %d km.", i+1,v,t,v*t);
      else if (k == 1) { int m = 2 + rnd(&seed) % 20; snprintf(line,sizeof line,"Exercice %d : P = m*g avec m=%d kg. Solution : %d N.", i+1,m,m*10); }
      else { int R = 2 + rnd(&seed) % 20, I = 1 + rnd(&seed) % 5; snprintf(line,sizeof line,"Exercice %d : U=R*I avec R=%d ohm, I=%d A. Solution : %d V.", i+1,R,I,R*I); }
    } else if (strstr(key, "chim")) {
      snprintf(line,sizeof line,"Exercice %d : calculer n=m/M pour m=%d g et M=18 g/mol. Solution : %d mol.", i+1,18*(1+rnd(&seed)%5),1+rnd(&seed)%5);
    } else {
      snprintf(line,sizeof line,"Exercice %d : Definir puis expliquer : %s. Solution : fiche du cours.", i+1, s && s->n ? s->lessons[rnd(&seed)%s->n].title : "theme du cours");
    }
    add(out, cap, line); if (i+1 < count) add(out, cap, "|");
  }
  return true;
}
