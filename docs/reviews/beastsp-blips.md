# beastsp route: the 11 one-checkpoint blips

Port ROM c20d9d18 (germandell check/blip.gba), route tools/traces/beastsp.trace.
Cold-run digests: germandell /tmp/tmp.6yw9In7H7g/{orig,test}.txt (`digest game=N ... pal= vram= oam=`),
digest-point dumps `skew_{orig,test}_G.bin` next to them (palette 0x400, VRAM 0x18000, OAM 0x400).

## Method and what was found

1. Digest point vs program point. `--digest-every` hashes memory at the start of the hardware
   frame in which the game counter reads G. `--dump-mem-at-when` dumps at the program point right
   after the counter incremented to G (the main_ strh). Cold dumps with the latter for G-3..G+3
   (check/blipdump.sh; check/blipan.py compares ewram/iwram/vram/pal/oam, sound ranges
   excluded) are byte-identical orig vs port for every blip but 1118500 (see there). So the game
   state is the same and the digest differs only because of where in the frame it was sampled.
2. Every blip differs only in VRAM 0x06008020..0x060084c0 (2 to 37 tiles, 40..1184 bytes; palette
   and OAM identical). At the digest point the port's bytes equal the original's at G-1
   (e.g. 9000: 41 of 41 differing bytes, 1118500: 1136 of 1136), i.e. the tile upload that
   the original has finished by the time the counter reads G is not yet done in the port.
3. Writer (9000, cold orig and port, `--watch-writes 0x06008035 4 8998 8999`, `--trace-branches`):
   the same BIOS CpuSet (swi thunk 0x0814D8B4 -> 0x0C1C, system mode, main thread, not the IRQ)
   writes the same bytes with source in eDecompBuffer2013A00 (0x02013A64) into VRAM 0x06008020..0x06008060, in both builds.
   The original does it in the hardware frame labelled 8999 (hw 9161), i.e. in the same
   hardware frame in which the counter goes to 9000; the port does it in the frame labelled
   9000 (hw 10188): its counter increment happened at the end of the previous hardware frame
   and the post-increment work (this CpuSet) spills into the next one.
4. The port runs slower than the original in these frames: port hw minus orig hw (the lag) grows by
   2..16 hardware frames in the 20 game frames after each blip G, against 0-1 before it
   (table below; from the two digest files). A frame that overruns the hardware frame moves the
   digest sampling point relative to the game's work.
5. Second and third confirmations from save states (`--save-state-every 5000` cold on both sides,
   then `--load-state S --resume-game-frame S --watch-writes`, check/blipst.sh):
   - 141200: the original writes all 81 changed VRAM bytes (CpuSet, pc 0xC08/0xC1C) in hw 1209
     (label 141199); the port writes 32 in hw 1368 (label 141199) and the other 49 in hw 1369
     (label 141200). The hardware-frame boundary falls in the middle of the upload, which is why the
     digest matches neither G-1 nor G for that checkpoint.
   - 540020: original 66 byte writes all in hw 19 (label 540019); port 26 in hw 19 and 40 in hw 20
     (label 540020).
   The same code writes the same data in both; only the hardware frame it lands in differs.

## Table

| G | class | differs (digest) | cause | evidence | fix |
|---|---|---|---|---|---|
| 9000 | TIMING | VRAM 0x6008035..5f (41 B) | upload lands one hw frame later in the port; digest at G still has orig(G-1) bytes (41/41) | skew dump; cold --watch-writes 0x06008035 (8998..9001) both sides; lag +2 in G..G+20 | none |
| 141200 | TIMING | VRAM 0x6008020..82ff (698 B) | upload split across the hw-frame boundary in the port (32 B in hw 1368, 49 in hw 1369), orig whole in hw 1209: matches neither G-1 nor G | save-state watch-writes above; dumps G-3..G+3 identical | none |
| 142640 | TIMING | VRAM 0x6008020..84bf (1181 B) | same upload (37 tiles); 1181/1181 bytes equal orig(G-1) | skew dump; dumps G-3..G+3 identical | none |
| 222000 | TIMING | VRAM 0x6008040..823f (511 B) | same; 511/511 equal orig(G-1) | skew dump; dumps identical | none |
| 512360 | TIMING | VRAM 0x6008040..823f (404 B) | same; 404/404 equal orig(G-1) | skew dump; dumps identical | none |
| 513100 | TIMING | VRAM 0x6008020..84bf (1183 B) | same, upload partly done (1151 B = orig(G-1), rest mid-copy) | skew dump; dumps identical | none |
| 514020 | TIMING | VRAM 0x6008020..84bf (1181 B) | same, partly done (644 B = orig(G-1), 637 B = orig(G+1) bytes) | skew dump; dumps identical | none |
| 540020 | TIMING | VRAM 0x6008026..805f (40 B) | port upload split: 26 B in the same hw frame, 40 B one hw frame later | save-state watch-writes above; dumps identical | none |
| 1118500 | TIMING | VRAM 0x6008035..84bf (1136 B) | 1136/1136 bytes = orig(G-1). EWRAM shows 8 differing bytes (0x20077bf..f8) but that is residue in the m4a mix buffer (0x2006EF8.., see handoff_report.md:246): no write to it in 40 frames on either side, it comes and goes (none at 600000, 1000000, 1080000; 5 B at 0x2007038 at 800000; 4 B at 1050000), and iwram/vram/pal/oam are identical at G-3..G+3 | skew dump; dumps; save-state diffs (check/blipchk.sh) | none |
| 1134020 | TIMING | VRAM 0x6008026..805f (40 B) | 32 of 40 bytes = orig(G-1), rest mid-upload | skew dump; dumps (blipd2) identical | none |
| 1138040 | TIMING | VRAM 0x6008026..805f (40 B) | 40/40 = orig(G-1) | skew dump; dumps (blipd2) identical | none |

