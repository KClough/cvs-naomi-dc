# Capcom vs. SNK Pro on the RG DS Plus

A build of [gibletto's Capcom vs. SNK Pro port](https://github.com/gibletto/cvs-naomi-dc) for the Anbernic RG DS Plus running
[BananaOS](https://github.com/Bananalinux/BananaLinux), as a Ports entry on the top screen. The decompilation and the port
are gibletto's work; this adds a build for the handheld, the changes below and a launcher. Tested on the RG DS Plus only.
Its source is the `rgds` branch of [KClough/cvs-naomi-dc](https://github.com/KClough/cvs-naomi-dc/tree/rgds/rgds). gibletto
doesn't support this build: please don't take problems that only it has to the original project.
**Report problems with this build [here](https://github.com/KClough/cvs-naomi-dc/issues).**

**No disc, ROM or save is included.** You need your own copy of the game.

## Install

1. Download `cvspro-rgds-v...zip` from [Releases](https://github.com/KClough/cvs-naomi-dc/releases).
2. Unzip it into the top folder of the SD card that holds BananaOS, the one with the `roms` folder in it. If your computer
   asks about the `roms` folder, choose to merge, not to replace: replacing it would delete the games in it.
3. Add your game, one of these:

   - the arcade set in `roms/ports/cvspro-rgds/roms/cvs/`: `gdl-0004.chd` and `cvsgd.zip`;
   - or your Japanese Dreamcast disc (T-1247M), or one with the English patch, in `roms/ports/cvspro-rgds/disc/`: CHD, GDI or
     CUE with its tracks.

4. Put the card back and start **Ports > Capcom vs. SNK Pro (RG DS Plus)**. If it isn't there, restart the handheld. Without a game in place, it
   says on the screen what goes where.

The first start unpacks a CHD once (about 300 MB more on the card). The screen stays black while it does, for some minutes with a
disc, so leave the handheld on and charged.

The game has also been offered to the BananaOS Store. Until it's accepted there, install it by hand as above.

**Update:** close the game and unzip the new version the same way, merging the folders. Your saves, `cvspro.cfg` and game
files stay, since the zip has none of them.

**Remove:** delete the folder `roms/ports/cvspro-rgds` and `roms/ports/Capcom vs. SNK Pro (RG DS Plus).sh`. Your saves and game files are in that folder, so
copy what you want to keep first.

## Controls

Select = coin (arcade), Start = start, Back = the port's menu. To quit: Back, R1 for SETTINGS, EXIT THE GAME. (Up to release
0.1.2, Select + Start quits too.)

## Move list on the bottom screen

In this source, not in release 0.1.2 yet. During a match the bottom screen shows the moves of the fighter in play, in the chosen
groove and with the handheld's buttons. Tap PREV or NEXT for another page, the opponent's picture for their list.

The letters, portraits, screens and signs are read from your own game as it starts: nothing to prepare, and the build doesn't
hold them. It works with each version, a little differently:

- the Dreamcast disc with the English patch: the signs are the patch's, fists and feet for the buttons;
- the Japanese Dreamcast disc: the buttons are coloured discs;
- the arcade set, which has no command list of its own: the signs are drawn by this port, and the portraits are the arcade's.

The moves are in English in all three, with the names of Justin Gibbins's translation.

## What changed from gibletto's 1.1.0

- The handheld's Back button opens and closes the port's menu, in place of Select + R1 and L3 + R3 (`ports/port/sdl/input_sdl.c`).
- The move list on the second screen (`ports/port/sdl/movelist.c`, `movelist_draw.c`,
  `movelist_game.c`, `movelist_moves.h`).
- Pictures are drawn by a second thread (`ports/port/render/rd_gl1_rec.h`, `ports/port/sdl/gl_sdl.c`), up to one picture later
  on the screen; one core alone was too slow on some screens. `threads = no` in the .cfg turns it off.
- That thread tells the driver which vertices each draw uses (`glDrawRangeElements`), and the launcher turns off the driver's
  texture compression (`PAN_MESA_DEBUG=noafbc`). Each small sprite tile was slow without that, and a new pose has dozens.
- CRT LOOK, in the menu's DISPLAY page: scanlines and a light mask over the picture, off, light or strong. It starts off
  (`crt_look` in the .cfg; `ports/port/sdl/crt_gl.c`).
- SDL 3.4.22 is built with `sdl-alsa.patch`: the speaker accepts 44100 Hz but plays it at 48000, which made the sound 9 %
  fast and full of gaps. The launcher asks for 48000 (`SDL_ALSA_RATE`).
- The game is a 32-bit program and BananaOS has no 32-bit libraries, so `rt/` carries them (Debian 13's glibc, Mesa and
  ALSA). Only Mesa is changed: `mesa-tiler-patch.py` gives this GPU finer tiler bins, as newer Mesa does. `rt/SOURCES.txt` lists the packages and their sources, `rt/licenses/` their licences.

It draws at 640x480, scaled to 1024x768. Measured with the Dreamcast version: the title screen, menus and fights at
about 60 pictures a second, with no late picture in a 41-second fight.

## Build

You need Docker. Run `rgds/build.sh`; it writes the release zip in `rgds/out/`. The program only runs from
`/roms/ports/cvspro-rgds`, because the path of its libraries is part of it.

## Licence

GNU AGPL-3.0 (`LICENSE`), as gibletto's project; it covers the contributors' own work only, see `NOTICE.md`. The names and
characters belong to Capcom and SNK, who have nothing to do with this.
