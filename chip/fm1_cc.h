/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* FM1_INLINE: register helpers that must inline into their caller, so the
 * SFR access sequence (and its timing, in ISRs and IRQ-off sections) is the
 * one written at the call site; -Os would otherwise out-line a helper with
 * several callers. RAM-resident code (.ram_text) may only use these, never
 * a called helper (build.py checks .ram_text for calls). */
#pragma once

#define FM1_INLINE static inline __attribute__((always_inline))

/* fm1_opaque: x as it is, through a value the compiler can not see into, so a bound applied after it (x & 15) is
 * kept even where the compiler could prove it: a RAM index masked where it is used survives a loop count spilled to
 * the stack and read back wrong (the second core's misread, fm1_cpu1.h; DRIFT's voice_run, 11-28). No code: an
 * empty asm with x in a register */
FM1_INLINE unsigned int fm1_opaque(unsigned int x)
{
    __asm__ volatile("" : "+r"(x));
    return x;
}
