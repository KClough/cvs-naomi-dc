#!/bin/sh
# Builds Capcom vs. SNK Pro for the RG DS Plus (BananaOS): a 32-bit ARM program with its own 32-bit libraries, since BananaOS has
# none, in a container. Writes rgds/out/cvspro-rgds-v<VERSION>.zip, which holds no disc, ROM or save.
set -eu
cd "$(dirname "$0")"
V=$(cat VERSION)
docker image inspect cvspro-rgds-build >/dev/null 2>&1 || docker build -t cvspro-rgds-build .
rm -rf out/stage; mkdir -p out/dl out/stage
docker run --rm -v "$PWD/..:/src" -w /src/rgds cvspro-rgds-build sh inside.sh
S=out/stage/roms/ports; D=$S/cvspro-rgds
cp "Capcom vs. SNK Pro (RG DS Plus).sh" $S/
cp launch.sh $D/; cp -R defaults $D/; cp gamecontrollerdb.txt $D/
cp ../LICENSE $D/LICENSE; cp ../ports/NOTICE.md $D/NOTICE.md; cp README.md $D/README.md; cp SDL-LICENSE.txt $D/rt/licenses/SDL3.txt
echo "$V" > $D/VERSION
mkdir -p $D/roms/cvs $D/disc
printf 'The arcade set goes here: gdl-0004.chd and cvsgd.zip.\n' > "$D/roms/cvs/PUT YOUR ARCADE SET HERE.txt"
printf 'Your Japanese Dreamcast disc (T-1247M), or one with the English patch, goes here: CHD, GDI or CUE with its tracks.\n' > "$D/disc/PUT YOUR DREAMCAST DISC HERE.txt"
chmod 755 "$S/Capcom vs. SNK Pro (RG DS Plus).sh" $D/launch.sh $D/cvspro $D/rgds-say $D/rt/ld-linux-armhf.so.3
rm -f out/cvspro-rgds-v*.zip*
(cd out/stage && find . -name .DS_Store -delete && zip -q -9 -X -r ../cvspro-rgds-v$V.zip roms)
(cd out && shasum -a 256 cvspro-rgds-v$V.zip > cvspro-rgds-v$V.zip.sha256)
ls -l out/cvspro-rgds-v$V.zip
