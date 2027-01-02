#!/bin/sh
# Capcom vs. SNK Pro for BananaOS on the RG DS Plus, on the top screen. Plays from your own disc or ROM set; says on the screen
# where they go when there are none. Select = coin (arcade), Start, Back = the port's menu (EXIT THE GAME there).
# With a movelist.bin (rgds/movelist/make_data.py makes it from your disc): the move list on the bottom screen during a match
DIR=/roms/ports/cvspro-rgds
cd "$DIR" || exit 1
[ -f log.txt ] && mv -f log.txt log.old.txt
[ -f cvspro.cfg ] || cp defaults/cvspro.cfg cvspro.cfg
export HOME="$DIR" SDL_VIDEO_DRIVER=kmsdrm SDL_AUDIO_DRIVER=alsa SDL_AUDIO_ALSA_DEFAULT_DEVICE=plughw:1
export SDL_VIDEO_DISPLAY_PRIORITY="${BANANA_TOP:-DSI-2}"
[ -f movelist.bin ] && export CVSPRO_LIST_DISPLAY="${BANANA_BOTTOM:-DSI-1}" CVSPRO_LIST_DATA="$DIR/movelist.bin"
# the speaker accepts 44100 Hz but plays it at 48000: sound 9% fast, and gaps
export SDL_ALSA_RATE=48000
# this build's own 32-bit libraries: BananaOS has none
export LIBGL_DRIVERS_PATH="$DIR/rt/dri" GBM_BACKENDS_PATH="$DIR/rt/gbm" __EGL_VENDOR_LIBRARY_FILENAMES="$DIR/rt/50_mesa.json"
# plain textures: with the driver's compressed ones (AFBC) every small sprite tile cost a GPU job, and frames came late
export PAN_MESA_DEBUG=noafbc
export MESA_SHADER_CACHE_DIR="$DIR/cache" RGDS_SAY_PADS="$DIR/gamecontrollerdb.txt"
unset LD_LIBRARY_PATH LD_PRELOAD
say() { "$DIR/rgds-say" --wait --yes "Back" --no "" "$@" 2>>"$DIR/log.txt"; }
any() { for f in "$@"; do [ -f "$f" ] && return 0; done; return 1; }
A=roms/cvs
image=0; any $A/SNKGD_SL.BIN && image=1
chd=0; any $A/gdl-0004.chd $A/*/gdl-0004.chd && any $A/*.zip $A/*.pic && chd=1
dc=0; any disc/*.chd disc/*.CHD disc/*.gdi disc/*.GDI disc/*.cue disc/*.CUE disc/*.iso disc/*.ISO disc/*.bin disc/1ST_READ.BIN && dc=1
if [ $image$chd$dc = 000 ]; then
  say "Capcom vs. SNK Pro needs your game" "Put one of these on the SD card, in roms/ports/cvspro-rgds/:" "" \
    "  roms/cvs/  the arcade set: gdl-0004.chd and cvsgd.zip" "" \
    "  disc/  your Japanese Dreamcast disc (T-1247M), or one with the English patch: CHD, GDI or CUE with its tracks" "" \
    "Then start the game again."
  exit 0
fi
# the first start unpacks a CHD beside itself: about 300 MB more on the card
if [ $image = 0 ] && { [ $chd = 1 ] || any disc/*.chd disc/*.CHD; } && ! any disc/1ST_READ.BIN; then
  free=$(df -m "$DIR" | awk 'NR==2 {print $4}')
  if [ "${free:-9999}" -lt 300 ]; then
    say "Not enough free space" "The first start unpacks your disc and needs about 300 MB free. The card has $free MB."
    exit 0
  fi
  "$DIR/rgds-say" --wait --yes "Start" --no "Back" "First start: unpacking your game" \
    "This is done once and can take several minutes. The screen stays black until the game appears." "" \
    "Please leave the handheld on and charged." 2>>"$DIR/log.txt" || exit 0
fi

# the menu's launch sound may still hold the speaker (no dmix): wait up to 3 s for it
i=0
while [ $i -lt 30 ] && ls -l /proc/[0-9]*/fd 2>/dev/null | grep -q '/dev/snd/pcmC[0-9]D[0-9]p'; do sleep 0.1; i=$((i+1)); done
# local overrides
[ -f "$DIR/env.sh" ] && . "$DIR/env.sh"
T0=$(date +%s)
./cvspro >> "$DIR/log.txt" 2>&1
S=$?
# it quit at once with an error: the end of its log on the screen
if [ $S -ne 0 ] && [ $(( $(date +%s) - T0 )) -lt 15 ]; then
  say "Capcom vs. SNK Pro stopped" "It quit as it started. The end of its log:" "" "$(tail -n 8 "$DIR/log.txt" | cut -c1-120)"
fi
exit 0
