#pragma once
#include "cpu.h"

#define REG16(a) (*(volatile u16 *)(a))
#define REG32(a) (*(volatile u32 *)(a))
/* As bn6f_structs.h defines them (tools/abi/gen_structs.py), token for token: main_frame.c includes both. */
#define REG_DISPSTAT (*(volatile u16 *)0x04000004u)
#define REG_KEYCNT (*(volatile u16 *)0x04000132u)
#define REG_IME (*(volatile u16 *)0x04000208u)
#define REG_WAITCNT (*(volatile u16 *)0x04000204u)
#define BIOS_IRQ_VECTOR REG32(0x03007FFC)

#define ARM_CODE __attribute__((target("arm")))
/* Hot code: ARM state, executed from IWRAM (32-bit bus, no wait states). */
#define IWRAM_CODE __attribute__((section(".iwram"), target("arm"), noinline))

void gba_boot(void) __attribute__((noreturn));
void irq_entry(void);
