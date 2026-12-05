#!/usr/bin/env bash
# Simulateur hote de Genumi : compile l'interface reelle (320x240) pour PC,
# injecte des touches et capture l'ecran en PNG. Aucun Java, aucune calculatrice.
#
# Usage :
#   bash tools/sim/run_sim.sh --keys "exe:letter:..." [--out prefix] [--every N] [--count N]
set -e
cd "$(dirname "$0")/../.."
SC="${SIM_SCRATCH:-C:/Users/UTILISATEUR/AppData/Local/hermes/cache/scratch}"
mkdir -p "$SC/sim"

# Le faux eadk.h doit passer AVANT celui du SDK.
# Le main() de l'app est renomme app_main : uniquement pour src/main.c, sinon
# le pilote (sim_main.c) verrait son propre main() renomme aussi.
# Sous Windows, la CRT de mingw exige WinMain : on fournit ce point d'entree.
cat > "$SC/sim/winmain.c" <<'EOF'
#include <windows.h>
int main(int argc, char **argv);
int WINAPI WinMain(HINSTANCE h, HINSTANCE p, LPSTR cmd, int show) {
  (void)h; (void)p; (void)cmd; (void)show;
  return main(__argc, __argv);
}
EOF

CF="-std=gnu99 -O1 -Itools/sim -Isrc"
mkdir -p "$SC/sim/obj"
gcc $CF -Dmain=app_main -c src/main.c -o "$SC/sim/obj/main_app.o"
for f in meta suggest kb engine dict tutor courses advanced; do
  gcc $CF -c "src/$f.c" -o "$SC/sim/obj/$f.o"
done
gcc $CF -c tools/sim/host_sim.c -o "$SC/sim/obj/host_sim.o"
gcc $CF -c tools/sim/sim_main.c -o "$SC/sim/obj/sim_main.o"
gcc $CF -c tools/sim/save_sim.c -o "$SC/sim/obj/save_sim.o"
gcc $CF -c "$SC/sim/winmain.c" -o "$SC/sim/obj/winmain.o"
rm -f "$SC/sim/genumi_sim.exe"
gcc -o "$SC/sim/genumi_sim.exe" \
    "$SC/sim/obj/main_app.o" "$SC/sim/obj/meta.o" "$SC/sim/obj/suggest.o" "$SC/sim/obj/kb.o" \
    "$SC/sim/obj/engine.o" "$SC/sim/obj/dict.o" "$SC/sim/obj/tutor.o" "$SC/sim/obj/courses.o" \
    "$SC/sim/obj/advanced.o" "$SC/sim/obj/host_sim.o" "$SC/sim/obj/sim_main.o" \
    "$SC/sim/obj/save_sim.o" "$SC/sim/obj/winmain.o" \
    -lm

echo "simulateur compile: $SC/sim/genumi_sim.exe"
"$SC/sim/genumi_sim.exe" "$@"
