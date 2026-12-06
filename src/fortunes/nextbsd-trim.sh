#!/bin/sh
# nextbsd-trim.sh <fortune-mod-3.26.1.tar.gz> <dest>   (dest: src/fortunes/dist)
# Verify the upstream release tarball (GitHub's archive of tag
# fortune-mod-3.26.1), then copy the fortune files and the licence into dest.
# Re-run on each update (bump VERSION and SHA256 here and in NEXTBSD.md).
set -eu
TARBALL=${1:?usage: nextbsd-trim.sh <fortune-mod-VERSION.tar.gz> <dest>}
DEST=${2:?usage: nextbsd-trim.sh <fortune-mod-VERSION.tar.gz> <dest>}
VERSION=3.26.1
SHA256=dfb3347044d7ee9862513c5ac83fa4b851cf64849e0fd7202849ccce6d0e306b

if command -v sha256sum >/dev/null 2>&1; then
    got=$(sha256sum "$TARBALL" | cut -d' ' -f1)
else
    got=$(shasum -a 256 "$TARBALL" | cut -d' ' -f1)
fi
[ "$got" = "$SHA256" ] || { echo "SHA-256 mismatch for $TARBALL: $got" >&2; exit 1; }

mkdir -p "$DEST"; DEST=$(cd "$DEST" && pwd)
TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
tar -C "$TMP" -xzf "$TARBALL"
SRC="$TMP/fortune-mod-fortune-mod-$VERSION/fortune-mod"
[ -f "$SRC/datfiles/fortunes" ] || { echo "no datfiles/fortunes in $SRC" >&2; exit 1; }

find "$DEST" -mindepth 1 -delete
cd "$SRC"
{
    # the licence and what says which release this is
    printf '%s\n' COPYING.txt README ver.txt
    # the fortune files upstream installs as its regular set: every file in
    # datfiles/ itself. Not datfiles/off (the offensive set), datfiles/data
    # (a generator for one more file) or the build file.
    find datfiles -maxdepth 1 -type f ! -name CMakeLists.txt
} | sort | while IFS= read -r f; do
    mkdir -p "$DEST/$(dirname "$f")"
    cp -p "$f" "$DEST/$f"
done
echo "trimmed fortune-mod $VERSION into $DEST: $(find "$DEST" -type f | wc -l) files"
