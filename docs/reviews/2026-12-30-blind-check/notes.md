# Blind review notes, commit 50b4346fe (asm notes were written before the C was opened)
## Asm first: run 1-25
run1 copy words RelObj1+34..3C to self+34..3C. run2 call table[CurPhase byte] (2 entries). run3 if RelObj2!=0: EndObjectCurrentAnim(r0=it).
run4 sprite=r5+(TypeAndOff>>4<<4); r0=FrameFlags, &~C0 if AnimFrameTimer!=0; r1=r2=AnimationIndex.
run5 Param1==FF && RelObj2!=0: its Flags|=4; unpack(NameID)->r0,r1; teardown(r0,r1,1); freeMemory.
run6 byte6B++; if ==3C: byte6B=0, word ExtraVars=C. run7 attach(); state=5c(); bit1 set: CurAction=4,h CurPhase=0, check fn.
run8 call FreeOverworldMapObject. run9 list of 5-byte entries at (res+subframe[C]) + [that + frame*4]; stop at FF ->0,0; idx==r1 -> s8[1],s8[2]
run10 w=eMapTilesState[0], v=2000B40[9]; r0 +/- ((|v-80|*2*w)+(|v-80|*4))*2, + if v>=80
run11 updateShield(F0,20,2A,13,r4=byte_81331F4,r6=0x40000000). run12 (*tk.2004a8c)[i]=byte_20004E0[i]^6F, r0 kept
run13 upd(); sprites(); 813E8CC(h24); draw(); if h1E!=0&&b0!=18: t=200f3a0[7]; t in{50,FF,0}: b0!=10: b9=b9 (no-op). 813EA94(); oam(E40010,20002,h1E,h24,r4=8,r6=C000,r7=7C)
run14 u16 Timer<=50: Z+=8000. Timer--; if was 0: CurAction=4,h CurPhase=0. run15 h0A&0x200: scriptListRun(byte_802FCB4)
run16 3 rows x 4 digits, v=r1tbl16[h24+h20], FFFF->0 else bcd(h 802B5FC[v*8+row*2]); blank=A for leading 0 not last; copy(src=r0+digit*20, dst=6009A80+n*20, 20)
run17 eLinkState+58 word=4. run18 e=getCodeEntry(h3A+h38); h e[2]==0: r0=e,Z; else id=e[0]-90; ok=validate(id,w44,h28,h2C); r0=id, r1/flags=ok
run19 Flip=1; b60=PanelX+front; b61=PanelY; h6C=80DEA50[b62]; coords(b60,b61); calc(&34,x,y,0,h6C)->XVel,YVel,ZVel,h68; h66=h6C;h6A=0; CurAnim=b63={9,5,0,0}[b6E]
run20 LoadGFXAnims(tbl[r1]). run21 StepTimer-- ; if (timer-1)<=0: CurAnim=0, h HitElement=20
run22 r0==0: (X, Y+YVel) else (X+XVel, Y), Z -> panel; params&0x800000 -> spawnHitbox(px,py). run23 SetPET(0,7,8B)
run24 200ace0 X,Y,Z = player's; if flag 1719 clear: sel_02=facing&7. run25 call tbl[r4[1]] 2 entries
## Asm first: unrun 1-12
u1 b[r7+1]==0: StepTimer=low half of ScratchVar; CurAnim=12; spawn t1_5(r4=16,r5,r7=obj+4C); b[r7+1]=4. Timer--; if (t-1)<0: h[r7+0]=4
u2 draw([74]); mask(8)==0 -> 1. chat state==0: runScript(86C580C,33), clear 1725, w[84]=8, b9=1; else b9=0; -> 0
u3 h@2,b@4,b@5; b@1==1 take else give; script+=6; ->1. u4 copyScript(); BAE2(0); B522(A); B674(28); A8B4(1)
u5 SetNaviStats(curNavi,60,1). u6 b5=3C,b2=4. u7 spawnRegion(PX,PY,Elem,0,r4=6050A01,r6=Damage word,r7=1)
u8 Is_init NZ -> 0 (stay); Z -> script+1, 1. u9 stats += 200DCF0 halves: h42+=[0]; 1:[2]max4; 2:[8]max4; 3:[A]max4; B:[4]maxA; A:[6]max8; [C]->7=30;[E]->1C=1;[10]->1B=1;[12]->23=1;[14]->7=34
u10 spawnType4(2C); if ok PX=r0,PY=r1,Elem=r2,Rel1=r5,Alliance=r5's,Damage=r6,ChipID w=r7; returns r0=obj, r5 kept
u11 any of h 2010420[0..3] >=168 -> 1 else 0. u12 r0..r3 = 4 halves at [803F77C]
## Asm first: unrun 13-25
u13 w44-=2; w40++; if >=8 (signed): w40=0; fade(34,20); sound(91); h2=C. always: push record. u14 v=b[ *2010CC0 + A + 200AF80[4] ]; >E5->4; >=80->3; >19->2; else 1
u15 fade active (Z)->ret (beq). else 813D90C(1); 8147F98(); 803DCE8(C,3,2,0); 803DCD8('E5RB',2000,0); 81322E8(); 803EF60(); b3=4;bC=0; rfu_orFlags(1); save init(0); *MainJumptable=28
u16 Copy(6770+8 -> r5+30,20); Copy(+28 -> r5+90,20); b10=count(10,30); b11=count(11,90)
u17 b3==0: runScript(87370C0, navi+73), b3=4; else mask(80)==0 -> b1=4,h2=0. u18 h[r4+18]=(s16 sin[(frame&1FE)])>>4; old=h[r5+14];cur=h[r4+16];[r5+14]=cur; d=max(old-cur,0); h[r4+1A]-=2+d
u19 Timer--; ==0: act 4, phase 0. u20 sprite b3 &=~20. u21 w0=4. u22 runScript(2030860, r0)
u23 read SRAM(E007E00 -> 2006710, 28 bytes); compare 14 bytes EXE6 vs eInfoTextSavedTimestamp; ne->fail; sum=eCheck; eCheck=0; sum bytes 27..0 of 2006710; eq -> set 172E,0; else clear 172E,1
u24 w24--; <=0: b0=3; setAnim(0); load; C,10,14=28,2C,30; b8=4. always sprite_update. u25 b[r1+24]=*(p=[r1+40]); p++
# Comparison and classes (stage 1: run 1-25, unrun 1-25). Stage 2 not done: no confirmed behavior error.
Read in batches: asm of a batch, notes, then its C. Function names in the asm were visible, so not fully blind.
Typed callees' bodies were not reviewed, only their adapters' register order. run26-40: asm read, C not opened, not classified.
BEHAVIOR: none.
NAME/COMMENT, run
- run4: "flip bits" (0xC0). FrameFlags & 0x80 is the animation-end bit: asm31.s:10810 and 10863 test it to advance CurAnim / destroy.
- run11: "effect context" is the object (r5); PARAM_FIRST/SECOND 2A/13 are byte offsets in it (y halfword, anim state byte). "verify against ROM" is settled: word at 81346FC = 0x40000000. Callee's `height` is the X position (r0<<16, OAM attr1).
- run14: adapter comment says it returns timer, out value, flags; it returns nothing.
- run21: HitElement=20/AttackElement=0 is a halfword store of the attack STEP and its init flag (StepAndInitFlag); sibling steps write 1C, 20.
- run22: "exported signature carries the attack vars as a u32 address": it is AIAttackVars *.
NAME/COMMENT, unrun
- unrun1: HitElement/AttackElement again = step/init flag; dispatcher ai_attackDelayedElementDispatch does ldrb r0,[r7,#0]; ldr r1,[r1,r0]. "delayed element" follows from it.
- unrun5: comment says it leaves block address, value, pointer; adapter leaves nothing; NAVI_STATS_BLOCK_ADDRESS unused.
- unrun7: damage_disabler / "damage-counter disabler" is the whole damage word (r6), callee's `damage`.
- unrun16: "the exported interface passes a number": it is ListRecord *.
AWKWARD run: 1 3 6 7 8 15 18 19 20 23; unrun: 2 4 6 8 9 11 12 13 15 17 23
FINE run: 2 5 9 10 12 13 16 17 24 25; unrun: 3 10 14 18 19 20 21 22 24 25
Checked and refuted: unrun8, unrun11 leave R0 unset (callers read only Z, then overwrite/pop r0); unrun13 passes slot 0 to SetScreenFade (adapter: always 0);
run16 passes copy type 3 (callee sets r3=3); run5 drops r2=1 (callee overwrites r2); unrun4 r1-r3 chain into sub_803B522 matches all 3 paths of sub_803BAE2; unrun1 HitElement is u16 in its record.
run2, run25: table index past the end jumps to garbage in the original, C does nothing: not counted.
