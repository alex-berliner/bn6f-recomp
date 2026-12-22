/* sound_setM4AControl_814EE2C before c67cb7547 (no sound: the unlock word went through the callee's r4). */
/* expect sound_setM4AControl_814EE2C: r4 */
/* ── sound_setM4AControl_814EE2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r12; bool z, n, c, v; } call_SampleFreqSet_814EDC0_result;
/* register form: generated wrapper: SampleFreqSet_814EDC0 has no typed C interface yet */
static inline call_SampleFreqSet_814EDC0_result call_SampleFreqSet_814EDC0(u32 r0) {
    R0 = r0;
    GUEST_CALL(SampleFreqSet_814EDC0);
    return (call_SampleFreqSet_814EDC0_result){ R1, R2, R3, R4, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sound_setM4AControl_814EE2C: bn6f 0814EE2C-0814EEC0.
 * Applies the control word in r0 to the M4A sound state block, then, if bits 16-19 are set,
 * forwards them to SampleFreqSet_814EDC0. The state is only touched when its magic word is intact.
 * r2 is passed in because the original leaves it unchanged on some paths. */

#define SOUND_STATE_MAGIC 0x68736D53u   /* "Smsh": the sound state block is initialised */

/* Values the adapter writes back: final r1 and r2, and the flags as two SET_FLAGS calls. */
typedef struct {
    u32 r1, r2;
    u32 flag_cmp_a, flag_cmp_b;   /* SET_FLAGS_CMP operands: set C and V (N and Z too) */
    u32 flag_nz;                  /* SET_FLAGS_NZ value: then set N and Z, keeping C and V */
} M4AControlResult;

static M4AControlResult sound_setM4AControl_core(u32 control, u32 r2_in) {
    M4AControlResult res;
    u32 state = LD32(A_byte_3007FF0);     /* pointer to the sound state block */
    u32 magic = LD32(state);

    if (magic != SOUND_STATE_MAGIC) {
        /* Not initialised: nothing is written. Flags are those of CMP(magic, MAGIC). */
        res.r1 = magic;
        res.r2 = r2_in;
        res.flag_cmp_a = magic;
        res.flag_cmp_b = SOUND_STATE_MAGIC;
        res.flag_nz = magic - SOUND_STATE_MAGIC;
        return res;
    }

    /* Mark the block busy (magic + 1) while it is being updated. */
    ST32(state, SOUND_STATE_MAGIC + 1);

    u32 out_r1 = magic;
    u32 out_r2 = r2_in;

    /* Bits 0-7: low 7 bits go to the byte at +5. */
    if (control & 0xFF)
        ST8(state + 5, control & 0x7F);

    /* Bits 8-11: nibble goes to +6, then 12 records of 0x40 bytes starting at +0x50 are zeroed. */
    if (control & 0xF00) {
        ST8(state + 6, (control >> 8) & 0xF);
        for (u32 i = 0; i < 12; i++)
            ST8(state + 0x50 + i * 0x40, 0);
        out_r1 = 0;
    }

    /* Bits 12-15: nibble goes to +7. */
    if (control & 0xF000)
        ST8(state + 7, (control >> 12) & 0xF);

    /* Bits 20-23: bits 20-21 go into bits 6-7 of the PWM control byte. */
    if (control & 0xB00000) {
        u32 pwm = A_SoundPWMControl + 1;
        out_r1 = LD8(pwm);
        ST8(pwm, (out_r1 & 0x3F) | ((control & 0x300000) >> 14));
        out_r2 = pwm;
    }

    /* Bits 16-19: frequency setup. The callee's own r4 is the address the block is restored to. */
    if (control & 0xF0000) {
        call_SampleFreqSet_814EDC0_result s = call_SampleFreqSet_814EDC0(control & 0xF0000);
        ST32(s.r4, SOUND_STATE_MAGIC);

        res.r1 = s.r1;
        res.r2 = s.r2;

        /* The callee's flags are the final flags. Restore C and V with CMP, then N and Z with NZ. */
        if (s.c) {
            res.flag_cmp_a = s.v ? 0x80000000u : 0;
            res.flag_cmp_b = s.v ? 1u : 0;
        } else {
            res.flag_cmp_a = s.v ? 0x7FFFFFFFu : 0;
            res.flag_cmp_b = s.v ? 0x80000000u : 1u;
        }
        res.flag_nz = s.n ? 0x80000000u : (s.z ? 0u : 1u);
    } else {
        ST32(state, SOUND_STATE_MAGIC);

        res.r1 = out_r1;
        res.r2 = out_r2;
        /* Last flag-setter is CMP(0, 0): Z=1, N=0, C=1, V=0. */
        res.flag_cmp_a = 0;
        res.flag_cmp_b = 0;
        res.flag_nz = 0;
    }
    return res;
}

/* sound_setM4AControl_814EE2C: r0 = control word, r2 = passed through when unchanged. */
Next sound_setM4AControl_814EE2C(void) {
    M4AControlResult res = sound_setM4AControl_core(R0, R2);
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_CMP(res.flag_cmp_a, res.flag_cmp_b);
    SET_FLAGS_NZ(res.flag_nz);
    RETURN_TO_CALLER();
}