Group: all 11 share one cause (there is no 512360/513100/514020-specific bug): the same VRAM
tile-animation upload (CpuSet from eDecompBuffer2013A00 into 0x06008020.., 2 to 37 tiles) lands in a
different hardware frame than in the original.

## Why the port is a frame off, and a possible fix

The port needs more hardware frames for these game frames (lag growth after G, from the digest files:
9000 +2, 141200 +3, 142640 +4, 222000 +2, 512360 +2, 513100 +4, 514020 +5, 540020 +3, 1118500 +2,
1134020 +3, 1138040 +14 hw frames over the 20 game frames following G, against 0..1 before G; 1138040's
extra frames are a separate long frame). The game increments its counter and does the upload in the
same main-loop iteration; when the port's iteration runs long the counter increment falls before the
hardware-frame boundary and the CpuSet after it. Making the port faster is not cheap.

Not applied, proposal (tooling, not port): take the digest where the game finishes frame G instead
of at the hardware-frame start, i.e. at the program point `--dump-mem-at-when` uses for G+1 (right
after the counter reaches G+1; state is then independent of the port's speed). At that point
the state of all 11 blips is identical (dumps G-3..G+3 in blipd/blipd2), so the 11 would disappear
and `lockstep.sh`'s timing_only() heuristic would be unnecessary. Its current check fails
for 141200, 513100, 514020, 540020, 1134020 because the port is caught inside the upload.

## Result

No REAL blip: no port code changed, no rebuild, so no new cold run was needed; the cold
run of c20d9d18 (11 isolated one-checkpoint VRAM-only differences, rest identical to 1855000)
stands. Remaining blips after this work: the same 11, all TIMING.

Reproduction files (germandell ~/recomp-handoff/check): blipdump.sh/blipdump2.sh (cold dumps G-3..G+3),
blipan.py (compare), blipst.sh + blipchk.sh (save states and per-state EWRAM compare),
blipw2.sh (watch-writes).

## Reviewer check (mask width)

blipan.py's "sound" mask is EWRAM 0x02007E00..0x02033600, much wider than the m4a mix
buffer (unk_2006EF8 .. ePaletteBuffer 0x02008170) and covering game data. Rechecked every blip
with only 0x02006EF8..0x02008170 masked, G-3..G+3, check/blipd and check/blipd2: the only other
EWRAM bytes that differ are 1 to 5 bytes in 0x0201089a..0x020108b2 (off_2010890 m4a music
player block), 0x02010a1c (off_2010A08 block) and 0x02010b90 (byte_2010B90, the SFX request
byte read by asm00_0.s:92). All are sound-driver state, which lockstep does not compare, so the
TIMING verdict stands. Future EWRAM compares should mask those sound blocks, not 0x02007E00..0x02033600.

## Fix landed (2026-11-01)

The proposal above is in: lockstep's checkpoints are now sampled at the end of game frame G
(`mgba_run --digest-point end`: right after the store that makes the counter read G + 1, found
by the write to the counter in both ROMs; `LOCKSTEP_DIGEST=start` keeps the old sampling). Same
port ROM (c20d9d18 build, identical to check/blip.gba): beastsp to 1855000 is OK, 92750
checkpoints, 0 mismatches, no timing excuse (timing_only() now runs only in start mode), and
the other 16 routes pass. The c20d9d18 bug reintroduced still fails beastsp `--from 619200 --to
619400` (8 of 11 checkpoints, first at 619260). For comparison, `LOCKSTEP_DIGEST=start` with the
same runner and ROM also exits OK, with all 11 blips excused by timing_only() (the mid-upload ones
through its "equals the original at G-1 and G+1" clause, so the check above that it fails for
141200, 513100, 514020, 540020, 1134020 does not hold for that clause).
