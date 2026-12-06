# fortunes on NextBSD

**Source:** https://github.com/shlomif/fortune-mod, release tag
`fortune-mod-3.26.1`, as GitHub's archive
`https://github.com/shlomif/fortune-mod/archive/refs/tags/fortune-mod-3.26.1.tar.gz`.

| | |
|---|---|
| Version | 3.26.1 |
| Tag commit | `0e207e3a14e4777ae652224e983299be756130be` |
| SHA-256 | `dfb3347044d7ee9862513c5ac83fa4b851cf64849e0fd7202849ccce6d0e306b` (of the archive as downloaded) |
| Licence | BSD 4-Clause, University of California (`dist/COPYING.txt`) |

**Why:** NextBSD's `fortune` and `strfile` are FreeBSD's, in
`NextBSD-freebsd-compat`. FreeBSD ships them with one fortune file,
`freebsd-tips`, so plain `fortune`, which reads the file called `fortunes`,
prints "No fortunes found". This adds the classic collection
(nextbsd/nextbsd#831). Only the fortune files come from fortune-mod: its
`fortune` program is not built.

**What is vendored**, in `dist/`, 47 files. `nextbsd-trim.sh` produces it
after verifying the SHA-256:

- `datfiles/`: the 44 fortune files upstream installs as its regular set,
  every file in fortune-mod's `datfiles/` itself. Plain text, strings
  separated by a line holding `%`.
- `COPYING.txt`, `README`, `ver.txt`.

**Left out:** `datfiles/off/`, the offensive set; `datfiles/data/`, a
generator for one more file (`rules-of-acquisition`); and the programs
(`fortune/`, `util/`), their build files, tests and man pages.

## The index files

`fortune` reads a file through its index, `<file>.dat`, which `strfile`
makes. This repo cross-builds and can't run the target's `strfile`, so
`nextbsd-mkdat.c` (this repo's own, BSD-2-Clause) is compiled for the build
host and writes the same index: a 24-byte header (version 1, the number of
strings, the longest and shortest lengths, flags 0, the delimiter `%`), then
the offset of each string and of the end of the last, all big-endian.

Checked on NextBSD 27.0.0 (224): for each of the 44 files, and for
`freebsd-tips`, its output is byte for byte what `strfile <file>` writes.
Check again after an update, on a NextBSD machine:

```sh
cc -o mkdat nextbsd-mkdat.c
for f in dist/datfiles/*; do
    strfile "$f" /tmp/a.dat >/dev/null && ./mkdat "$f" /tmp/b.dat && cmp /tmp/a.dat /tmp/b.dat
done
```

## Install

`build_fortunes` in `build-contrib.sh` installs each file and its index,
mode 0444, into `/usr/share/games/fortune/`, beside compat's `freebsd-tips`.
Nothing there has the same name, so nothing in compat is replaced.

- `fortune` prints from `fortunes`.
- `fortune <name>` prints from one file (`fortune startrek`), `fortune -f`
  lists them, and `fortune /usr/share/games/fortune` draws from them all.

## Updating

1. Download the new tag's archive and take its SHA-256.
2. Set `VERSION` and `SHA256` in `nextbsd-trim.sh` and the table above, then
   `sh src/fortunes/nextbsd-trim.sh <tarball> src/fortunes/dist`.
3. Look at what changed in `datfiles/`: a new file is shipped as it is.
4. Run the check above on a NextBSD machine.
