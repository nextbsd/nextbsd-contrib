# Vendored sources & licences

`nextbsd-contrib` vendors third-party programs NextBSD ships in base, each
**under its own upstream licence**, preserved in-tree under `src/<name>/dist/`.
NextBSD's own patches to a component (only pkg has any, in
`src/pkg/patches/`) are under that component's licence.
Those files and their headers are authoritative; this table records provenance
and does not relicense anything.

The top-level **`LICENSE` (BSD 2-Clause)** covers only what this repo authors:
`build-contrib.sh`, the `nextbsd-trim.sh` scripts, `NEXTBSD.md` notes,
`src/fortunes/nextbsd-mkdat.c`,
`scripts/`, `.claude/skills/`, `.github/workflows/`, this `NOTICE.md` and
`README.md`.

| Component | Upstream | Version | Licence |
|---|---|---|---|
| `sudo` | apple-oss-distributions/sudo, trimmed to sudo + visudo | `sudo-114.100.11` (upstream 1.9.17p2) | ISC-style "Sudo license" (`src/sudo/dist/LICENSE.md`) |
| `pico` | Alpine (alpineapp.email), trimmed to pico | `alpine-2.26` (pico 5.09) | Apache-2.0 (`src/pico/dist/LICENSE`; c-client parts `src/pico/dist/imap/LICENSE`, Apache-2.0) |
| `zsh` | zsh.org release tarball; four GPL-licensed completion files left out | 5.9.2 | zsh licence, MIT-like (`src/zsh/dist/LICENCE`) |
| `zsh-autosuggestions` | zsh-users/zsh-autosuggestions | v0.7.1 | MIT (`src/zsh-autosuggestions/dist/LICENSE`) |
| `zsh-completions` | zsh-users/zsh-completions; every file header checked, none copyleft | 0.36.0 | zsh licence (`src/zsh-completions/dist/LICENSE`), with BSD, MIT, Apache-2.0 and ISC per-file headers |
| `zsh-syntax-highlighting` | zsh-users/zsh-syntax-highlighting, trimmed to the plugin and its seven highlighters | 0.8.0 | BSD 3-Clause (`src/zsh-syntax-highlighting/dist/COPYING.md`) |
| `libevent` | libevent release tarball (GitHub `release-2.1.13-stable`), trimmed to libevent_core; linked statically into tmux, not installed | 2.1.13-stable | BSD 3-Clause (`src/libevent/dist/LICENSE`). That file also lists `arc4random.c` under an ISC-style ("OpenBSD") licence and the Windows timer code in `evutil_time.c` under MIT; `include/event2/dns.h` states it is public domain |
| `tmux` | tmux release tarball (GitHub `3.8`), minus fuzzers, docs and other-platform sources | 3.8 | ISC (`src/tmux/dist/COPYING`) |
| `netdumpd` | markjdb/netdumpd (github.com/markjdb/netdumpd), commit `99dd0da99be7612b1feb52e4f71db308415e0259`, minus `etc/`, `client/` and `mktar` | 2023-10-27 snapshot (FreeBSD port `ftp/netdumpd` 20220406 plus SPDX headers) | BSD 2-Clause, in each file's header; upstream has no separate licence file. Copyright Sandvine Incorporated (2005–2011), Dell EMC (2016–2018), Mark Johnston (2018, `kerneldump_compat.h`) and, for `cap_dns.c` and `cap_dns.h` (from FreeBSD's libcasper), The FreeBSD Foundation (2012–2013) |
| `fortunes` | shlomif/fortune-mod (github.com/shlomif/fortune-mod), tag `fortune-mod-3.26.1`: its regular fortune files only, without the offensive set and without its programs | 3.26.1 | BSD 4-Clause, University of California (`src/fortunes/dist/COPYING.txt`) |
| `pkg` | freebsd/pkg, tag `2.8.4` (`e1d90eb706cbb4588bbd71bf205843b751c0be51`), minus libecc's test vectors; four NextBSD patches (`src/pkg/patches/`): pkg only from NextBSD, configuration in `/private/etc`, a `${MACHINE}` config variable, and packages not from NextBSD only under `/usr/local/` and `/var/` | 2.8.4 | BSD 2-Clause (`src/pkg/dist/COPYING`). Bundled under `src/pkg/dist/external/`, each with its own notice: sqlite (public domain), libucl, libder, linenoise (BSD 2-Clause), libfetch (BSD 3-Clause), uthash (BSD 1-Clause style), lua, picosat, yxml (MIT), blake2 (CC0 / OpenSSL / Apache-2.0, at the user's option), libecc (dual BSD 2-Clause / GPL-2.0, used under BSD) |
