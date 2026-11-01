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

## Table

| G | class | differs (digest) | cause | evidence | fix |
|---|---|---|---|---|---|
