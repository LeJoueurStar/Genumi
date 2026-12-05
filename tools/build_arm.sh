#!/usr/bin/env bash
# Build ARM sans `make` (utile quand make manque dans le shell Hermes Windows).
set -e
cd "$(dirname "$0")/.."
NWLINK=(node -r 'C:/Users/UTILISATEUR/nwpre.js' 'C:/Users/UTILISATEUR/nwtools/node_modules/nwlink/bin/nwlink')
EADK=(-mthumb -mfloat-abi=hard -mcpu=cortex-m7 -mfpu=fpv5-sp-d16 '-IC:/Users/UTILISATEUR/nwtools/node_modules/nwlink/dist/eadk')
build() {
  v=$1; icon=$2; out=$3; bd=output/$v
  mkdir -p "$bd/src"
  if [ "$v" = visible ]; then NAME_DEF='-DNW_APP_NAME="Genumi"'; else NAME_DEF='-DNW_APP_NAME=""'; fi
  CFLAGS=(-std=gnu99 "${EADK[@]}" -O2 -Wall -DPLATFORM_DEVICE=1 -Isrc -Isrc/common -fdata-sections -ffunction-sections "$NAME_DEF")
  objs=()
  for f in src/main.c src/meta.c src/suggest.c src/save.c src/kb.c src/engine.c src/dict.c src/tutor.c src/courses.c src/advanced.c; do
    o="$bd/src/${f#src/}"; o="${o%.c}.o"
    arm-none-eabi-gcc "${CFLAGS[@]}" -c "$f" -o "$o"
    objs+=("$o")
  done
  "${NWLINK[@]}" png-icon-o "$icon" "$bd/icon.o"
  sec=$(arm-none-eabi-readelf -SW "$bd/icon.o" | grep -o '\.rodata\.eadk[^ ]*' | head -1)
  arm-none-eabi-objcopy --set-section-flags "$sec"=alloc,load,readonly,data "$bd/icon.o" "$bd/icon.o.ro"
  mv "$bd/icon.o.ro" "$bd/icon.o"
  arm-none-eabi-gcc "${CFLAGS[@]}" -Wl,--relocatable -nostartfiles --specs=nano.specs -Wl,-e,main -Wl,-u,eadk_app_name -Wl,-u,eadk_app_icon -Wl,-u,eadk_api_level -Wl,--gc-sections "${objs[@]}" "$bd/icon.o" -o "$bd/$out.nwa"
}
build invisible genumi_flat.png Genumi_invisible
build visible genumi_visible.png Genumi_visible
stat -c '%n %s' output/invisible/Genumi_invisible.nwa output/visible/Genumi_visible.nwa
