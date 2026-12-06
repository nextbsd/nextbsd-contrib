/*
 * nextbsd-mkdat.c: make a fortune file's .dat index on the build host.
 *
 * Copyright (c) 2026, Joseph Maloney
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * fortune(6) reads strings from a text file through an index, <file>.dat,
 * that strfile(8) makes. NextBSD's fortune and strfile are FreeBSD's, built
 * for the target; this repo cross-builds and can't run them. This writes the
 * same index, byte for byte, as `strfile <file>` does with no options: a
 * 24-byte header (version 1, number of strings, longest and shortest length,
 * flags 0, the delimiter '%'), then the offset of each string and of the end
 * of the last one, all big-endian (32-bit header fields, 64-bit offsets).
 *
 * It reads the file as strfile does, in fgets() pieces of at most 255
 * bytes: a piece that is exactly "%\n" ends a string, and an empty string
 * is skipped.
 *
 *     nextbsd-mkdat source_file output_file
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void
put32(FILE *f, uint32_t v)
{
	unsigned char b[4] = { v >> 24, v >> 16, v >> 8, v };

	if (fwrite(b, 1, 4, f) != 4) { perror("write"); exit(1); }
}

static void
put64(FILE *f, uint64_t v)
{
	put32(f, (uint32_t)(v >> 32));
	put32(f, (uint32_t)v);
}

int
main(int argc, char **argv)
{
	char line[257], *sp;
	FILE *in, *out;
	uint64_t pos, last = 0, len;
	uint32_t n = 0, longest = 0, shortest = 0xffffffff;
	unsigned char stuff[4] = { '%', 0, 0, 0 };

	if (argc != 3) {
		fprintf(stderr, "usage: nextbsd-mkdat source_file output_file\n");
		return 2;
	}
	if ((in = fopen(argv[1], "r")) == NULL) { perror(argv[1]); return 1; }
	if ((out = fopen(argv[2], "w")) == NULL) { perror(argv[2]); return 1; }
	if (fseek(out, 24, SEEK_SET) != 0) { perror(argv[2]); return 1; }
	put64(out, 0);
	n++;
	do {
		sp = fgets(line, 256, in);
		if (sp == NULL || (sp[0] == '%' && sp[1] == '\n')) {
			pos = (uint64_t)ftello(in);
			len = pos - last - (sp != NULL ? strlen(sp) : 0);
			last = pos;
			if (len == 0)
				continue;
			put64(out, pos);
			n++;
			if (longest < len)
				longest = (uint32_t)len;
			if (shortest > len)
				shortest = (uint32_t)len;
		}
	} while (sp != NULL);
	n--;
	if (n == 0)
		shortest = 0;
	if (fseek(out, 0, SEEK_SET) != 0) { perror(argv[2]); return 1; }
	put32(out, 1);
	put32(out, n);
	put32(out, longest);
	put32(out, shortest);
	put32(out, 0);
	if (fwrite(stuff, 1, 4, out) != 4) { perror("write"); return 1; }
	if (fclose(out) != 0) { perror(argv[2]); return 1; }
	return 0;
}
