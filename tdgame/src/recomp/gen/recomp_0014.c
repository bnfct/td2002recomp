/**
 * Test Drive Overdrive (race) - Recompiled code chunk 14
 * Functions: 208 (0x000FB6FD - 0x00200102)
 */

#define RECOMP_GENERATED_CODE
#include "recomp_funcs.h"
#include <math.h>

/**
 * sub_000FB6FD
 * Original: 0x000FB6FD - 0x000FB71F (34 bytes, 11 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FB6FD(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FB6FD: ;
    PUSH32(esp, esi);
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x000FB704u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FB6FEu); } /* indirect call */
    }

loc_000FB704: ;
    edx = MEM32(esp + 8);
    esi = MEM32(edx);
    { uint32_t _d = MEM32(edx + 4), _r = _d & 0;
      MEM32(edx + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    SET_LO8(ecx, LO8(eax));
    MEM32(edx + 8) = esi;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x000FB719u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FB713u); } /* indirect call */
    }

loc_000FB719: ;
    eax = esi;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FB71F
 * Original: 0x000FB71F - 0x000FB78C (109 bytes, 47 insns)
 * CC: cdecl, 3 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FB71F(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    int _cf = 0; /* carry flag */

loc_000FB71F: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, esi);
    esi = MEM32(ebp + 8);
    _cf = 0; /* xor clears CF */
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(esi + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 4), eax (32-bit) */
    _cf = (int)(_fa < _fb);
    if (CMP_NE(_fa, _fb)) goto loc_000FB739; /* jne: not equal / not zero */

loc_000FB72D: ;
    ecx = MEM32(ebp + 0xC);
    MEM32(ecx) = eax;
    ecx = MEM32(ebp + 0x10);
    MEM32(ecx) = eax;
    goto loc_000FB787;

loc_000FB739: ;
    PUSH32(esp, ebx);
    PUSH32(esp, edi);
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x000FB741u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FB73Bu); } /* indirect call */
    }

loc_000FB741: ;
    ecx = MEM32(esi + 8);
    ebx = MEM32(ebp + 0xC);
    ecx = ~ecx;
    { uint32_t _s = MEM32(esi);
      _cf = 0; /* logical op clears CF */
      ecx = ecx & _s;
      _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM32(ebx) = ecx;
    edx = MEM32(esi);
    ecx = MEM32(ebp + 0x10);
    edx = ~edx;
    { uint32_t _s = MEM32(esi + 8);
      _cf = 0; /* logical op clears CF */
      edx = edx & _s;
      _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM32(ecx) = edx;
    edi = MEM32(esi + 4);
    { uint32_t _s = MEM32(esi + 8);
      _cf = 0; /* logical op clears CF */
      edi = edi & _s;
      _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _s = MEM32(esi);
      _cf = 0; /* logical op clears CF */
      edi = edi & _s;
      _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    _cf = 0; /* logical op clears CF */
    edx = edx | edi;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(ecx) = edx;
    { uint32_t _d = MEM32(ebx), _r = _d | edi;
      _cf = 0; /* logical op clears CF */
      MEM32(ebx) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */ }
    ecx = MEM32(esi);
    { uint32_t _d = MEM32(esi + 4), _r = _d & 0;
      _cf = 0; /* logical op clears CF */
      MEM32(esi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM32(esi + 8) = ecx;
    SET_LO8(ecx, LO8(eax));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x000FB778u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FB772u); } /* indirect call */
    }

loc_000FB778: ;
    eax = MEM32(ebx);
    ecx = MEM32(ebp + 0x10);
    { uint32_t _s = MEM32(ecx);
      _cf = 0; /* logical op clears CF */
      eax = eax | _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */ }
    POP32(esp, edi);
    _cf = (int)((eax) != 0);
    eax = (uint32_t)(0u - (uint32_t)(eax));
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* neg result */
    eax = _cf ? 0xFFFFFFFF : 0; /* sbb self (CF extend) */ _fb = 0;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sbb result */
    _cf = (int)((eax) != 0);
    eax = (uint32_t)(0u - (uint32_t)(eax));
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* neg result */
    POP32(esp, ebx);

loc_000FB787: ;
    POP32(esp, esi);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 16; return; /* ret 12 */

}

/**
 * sub_000FB78C
 * Original: 0x000FB78C - 0x000FB7C3 (55 bytes, 27 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FB78C(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FB78C: ;
    { uint32_t _d = MEM8(edx), _r = _d & ((0) & 0xFFu);
      MEM8(edx) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    eax = 0xFA784;
    PUSH32(esp, edi);
    edi = eax;
    esi = 0xFA790;
    SET_LO8(ebx, 0); /* xor self */
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, esi (32-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_000FB7B7; /* jae: above or equal (unsigned >=) */

loc_000FB7A4: ;
    edi = MEM32(eax);
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FB7B0; /* je: equal / zero */

loc_000FB7AA: ;
    _fa = (uint32_t)(MEM8(edi)) & 0xFFu; _fb = (uint32_t)(LO8(ecx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edi), LO8(ecx) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FB7BD; /* je: equal / zero */

loc_000FB7AE: ;
    SET_LO8(ebx, LO8(ebx) + 1);
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */

loc_000FB7B0: ;
    _fb = (uint32_t)(4) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 4;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, esi (32-bit) */
    if (CMP_B(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FB7B5u); goto loc_000FB7A4; } /* jb: below (unsigned <) */

loc_000FB7B7: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */

loc_000FB7B9: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp += 4; return; /* ret */

loc_000FB7BD: ;
    MEM8(edx) = LO8(ebx);
    eax = MEM32(eax);
    { RECOMP_BACK_EDGE(0x000FB7C1u); goto loc_000FB7B9; }

}

/**
 * sub_000FB7C3
 * Original: 0x000FB7C3 - 0x000FB7EE (43 bytes, 20 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FB7C3(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FB7C3: ;
    eax = 0xFA784;
    PUSH32(esp, esi);
    edx = eax;
    esi = 0xFA790;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, esi (32-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_000FB7E6; /* jae: above or equal (unsigned >=) */

loc_000FB7D4: ;
    edx = MEM32(eax);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FB7DF; /* je: equal / zero */

loc_000FB7DA: ;
    _fa = (uint32_t)(MEM32(edx + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(edx + 4), ecx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FB7EA; /* je: equal / zero */

loc_000FB7DF: ;
    _fb = (uint32_t)(4) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 4;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, esi (32-bit) */
    if (CMP_B(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FB7E4u); goto loc_000FB7D4; } /* jb: below (unsigned <) */

loc_000FB7E6: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    POP32(esp, esi);
    esp += 4; return; /* ret */

loc_000FB7EA: ;
    eax = MEM32(eax);
    POP32(esp, esi);
    esp += 4; return; /* ret */

}

/**
 * sub_000FB7EE
 * Original: 0x000FB7EE - 0x000FB816 (40 bytes, 13 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FB7EE(void)
{
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FB7EE: ;
    edx = MEM32(esp + 4);
    PUSH32(esp, edi);
    PUSH32(esp, 0x58);
    POP32(esp, ecx);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    edi = edx + 0x10;
    { uint32_t _c = ecx, _e = edi; uint32_t _v = eax;
    if (!g_df && (uint64_t)_e + (uint64_t)_c * 4u <= 0xFD000000u) {
      { uint32_t *_p = (uint32_t*)XBOX_PTR(_e); uint32_t _i; for (_i = 0; _i < _c; _i++) _p[_i] = _v; }
      edi = _e + _c * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < _c; _i++) MEM32(_e + _i*_st) = _v;
      edi = _e + _c * _st; }
    ecx = 0; } /* rep stosd */
    MEM32(edx + 0xC) = 4;
    eax = MEM32(0x1E00F8);
    MEM32(edx + 8) = eax;
    MEM32(0x1E00F8) = edx;
    POP32(esp, edi);
    esp += 8; return; /* ret 4 */

}

/**
 * sub_000FB816
 * Original: 0x000FB816 - 0x000FB8AC (150 bytes, 58 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FB816(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FB816: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = MEM32(esp + 0x10);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FB824u); RECOMP_ABI_CALL(0x000FC8E1u, sub_000FC8E1); /* call 0x000FC8E1 */

loc_000FB824: ;
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x10) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x10 (32-bit) */
    if (CMP_B(_fa, _fb)) goto loc_000FB831; /* jb: below (unsigned <) */

loc_000FB82D: ;
    _fb = (uint32_t)(0x10) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 0x10;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    ecx++;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */

loc_000FB831: ;
    eax = ecx + eax * 2;
    ecx = MEM32(0x1E3104);
    PUSH32(esp, ebx);
    eax = eax + eax * 2;
    PUSH32(esp, 1);
    esi = ecx + eax * 4;
    PUSH32(esp, 2);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FB84Cu); RECOMP_ABI_CALL(0x000FC86Bu, sub_000FC86B); /* call 0x000FC86B */

loc_000FB84C: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ebx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FB89A; /* je: equal / zero */

loc_000FB850: ;
    SET_LO8(ecx, MEM8(eax + 2));
    MEM8(esi + 5) = LO8(ecx);
    _fa = (uint32_t)(MEM16(eax + 4)) & 0xFFFFu; _fb = (uint32_t)(0x40) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp MEM16(eax + 4), 0x40 (16-bit) */
    ecx = edi;
    if (CMP_NE(_fa, _fb)) goto loc_000FB89C; /* jne: not equal / not zero */

loc_000FB85F: ;
    PUSH32(esp, ebx);
    PUSH32(esp, ebx);
    PUSH32(esp, 2);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FB868u); RECOMP_ABI_CALL(0x000FC86Bu, sub_000FC86B); /* call 0x000FC86B */

loc_000FB868: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ebx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FB89A; /* je: equal / zero */

loc_000FB86C: ;
    SET_LO8(ecx, MEM8(eax + 2));
    MEM8(esi + 6) = LO8(ecx);
    _fa = (uint32_t)(MEM16(eax + 4)) & 0xFFFFu; _fb = (uint32_t)(0x40) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp MEM16(eax + 4), 0x40 (16-bit) */
    ecx = edi;
    if (CMP_NE(_fa, _fb)) goto loc_000FB89C; /* jne: not equal / not zero */

loc_000FB87B: ;
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FB881u); RECOMP_ABI_CALL(0x000FC770u, sub_000FC770); /* call 0x000FC770 */

loc_000FB881: ;
    ecx = edi;
    MEM32(esi) = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FB88Au); RECOMP_ABI_CALL(0x000FC77Du, sub_000FC77D); /* call 0x000FC77D */

loc_000FB88A: ;
    PUSH32(esp, ebx);
    ecx = edi;
    MEM8(esi + 4) = LO8(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FB895u); RECOMP_ABI_CALL(0x000FC781u, sub_000FC781); /* call 0x000FC781 */

loc_000FB895: ;
    PUSH32(esp, ebx);
    ecx = edi;
    goto loc_000FB8A1;

loc_000FB89A: ;
    ecx = edi;

loc_000FB89C: ;
    PUSH32(esp, 0x80000400u);

loc_000FB8A1: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FB8A6u); RECOMP_ABI_CALL(0x000FDF9Fu, sub_000FDF9F); /* call 0x000FDF9F */

loc_000FB8A6: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FB8AC
 * Original: 0x000FB8AC - 0x000FB97E (210 bytes, 61 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FB8AC(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FB8AC: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    eax = MEM32(esi + 0xC);
    _fa = (uint32_t)((eax) & (0x40000)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test eax, 0x40000 (32-bit) */
    PUSH32(esp, edi);
    edi = MEM32(esi + 8);
    if (CMP_EQ(_fa, _fb)) goto loc_000FB8DA; /* je: equal / zero */

loc_000FB8BF: ;
    edx = MEM32(esi + 0x24);
    { uint32_t _d = MEM32(esi + 0x24), _r = _d & 0;
      MEM32(esi + 0x24) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM8(esi + 0x111) = 0x43;
    MEM32(esi + 0x120) = edx;
    eax = eax & 0xFFFBFFFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    goto loc_000FB90F;

loc_000FB8DA: ;
    _fa = (uint32_t)((eax) & (0x20000)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test eax, 0x20000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FB8FC; /* je: equal / zero */

loc_000FB8E1: ;
    edx = MEM32(esi + 0x20);
    { uint32_t _d = MEM32(esi + 0x20), _r = _d & 0;
      MEM32(esi + 0x20) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM8(esi + 0x111) = 0x43;
    MEM32(esi + 0x120) = edx;
    eax = eax & 0xFFFDFFFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    goto loc_000FB90F;

loc_000FB8FC: ;
    _fa = (uint32_t)((eax) & (0x10000)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test eax, 0x10000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FB935; /* je: equal / zero */

loc_000FB903: ;
    MEM8(esi + 0x111) = 0xC3;
    eax = eax & 0xFFFEFFFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */

loc_000FB90F: ;
    ecx = esi + 0x110;
    MEM8(ecx) = 0x1C;
    MEM32(esi + 0x118) = 0xFB8AC;
    MEM32(esi + 0x11C) = esi;
    MEM32(esi + 0xC) = eax;
    PUSH32(esp, ecx);
    ecx = MEM32(edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FB933u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FB933: ;
    goto loc_000FB979;

loc_000FB935: ;
    eax = eax & 0xFFF7FFFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    PUSH32(esp, ebx);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)((LO8(eax)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 1 (8-bit) */
    MEM32(esi + 0xC) = eax;
    MEM32(esi + 8) = ebx;
    if (CMP_EQ(_fa, _fb)) goto loc_000FB95D; /* je: equal / zero */

loc_000FB947: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, ebx);
    PUSH32(esp, ebx);
    eax = esi + 0x12C;
    PUSH32(esp, eax);
    MEM32(edi + 8) = ebx;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A60); PUSH32(esp, 0x000FB959u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FB953u); } /* indirect call */
    }

loc_000FB959: ;
    { uint32_t _d = MEM32(esi + 0xC), _r = _d & 0xFFFFFFFEu;
      MEM32(esi + 0xC) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }

loc_000FB95D: ;
    _fa = (uint32_t)((MEM8(esi + 0xC)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0xC), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FB978; /* je: equal / zero */

loc_000FB963: ;
    ecx = MEM32(edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FB96Au); RECOMP_ABI_CALL(0x000FDBE1u, sub_000FDBE1); /* call 0x000FDBE1 */

loc_000FB96A: ;
    MEM32(edi) = ebx;
    eax = MEM32(esi + 0xC);
    eax = eax & 0xFFFFFFFDu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax | 4;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(esi + 0xC) = eax;

loc_000FB978: ;
    POP32(esp, ebx);

loc_000FB979: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FB97E
 * Original: 0x000FB97E - 0x000FB998 (26 bytes, 10 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FB97E(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FB97E: ;
    eax = MEM32(ecx + 0xC);
    edx = 0x80000;
    _fa = (uint32_t)((edx) & (eax)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test edx, eax (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FB997; /* jne: not equal / not zero */

loc_000FB98A: ;
    PUSH32(esp, ecx);
    eax = eax | edx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    PUSH32(esp, 0);
    MEM32(ecx + 0xC) = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FB997u); RECOMP_ABI_CALL(0x000FB8ACu, sub_000FB8AC); /* call 0x000FB8AC */

loc_000FB997: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FB998
 * Original: 0x000FB998 - 0x000FB9CD (53 bytes, 19 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FB998(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FB998: ;
    ecx = MEM32(esp + 4);
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FB9A2u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FB9A2: ;
    esi = eax;
    ecx = MEM32(esi + 8);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FB9BF; /* je: equal / zero */

loc_000FB9AB: ;
    eax = MEM32(ecx + 0xC);
    _fa = (uint32_t)((LO8(eax)) & (4)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 4 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FB9BF; /* jne: not equal / not zero */

loc_000FB9B2: ;
    eax = eax | 2;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(ecx + 0xC) = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FB9BDu); RECOMP_ABI_CALL(0x000FB97Eu, sub_000FB97E); /* call 0x000FB97E */

loc_000FB9BD: ;
    goto loc_000FB9C9;

loc_000FB9BF: ;
    ecx = MEM32(esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FB9C6u); RECOMP_ABI_CALL(0x000FDBE1u, sub_000FDBE1); /* call 0x000FDBE1 */

loc_000FB9C6: ;
    { uint32_t _d = MEM32(esi), _r = _d & 0;
      MEM32(esi) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }

loc_000FB9C9: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FB9CD
 * Original: 0x000FB9CD - 0x000FBA05 (56 bytes, 12 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FB9CD(void)
{

loc_000FB9CD: ;
    eax = MEM32(0x101AA0);
    MEM32(0xFA8CC) = eax;
    MEM32(0xFA8D0) = eax;
    MEM32(0xFA8DC) = eax;
    MEM32(0xFA8E0) = eax;
    MEM32(0xFA8E4) = eax;
    MEM32(0xFA8E8) = eax;
    MEM32(0xFA8EC) = eax;
    MEM32(0xFA8F0) = eax;
    MEM32(0xFA8FC) = eax;
    MEM32(0xFA900) = eax;
    esp += 4; return; /* ret */

}

/**
 * sub_000FBA05
 * Original: 0x000FBA05 - 0x000FBA20 (27 bytes, 8 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBA05(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBA05: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E3188);
    ecx = ecx | 0xFFFFFFFFu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    PUSH32(esp, ecx);
    eax = 0xFD050F80u;
    PUSH32(esp, eax);
    PUSH32(esp, 0x1E3160);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019D8); PUSH32(esp, 0x000FBA1Fu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FBA19u); } /* indirect call */
    }

loc_000FBA1F: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FBA20
 * Original: 0x000FBA20 - 0x000FBA31 (17 bytes, 4 insns)
 * Category: game_input
 * CC: cdecl, 4 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBA20(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBA20: ;
    ecx = MEM32(esp + 8);
    PUSH32(esp, 0x1E3128);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBA2Eu); RECOMP_ABI_CALL(0x000FC759u, sub_000FC759); /* call 0x000FC759 */

loc_000FBA2E: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 20; return; /* ret 16 */

}

/**
 * sub_000FBA31
 * Original: 0x000FBA31 - 0x000FBA54 (35 bytes, 12 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBA31(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBA31: ;
    PUSH32(esp, esi);
    esi = ecx;
    ecx = MEM32(esi);
    PUSH32(esp, 0);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBA3Du); RECOMP_ABI_CALL(0x000FC770u, sub_000FC770); /* call 0x000FC770 */

loc_000FBA3D: ;
    ecx = MEM32(esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBA44u); RECOMP_ABI_CALL(0x000FDBE1u, sub_000FDBE1); /* call 0x000FDBE1 */

loc_000FBA44: ;
    { uint32_t _d = MEM32(esi), _r = _d & 0;
      MEM32(esi) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 4), _r = _d & ((0xFE) & 0xFFu);
      MEM8(esi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _r = MEM16(0x1E310A) - 1;
      MEM16(0x1E310A) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu;
      _fas = (int32_t)(int16_t)(_fa); _fb = (_fa == 0x7FFFu); /* dec result/SF/OF; CF unchanged */ }
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FBA54
 * Original: 0x000FBA54 - 0x000FBABE (106 bytes, 42 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBA54(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBA54: ;
    PUSH32(esp, ecx);
    PUSH32(esp, ebx);
    PUSH32(esp, ebp);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ebp = 0; /* xor self */
    _fa = (uint32_t)(ebp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM16(0x1E3108)) & 0xFFFFu; _fb = (uint32_t)(LO16(ebx)) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp MEM16(0x1E3108), LO16(ebx) (16-bit) */
    PUSH32(esp, edi);
    MEM32(esp + 0xC) = edx;
    edi = ecx;
    if (CMP_BE(_fa, _fb)) goto loc_000FBAB7; /* jbe: below or equal (unsigned <=) */

loc_000FBA6B: ;
    PUSH32(esp, esi);

loc_000FBA6C: ;
    eax = MEM32(0x1E310C);
    esi = ZX8(LO8(ebx));
    _fa = ((int64_t)(int32_t)(esi) * (int64_t)(int32_t)(0x16) != (int64_t)(int32_t)((uint32_t)(esi) * (uint32_t)(0x16)));
    esi = (uint32_t)((int32_t)esi * (int32_t)0x16);
    _fb = (uint32_t)(esi) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + esi;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)((MEM8(eax + 4)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(eax + 4), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FBAA7; /* je: equal / zero */

loc_000FBA7F: ;
    ecx = MEM32(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBA86u); RECOMP_ABI_CALL(0x000FC8E1u, sub_000FC8E1); /* call 0x000FC8E1 */

loc_000FBA86: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(esp + 0x10)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, MEM32(esp + 0x10) (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FBAA7; /* jne: not equal / not zero */

loc_000FBA8C: ;
    eax = MEM32(0x1E310C);
    _fb = (uint32_t)(esi) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + esi;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(MEM32(eax + 0xE)) & 0xFFFFFFFFu; _fb = (uint32_t)(edi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax + 0xE), edi (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FBAA7; /* jne: not equal / not zero */

loc_000FBA98: ;
    SET_LO8(ecx, MEM8(eax + 4));
    _fa = (uint32_t)((LO8(ecx)) & (8)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(ecx), 8 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FBAA7; /* je: equal / zero */

loc_000FBAA0: ;
    _fa = (uint32_t)((LO8(ecx)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(ecx), 2 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FBAA7; /* jne: not equal / not zero */

loc_000FBAA5: ;
    ebp = eax;

loc_000FBAA7: ;
    SET_LO8(ebx, LO8(ebx) + 1);
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    SET_LO16(eax, ZX8(LO8(ebx)));
    _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fb = (uint32_t)(MEM16(0x1E3108)) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp LO16(eax), MEM16(0x1E3108) (16-bit) */
    if (CMP_B(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FBAB4u); goto loc_000FBA6C; } /* jb: below (unsigned <) */

loc_000FBAB6: ;
    POP32(esp, esi);

loc_000FBAB7: ;
    POP32(esp, edi);
    eax = ebp;
    POP32(esp, ebp);
    POP32(esp, ebx);
    POP32(esp, ecx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FBABE
 * Original: 0x000FBABE - 0x000FBB69 (171 bytes, 62 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FBABE(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FBABE: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = ecx;
    { uint32_t _d = MEM32(esi + 0x5A), _r = _d & 0;
      MEM32(esi + 0x5A) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, edi);
    edi = MEM32(esi);
    ebx = esi + 0x52;
    MEM8(ebx) = 0x20;
    MEM8(esi + 0x53) = 0x82;
    ecx = MEM32(edi);
    PUSH32(esp, ebx);
    MEM32(ebp + -4) = edx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBAE2u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FBAE2: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FBB64; /* jl: less (signed <) */

loc_000FBAE6: ;
    { uint32_t _d = MEM8(esi + 0xA2), _r = _d | ((2) & 0xFFu);
      MEM8(esi + 0xA2) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    { uint32_t _d = MEM32(esi + 0x5A), _r = _d & 0;
      MEM32(esi + 0x5A) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM8(ebx) = 0x20;
    MEM8(esi + 0x53) = 2;
    SET_LO8(eax, MEM8(edi + 8));
    MEM8(esi + 0x67) = LO8(eax);
    eax = MEM32(ebp + -4);
    MEM8(esi + 0x68) = 3;
    SET_LO8(eax, MEM8(eax + 1));
    MEM8(esi + 0x69) = LO8(eax);
    MEM16(esi + 0x6E) = 0x20;
    ecx = MEM32(edi);
    PUSH32(esp, ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBB19u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FBB19: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FBB64; /* jl: less (signed <) */

loc_000FBB1D: ;
    ecx = MEM32(esi + 0x62);
    MEM32(esi + 0xC) = ecx;
    ecx = MEM32(ebp + -4);
    _fa = (uint32_t)((MEM8(ecx)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ecx), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FBB64; /* je: equal / zero */

loc_000FBB2B: ;
    _fa = (uint32_t)(MEM8(edi + 9)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edi + 9), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FBB64; /* je: equal / zero */

loc_000FBB31: ;
    { uint32_t _d = MEM32(esi + 0x5A), _r = _d & 0;
      MEM32(esi + 0x5A) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM8(ebx) = 0x20;
    MEM8(esi + 0x53) = 2;
    SET_LO8(eax, MEM8(edi + 9));
    MEM8(esi + 0x67) = LO8(eax);
    MEM8(esi + 0x68) = 3;
    SET_LO8(eax, MEM8(ecx + 2));
    MEM8(esi + 0x69) = LO8(eax);
    MEM16(esi + 0x6E) = 0x20;
    ecx = MEM32(edi);
    PUSH32(esp, ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBB5Au); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FBB5A: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FBB64; /* jl: less (signed <) */

loc_000FBB5E: ;
    ecx = MEM32(esi + 0x62);
    MEM32(esi + 0x10) = ecx;

loc_000FBB64: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FBB69
 * Original: 0x000FBB69 - 0x000FBC1A (177 bytes, 54 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBB69(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBB69: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    _fa = (uint32_t)((MEM8(esi + 0xA2)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0xA2), 2 (8-bit) */
    eax = MEM32(esi);
    ecx = MEM32(eax);
    PUSH32(esp, edi);
    if (CMP_EQ(_fa, _fb)) goto loc_000FBB9A; /* je: equal / zero */

loc_000FBB7C: ;
    eax = MEM32(esp + 0xC);
    MEM8(eax) = 0x1C;
    MEM8(eax + 1) = 0xC3;
    MEM32(eax + 8) = 0xFBB69;
    MEM32(eax + 0xC) = esi;
    { uint32_t _d = MEM8(esi + 0xA2), _r = _d & ((0xFD) & 0xFFu);
      MEM8(esi + 0xA2) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    goto loc_000FBBE4;

loc_000FBB9A: ;
    edi = 0; /* xor self */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(esi + 0xC)) & 0xFFFFFFFFu; _fb = (uint32_t)(edi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0xC), edi (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FBBC1; /* je: equal / zero */

loc_000FBBA1: ;
    eax = MEM32(esp + 0xC);
    MEM8(eax) = 0x1C;
    MEM8(eax + 1) = 0x43;
    MEM32(eax + 8) = 0xFBB69;
    MEM32(eax + 0xC) = esi;
    edx = MEM32(esi + 0xC);
    MEM32(eax + 0x10) = edx;
    MEM32(esi + 0xC) = edi;
    goto loc_000FBBE4;

loc_000FBBC1: ;
    _fa = (uint32_t)(MEM32(esi + 0x10)) & 0xFFFFFFFFu; _fb = (uint32_t)(edi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x10), edi (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FBBEC; /* je: equal / zero */

loc_000FBBC6: ;
    eax = MEM32(esp + 0xC);
    MEM8(eax) = 0x1C;
    MEM8(eax + 1) = 0x43;
    MEM32(eax + 8) = 0xFBB69;
    MEM32(eax + 0xC) = esi;
    edx = MEM32(esi + 0x10);
    MEM32(eax + 0x10) = edx;
    MEM32(esi + 0x10) = edi;

loc_000FBBE4: ;
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBBEAu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FBBEA: ;
    goto loc_000FBC15;

loc_000FBBEC: ;
    MEM32(eax + 0x12) = edi;
    MEM32(esi) = edi;
    _fa = (uint32_t)((MEM8(eax + 4)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(eax + 4), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FBBFE; /* je: equal / zero */

loc_000FBBF7: ;
    ecx = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBBFEu); RECOMP_ABI_CALL(0x000FBA31u, sub_000FBA31); /* call 0x000FBA31 */

loc_000FBBFE: ;
    _fa = (uint32_t)((MEM8(esi + 0xA2)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0xA2), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FBC15; /* je: equal / zero */

loc_000FBC07: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, edi);
    PUSH32(esp, edi);
    PUSH32(esp, MEM32(esi + 0x9E));
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A60); PUSH32(esp, 0x000FBC15u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FBC0Fu); } /* indirect call */
    }

loc_000FBC15: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FBC1A
 * Original: 0x000FBC1A - 0x000FBCAB (145 bytes, 46 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBC1A(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBC1A: ;
    PUSH32(esp, ebx);
    PUSH32(esp, edi);
    edi = MEM32(esp + 0x10);
    _fa = (uint32_t)((MEM8(edi + 0xA2)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edi + 0xA2), 1 (8-bit) */
    ebx = MEM32(edi);
    if (CMP_NE(_fa, _fb)) goto loc_000FBCA6; /* jne: not equal / not zero */

loc_000FBC2B: ;
    _fa = (uint32_t)((MEM8(ebx + 4)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ebx + 4), 2 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FBCA6; /* jne: not equal / not zero */

loc_000FBC31: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0x10);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(esi + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 4), eax (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FBC5E; /* jl: less (signed <) */

loc_000FBC3D: ;
    eax = MEM32(ebx + 0xE);
    ecx = edi;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(eax + 0x14); PUSH32(esp, 0x000FBC45u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FBC42u); } /* indirect call */
    }

loc_000FBC45: ;
    { uint32_t _r = MEM32(edi + 8) + 1;
      MEM32(edi + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu;
      _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */ }
    { uint32_t _d = MEM32(edi + 4), _r = _d & 0;
      MEM32(edi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    eax = ZX8(MEM8(ebx + 0xC));
    MEM32(esi + 0x14) = eax;
    _fa = (uint32_t)((MEM8(edi + 0xA2)) & (8)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edi + 0xA2), 8 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FBCA5; /* je: equal / zero */

loc_000FBC5C: ;
    goto loc_000FBC9D;

loc_000FBC5E: ;
    { uint32_t _d = MEM8(esi + 0x1C), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x1C) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0x1D), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x1D) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0x1E), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x1E) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM8(esi) = 0x30;
    MEM8(esi + 1) = 0x40;
    MEM32(esi + 8) = 0xFBCAB;
    MEM32(esi + 0xC) = edi;
    MEM32(esi + 0x10) = eax;
    MEM32(esi + 0x18) = eax;
    MEM32(esi + 0x14) = eax;
    MEM8(esi + 0x28) = 2;
    MEM8(esi + 0x29) = 1;
    MEM16(esi + 0x2A) = LO16(eax);
    SET_LO16(ecx, ZX8(MEM8(ebx + 8)));
    MEM16(esi + 0x2C) = LO16(ecx);
    MEM16(esi + 0x2E) = LO16(eax);

loc_000FBC9D: ;
    ecx = MEM32(ebx);
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBCA5u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FBCA5: ;
    POP32(esp, esi);

loc_000FBCA6: ;
    POP32(esp, edi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FBCAB
 * Original: 0x000FBCAB - 0x000FBD35 (138 bytes, 44 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBCAB(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBCAB: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = MEM32(esp + 0x10);
    ebx = MEM32(esi);
    _fa = (uint32_t)((MEM8(ebx + 4)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ebx + 4), 2 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FBD30; /* jne: not equal / not zero */

loc_000FBCB9: ;
    _fa = (uint32_t)((MEM8(esi + 0xA2)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0xA2), 1 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FBD30; /* jne: not equal / not zero */

loc_000FBCC2: ;
    PUSH32(esp, edi);
    edi = MEM32(esp + 0x10);
    _fa = (uint32_t)(MEM32(edi + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(edi + 4), 0 (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FBD28; /* jl: less (signed <) */

loc_000FBCCD: ;
    { uint32_t _d = MEM32(edi + 8), _r = _d & 0;
      MEM32(edi + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM8(edi) = 0x18;
    MEM8(edi + 1) = 5;
    eax = MEM32(esi + 0xC);
    MEM32(edi + 0x10) = eax;
    MEM32(edi + 0x14) = 4;
    ecx = MEM32(ebx);
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBCEDu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FBCED: ;
    eax = MEM32(esi + 0xC);
    MEM32(esi + 0x62) = eax;
    eax = esi + 0x32;
    MEM8(esi + 0x52) = 0x28;
    MEM8(esi + 0x53) = 0x41;
    MEM32(esi + 0x5A) = 0xFBC1A;
    MEM32(esi + 0x5E) = esi;
    MEM32(esi + 0x6A) = eax;
    eax = ZX8(MEM8(ebx + 0xC));
    { uint32_t _d = MEM8(esi + 0x70), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x70) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM32(esi + 0x66) = eax;
    MEM8(esi + 0x6E) = 2;
    MEM8(esi + 0x6F) = 1;
    ecx = MEM32(ebx);
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBD26u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FBD26: ;
    goto loc_000FBD2F;

loc_000FBD28: ;
    ecx = MEM32(ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBD2Fu); RECOMP_ABI_CALL(0x000FDDC1u, sub_000FDDC1); /* call 0x000FDDC1 */

loc_000FBD2F: ;
    POP32(esp, edi);

loc_000FBD30: ;
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FBD35
 * Original: 0x000FBD35 - 0x000FBD76 (65 bytes, 28 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBD35(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBD35: ;
    eax = ecx;
    ecx = MEM32(eax + 0x66);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(2) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 2 (32-bit) */
    edx = eax + 0x14;
    if (CMP_B(_fa, _fb)) goto loc_000FBD70; /* jb: below (unsigned <) */

loc_000FBD42: ;
    _fb = (uint32_t)(0xFFFFFFFEu) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + 0xFFFFFFFEu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    esi = eax + 0x34;
    eax = ecx;
    ecx = (uint32_t)(ecx) >> ((2) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    edi = edx;
    { uint64_t _n = (uint64_t)ecx * 4u;
    if (!g_df && esi < 0xFD000000u && edi < 0xFD000000u && (uint64_t)esi + _n <= 0xFD000000u && (uint64_t)edi + _n <= 0xFD000000u) {
      uint8_t *_d = (uint8_t*)XBOX_PTR(edi), *_s = (uint8_t*)XBOX_PTR(esi);
      if ((uint64_t)edi + _n <= esi || (uint64_t)esi + _n <= edi) memcpy(_d, _s, (size_t)_n);
      else { uint32_t _i; for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*4u) = MEM32(esi + _i*4u); }
      esi += ecx * 4u; edi += ecx * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*_st) = MEM32(esi + _i*_st);
      esi += ecx * _st; edi += ecx * _st; }
    ecx = 0; } /* rep movsd */
    ecx = eax;
    ecx = ecx & 3;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint64_t _n = (uint64_t)ecx * 1u;
    if (!g_df && esi < 0xFD000000u && edi < 0xFD000000u && (uint64_t)esi + _n <= 0xFD000000u && (uint64_t)edi + _n <= 0xFD000000u) {
      uint8_t *_d = (uint8_t*)XBOX_PTR(edi), *_s = (uint8_t*)XBOX_PTR(esi);
      if ((uint64_t)edi + _n <= esi || (uint64_t)esi + _n <= edi) memcpy(_d, _s, (size_t)_n);
      else { uint32_t _i; for (_i = 0; _i < ecx; _i++) MEM8(edi + _i*1u) = MEM8(esi + _i*1u); }
      esi += ecx * 1u; edi += ecx * 1u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(1);
      for (_i = 0; _i < ecx; _i++) MEM8(edi + _i*_st) = MEM8(esi + _i*_st);
      esi += ecx * _st; edi += ecx * _st; }
    ecx = 0; } /* rep movsb */
    _fa = (uint32_t)((MEM8(edx)) & (0x3F)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edx), 0x3F (8-bit) */
    POP32(esp, edi);
    POP32(esp, esi);
    if (CMP_NE(_fa, _fb)) goto loc_000FBD71; /* jne: not equal / not zero */

loc_000FBD61: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */

loc_000FBD63: ;
    _fa = (uint32_t)(MEM8(edx + eax + 2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edx + eax + 2), 0 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FBD71; /* jne: not equal / not zero */

loc_000FBD6A: ;
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(7) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 7 (32-bit) */
    if (CMP_LE(_fas, _fbs)) { RECOMP_BACK_EDGE(0x000FBD6Eu); goto loc_000FBD63; } /* jle: less or equal (signed <=) */

loc_000FBD70: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

loc_000FBD71: ;
    g_seh_ebp = ebp; sub_000672D4(); return; /* tail jmp 0x000672D4 */

}

/**
 * sub_000FBD76
 * Original: 0x000FBD76 - 0x000FBD9A (36 bytes, 17 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBD76(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBD76: ;
    eax = ecx;
    ecx = MEM32(eax + 0x66);
    ecx--;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    PUSH32(esp, esi);
    ecx--;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    PUSH32(esp, edi);
    esi = eax + 0x34;
    edi = eax + 0x14;
    eax = ecx;
    ecx = (uint32_t)(ecx) >> ((2) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    { uint64_t _n = (uint64_t)ecx * 4u;
    if (!g_df && esi < 0xFD000000u && edi < 0xFD000000u && (uint64_t)esi + _n <= 0xFD000000u && (uint64_t)edi + _n <= 0xFD000000u) {
      uint8_t *_d = (uint8_t*)XBOX_PTR(edi), *_s = (uint8_t*)XBOX_PTR(esi);
      if ((uint64_t)edi + _n <= esi || (uint64_t)esi + _n <= edi) memcpy(_d, _s, (size_t)_n);
      else { uint32_t _i; for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*4u) = MEM32(esi + _i*4u); }
      esi += ecx * 4u; edi += ecx * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*_st) = MEM32(esi + _i*_st);
      esi += ecx * _st; edi += ecx * _st; }
    ecx = 0; } /* rep movsd */
    ecx = eax;
    ecx = ecx & 3;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint64_t _n = (uint64_t)ecx * 1u;
    if (!g_df && esi < 0xFD000000u && edi < 0xFD000000u && (uint64_t)esi + _n <= 0xFD000000u && (uint64_t)edi + _n <= 0xFD000000u) {
      uint8_t *_d = (uint8_t*)XBOX_PTR(edi), *_s = (uint8_t*)XBOX_PTR(esi);
      if ((uint64_t)edi + _n <= esi || (uint64_t)esi + _n <= edi) memcpy(_d, _s, (size_t)_n);
      else { uint32_t _i; for (_i = 0; _i < ecx; _i++) MEM8(edi + _i*1u) = MEM8(esi + _i*1u); }
      esi += ecx * 1u; edi += ecx * 1u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(1);
      for (_i = 0; _i < ecx; _i++) MEM8(edi + _i*_st) = MEM8(esi + _i*_st);
      esi += ecx * _st; edi += ecx * _st; }
    ecx = 0; } /* rep movsb */
    POP32(esp, edi);
    POP32(esp, esi);
    g_seh_ebp = ebp; sub_000672D4(); return; /* tail jmp 0x000672D4 */

}

/**
 * sub_000FBD9A
 * Original: 0x000FBD9A - 0x000FBDBD (35 bytes, 13 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBD9A(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBD9A: ;
    edx = MEM32(ecx + 0x32);
    eax = ecx + 0x14;
    MEM32(eax) = edx;
    edx = MEM32(ecx + 0x36);
    MEM32(eax + 4) = edx;
    edx = MEM32(0xFA904);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FBDBC; /* je: equal / zero */

loc_000FBDB2: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, eax);
    PUSH32(esp, ecx);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(edx + 0xC); PUSH32(esp, 0x000FBDB7u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FBDB4u); } /* indirect call */
    }

loc_000FBDB7: ;
    g_seh_ebp = ebp; sub_000672D4(); return; /* tail jmp 0x000672D4 */

loc_000FBDBC: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FBDBD
 * Original: 0x000FBDBD - 0x000FBDEA (45 bytes, 20 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBDBD(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBDBD: ;
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    PUSH32(esp, MEM32(ecx + 4));
    esi = edx;
    edi = MEM32(esi + 0xC);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBDCCu); RECOMP_ABI_CALL(0x000FC78Bu, sub_000FC78B); /* call 0x000FC78B */

loc_000FBDCC: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0 (32-bit) */
    MEM32(esi) = eax;
    if (CMP_EQ(_fa, _fb)) goto loc_000FBDE7; /* je: equal / zero */

loc_000FBDD2: ;
    PUSH32(esp, 0);
    PUSH32(esp, 0);
    PUSH32(esp, edi);
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A60); PUSH32(esp, 0x000FBDDDu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FBDD7u); } /* indirect call */
    }

loc_000FBDDD: ;
    ecx = edi;
    POP32(esp, edi);
    POP32(esp, esi);
    g_seh_ebp = ebp; RECOMP_ITAIL(MEM32(0x10194C)); return; /* indirect tail jmp */

loc_000FBDE7: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FBDEA
 * Original: 0x000FBDEA - 0x000FBE50 (102 bytes, 31 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBDEA(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBDEA: ;
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = MEM32(esp + 0x10);
    eax = MEM32(edi + 8);
    _fa = (uint32_t)((MEM8(eax + 0xA2)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(eax + 0xA2), 1 (8-bit) */
    ecx = MEM32(eax);
    if (CMP_NE(_fa, _fb)) goto loc_000FBE37; /* jne: not equal / not zero */

loc_000FBDFE: ;
    _fa = (uint32_t)((MEM8(ecx + 4)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ecx + 4), 2 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FBE37; /* jne: not equal / not zero */

loc_000FBE04: ;
    esi = MEM32(esp + 0xC);
    _fa = (uint32_t)(MEM32(esi + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 4), 0 (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FBE2E; /* jl: less (signed <) */

loc_000FBE0E: ;
    { uint32_t _d = MEM32(esi + 8), _r = _d & 0;
      MEM32(esi + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM8(esi) = 0x18;
    MEM8(esi + 1) = 5;
    eax = MEM32(eax + 0x10);
    MEM32(esi + 0x10) = eax;
    MEM32(esi + 0x14) = 4;
    ecx = MEM32(ecx);
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBE2Eu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FBE2E: ;
    MEM32(esi + 4) = 0xC0000004u;
    goto loc_000FBE42;

loc_000FBE37: ;
    esi = MEM32(esp + 0xC);
    MEM32(esi + 4) = 0x80000700u;

loc_000FBE42: ;
    edx = edi;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBE4Bu); RECOMP_ABI_CALL(0x000FBDBDu, sub_000FBDBD); /* call 0x000FBDBD */

loc_000FBE4B: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FBE50
 * Original: 0x000FBE50 - 0x000FBE61 (17 bytes, 5 insns)
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBE50(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBE50: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0);
    PUSH32(esp, 0);
    PUSH32(esp, MEM32(esp + 0x10));
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A60); PUSH32(esp, 0x000FBE5Eu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FBE58u); } /* indirect call */
    }

loc_000FBE5E: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FBE61
 * Original: 0x000FBE61 - 0x000FBED1 (112 bytes, 36 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBE61(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBE61: ;
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E3160);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FBE6Eu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FBE68u); } /* indirect call */
    }

loc_000FBE6E: ;
    esi = MEM32(esp + 0x10);
    edi = esi + 0xA;
    edx = edi;
    SET_LO8(ecx, 2);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBE7Eu); RECOMP_ABI_CALL(0x000FB78Cu, sub_000FB78C); /* call 0x000FB78C */

loc_000FBE7E: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    ecx = MEM32(esi);
    MEM32(esi + 0xE) = eax;
    if (CMP_NE(_fa, _fb)) goto loc_000FBEA9; /* jne: not equal / not zero */

loc_000FBE87: ;
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBE8Du); RECOMP_ABI_CALL(0x000FC770u, sub_000FC770); /* call 0x000FC770 */

loc_000FBE8D: ;
    ecx = MEM32(esi);
    PUSH32(esp, 0x80000400u);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBE99u); RECOMP_ABI_CALL(0x000FDF9Fu, sub_000FDF9F); /* call 0x000FDF9F */

loc_000FBE99: ;
    { uint32_t _d = MEM32(esi), _r = _d & 0;
      MEM32(esi) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 4), _r = _d & ((0xFE) & 0xFFu);
      MEM8(esi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _r = MEM16(0x1E310A) - 1;
      MEM16(0x1E310A) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu;
      _fas = (int32_t)(int16_t)(_fa); _fb = (_fa == 0x7FFFu); /* dec result/SF/OF; CF unchanged */ }
    goto loc_000FBECC;

loc_000FBEA9: ;
    { uint32_t _d = MEM8(esi + 0xB), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0xB) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(eax, MEM8(edi));
    MEM8(esi + 0xC) = 8;
    MEM8(esi + 0xD) = 1;
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBEBFu); RECOMP_ABI_CALL(0x000FC781u, sub_000FC781); /* call 0x000FC781 */

loc_000FBEBF: ;
    ecx = MEM32(esi);
    PUSH32(esp, 0);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBEC8u); RECOMP_ABI_CALL(0x000FDF9Fu, sub_000FDF9F); /* call 0x000FDF9F */

loc_000FBEC8: ;
    { uint32_t _d = MEM8(esi + 4), _r = _d | ((8) & 0xFFu);
      MEM8(esi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }

loc_000FBECC: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FBED1
 * Original: 0x000FBED1 - 0x000FBEEF (30 bytes, 11 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBED1(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBED1: ;
    edx = ecx + 0xA2;
    SET_LO8(eax, MEM8(edx));
    _fa = (uint32_t)((LO8(eax)) & (4)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 4 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FBEEE; /* jne: not equal / not zero */

loc_000FBEDD: ;
    PUSH32(esp, ecx);
    _fb = (uint32_t)(0x82) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + 0x82;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    SET_LO8(eax, LO8(eax) | ((4) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */
    PUSH32(esp, ecx);
    MEM8(edx) = LO8(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBEEEu); RECOMP_ABI_CALL(0x000FBB69u, sub_000FBB69); /* call 0x000FBB69 */

loc_000FBEEE: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FBEEF
 * Original: 0x000FBEEF - 0x000FBF73 (132 bytes, 38 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBEEF(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBEEF: ;
    edx = MEM32(esp + 8);
    ecx = MEM32(edx + 8);
    eax = MEM32(ecx);
    _fa = (uint32_t)((MEM8(ecx + 0xA2)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ecx + 0xA2), 1 (8-bit) */
    ecx = MEM32(esp + 4);
    if (CMP_NE(_fa, _fb)) goto loc_000FBF0B; /* jne: not equal / not zero */

loc_000FBF05: ;
    _fa = (uint32_t)((MEM8(eax + 4)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(eax + 4), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FBF12; /* je: equal / zero */

loc_000FBF0B: ;
    MEM32(ecx + 4) = 0x80000700u;

loc_000FBF12: ;
    _fa = (uint32_t)(MEM32(ecx + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0xC0000004u) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ecx + 4), 0xC0000004u (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FBF6B; /* jne: not equal / not zero */

loc_000FBF1B: ;
    _fa = (uint32_t)(MEM8(ecx + 1)) & 0xFFu; _fb = (uint32_t)(0x41) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ecx + 1), 0x41 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FBF6B; /* jne: not equal / not zero */

loc_000FBF21: ;
    MEM32(ecx + 0xC) = edx;
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    PUSH32(esp, esi);
    MEM8(ecx) = 0x30;
    MEM8(ecx + 1) = 0x40;
    MEM32(ecx + 8) = 0xFBDEA;
    MEM32(ecx + 0x10) = edx;
    MEM32(ecx + 0x18) = edx;
    MEM32(ecx + 0x14) = edx;
    MEM8(ecx + 0x1C) = LO8(edx);
    MEM8(ecx + 0x1D) = LO8(edx);
    MEM8(ecx + 0x1E) = LO8(edx);
    MEM8(ecx + 0x28) = 2;
    MEM8(ecx + 0x29) = 1;
    MEM16(ecx + 0x2A) = LO16(edx);
    SET_LO16(esi, ZX8(MEM8(eax + 9)));
    MEM16(ecx + 0x2C) = LO16(esi);
    MEM16(ecx + 0x2E) = LO16(edx);
    PUSH32(esp, ecx);
    ecx = MEM32(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBF68u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FBF68: ;
    POP32(esp, esi);
    goto loc_000FBF70;

loc_000FBF6B: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBF70u); RECOMP_ABI_CALL(0x000FBDBDu, sub_000FBDBD); /* call 0x000FBDBD */

loc_000FBF70: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FBF73
 * Original: 0x000FBF73 - 0x000FBFFE (139 bytes, 27 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBF73(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBF73: ;
    PUSH32(esp, esi);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E3160);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FBF7Fu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FBF79u); } /* indirect call */
    }

loc_000FBF7F: ;
    esi = MEM32(esp + 0xC);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM8(0x1E3128) = 0x30;
    MEM8(0x1E3129) = 0x40;
    MEM32(0x1E3130) = 0xFBE61;
    MEM32(0x1E3134) = esi;
    MEM32(0x1E3138) = eax;
    MEM32(0x1E3140) = eax;
    MEM32(0x1E313C) = eax;
    MEM8(0x1E3144) = LO8(eax);
    MEM8(0x1E3145) = 1;
    MEM8(0x1E3146) = LO8(eax);
    MEM8(0x1E3150) = 0x21;
    MEM8(0x1E3151) = 0xA;
    MEM16(0x1E3152) = LO16(eax);
    SET_LO16(ecx, ZX8(MEM8(esi + 5)));
    MEM16(0x1E3154) = LO16(ecx);
    MEM16(0x1E3156) = LO16(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBFEEu); RECOMP_ABI_CALL(0x000FBA05u, sub_000FBA05); /* call 0x000FBA05 */

loc_000FBFEE: ;
    ecx = MEM32(esi);
    PUSH32(esp, 0x1E3128);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FBFFAu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FBFFA: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FBFFE
 * Original: 0x000FBFFE - 0x000FC043 (69 bytes, 23 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FBFFE(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FBFFE: ;
    ecx = MEM32(esp + 4);
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC008u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FC008: ;
    esi = eax;
    ecx = MEM32(esi + 0x12);
    { uint32_t _d = MEM8(esi + 4), _r = _d | ((2) & 0xFFu);
      MEM8(esi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC038; /* je: equal / zero */

loc_000FC015: ;
    eax = MEM32(esi + 0xE);
    _fa = (uint32_t)(MEM32(eax + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0xFA808) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax + 4), 0xFA808 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FC02E; /* jne: not equal / not zero */

loc_000FC021: ;
    eax = MEM32(0xFA904);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC02E; /* je: equal / zero */

loc_000FC02A: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, ecx);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(eax + 8); PUSH32(esp, 0x000FC02Eu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC02Bu); } /* indirect call */
    }

loc_000FC02E: ;
    ecx = MEM32(esi + 0x12);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC036u); RECOMP_ABI_CALL(0x000FBED1u, sub_000FBED1); /* call 0x000FBED1 */

loc_000FC036: ;
    goto loc_000FC03F;

loc_000FC038: ;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC03Fu); RECOMP_ABI_CALL(0x000FBA31u, sub_000FBA31); /* call 0x000FBA31 */

loc_000FC03F: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FC043
 * Original: 0x000FC043 - 0x000FC0E4 (161 bytes, 52 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FC043(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FC043: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x14) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x14;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = ecx;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x000FC053u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC04Du); } /* indirect call */
    }

loc_000FC053: ;
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(esi)) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi), ebx (32-bit) */
    SET_LO8(ecx, LO8(eax));
    MEM8(ebp + -1) = LO8(ecx);
    if (CMP_EQ(_fa, _fb)) goto loc_000FC0C0; /* je: equal / zero */

loc_000FC05E: ;
    eax = MEM32(esi + 0xA3);
    _fa = (uint32_t)(MEM32(eax + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0xFA808) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax + 4), 0xFA808 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FC07A; /* jne: not equal / not zero */

loc_000FC06D: ;
    eax = MEM32(0xFA904);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ebx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC07A; /* je: equal / zero */

loc_000FC076: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(eax + 4); PUSH32(esp, 0x000FC07Au); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC077u); } /* indirect call */
    }

loc_000FC07A: ;
    { uint32_t _d = MEM8(esi + 0xA2), _r = _d | ((1) & 0xFFu);
      MEM8(esi + 0xA2) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    eax = ebp + -12;
    MEM32(ebp + -8) = eax;
    eax = ebp + -12;
    MEM32(ebp + -12) = eax;
    eax = ebp + -20;
    ecx = esi;
    MEM8(ebp + -20) = LO8(ebx);
    MEM8(ebp + -18) = 4;
    MEM32(ebp + -16) = ebx;
    MEM32(esi + 0x9E) = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC0A7u); RECOMP_ABI_CALL(0x000FBED1u, sub_000FBED1); /* call 0x000FBED1 */

loc_000FC0A7: ;
    SET_LO8(ecx, MEM8(ebp + -1));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x000FC0B0u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC0AAu); } /* indirect call */
    }

loc_000FC0B0: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, ebx);
    PUSH32(esp, ebx);
    PUSH32(esp, ebx);
    PUSH32(esp, ebx);
    eax = ebp + -20;
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A4C); PUSH32(esp, 0x000FC0BEu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC0B8u); } /* indirect call */
    }

loc_000FC0BE: ;
    goto loc_000FC0C6;

loc_000FC0C0: ;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x000FC0C6u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC0C0u); } /* indirect call */
    }

loc_000FC0C6: ;
    eax = MEM32(esi + 0xA3);
    { uint32_t _r = MEM8(eax + 1) + 1;
      MEM8(eax + 1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    eax = MEM32(0x1E3110);
    MEM32(esi + 0xA7) = eax;
    MEM32(0x1E3110) = esi;
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FC0E4
 * Original: 0x000FC0E4 - 0x000FC208 (292 bytes, 92 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FC0E4(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FC0E4: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    ebx = ecx;
    PUSH32(esp, edi);
    edi = MEM32(ebx);
    esi = edx;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x000FC0F7u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC0F1u); } /* indirect call */
    }

loc_000FC0F7: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0 (32-bit) */
    MEM8(ebp + -1) = LO8(eax);
    if (CMP_EQ(_fa, _fb)) goto loc_000FC1F2; /* je: equal / zero */

loc_000FC102: ;
    _fa = (uint32_t)((MEM8(edi + 4)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edi + 4), 2 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FC1F2; /* jne: not equal / not zero */

loc_000FC10C: ;
    _fa = (uint32_t)(MEM8(edi + 0xD)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edi + 0xD), 0 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FC11D; /* jne: not equal / not zero */

loc_000FC112: ;
    MEM32(esi) = 0x32;
    goto loc_000FC1F8;

loc_000FC11D: ;
    eax = MEM32(esi + 4);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC13D; /* je: equal / zero */

loc_000FC124: ;
    ecx = esi + 0xC;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, ecx);
    PUSH32(esp, MEM32(0x101974));
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101950); PUSH32(esp, 0x000FC135u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC12Fu); } /* indirect call */
    }

loc_000FC135: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_GE(_fas, _fbs)) goto loc_000FC141; /* jge: greater or equal (signed >=) */

loc_000FC139: ;
    { uint32_t _d = MEM32(esi + 4), _r = _d & 0;
      MEM32(esi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }

loc_000FC13D: ;
    { uint32_t _d = MEM32(esi + 0xC), _r = _d & 0;
      MEM32(esi + 0xC) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }

loc_000FC141: ;
    SET_LO8(eax, MEM8(edi + 0xD));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(MEM8(esi + 0x41)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), MEM8(esi + 0x41) (8-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_000FC14C; /* jae: above or equal (unsigned >=) */

loc_000FC149: ;
    MEM8(esi + 0x41) = LO8(eax);

loc_000FC14C: ;
    eax = MEM32(edi + 0xE);
    _fa = (uint32_t)((MEM8(eax + 0x18)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(eax + 0x18), 2 (8-bit) */
    ecx = esi + 0x42;
    if (CMP_NE(_fa, _fb)) goto loc_000FC15B; /* jne: not equal / not zero */

loc_000FC158: ;
    ecx = esi + 0x40;

loc_000FC15B: ;
    _fa = (uint32_t)(MEM32(ebx + 0x10)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebx + 0x10), 0 (32-bit) */
    eax = esi + 0x10;
    MEM32(esi + 0x1C) = esi;
    MEM32(esi + 0x18) = 0xFBEEF;
    if (CMP_EQ(_fa, _fb)) goto loc_000FC193; /* je: equal / zero */

loc_000FC16E: ;
    MEM8(eax) = 0x28;
    MEM8(esi + 0x11) = 0x41;
    edx = MEM32(ebx + 0x10);
    { uint32_t _d = MEM8(esi + 0x2D), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x2D) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0x2E), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x2E) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM32(esi + 0x28) = ecx;
    ecx = ZX8(MEM8(esi + 0x41));
    MEM32(esi + 0x20) = edx;
    MEM32(esi + 0x24) = ecx;
    MEM8(esi + 0x2C) = 1;
    goto loc_000FC1DD;

loc_000FC193: ;
    { uint32_t _d = MEM32(esi + 0x20), _r = _d & 0;
      MEM32(esi + 0x20) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0x2D), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x2D) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0x2E), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x2E) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM32(esi + 0x28) = ecx;
    SET_LO8(ecx, MEM8(esi + 0x41));
    edx = ZX8(LO8(ecx));
    MEM32(esi + 0x24) = edx;
    SET_LO16(edx, ZX8(MEM8(esi + 0x40)));
    SET_LO16(edx, LO16(edx) | ((0x200) & 0xFFFFu));
    _fa = (uint32_t)(LO16(edx)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* or result */
    MEM8(eax) = 0x30;
    MEM8(esi + 0x11) = 0x40;
    MEM8(esi + 0x2C) = 1;
    MEM8(esi + 0x38) = 0x21;
    MEM8(esi + 0x39) = 9;
    MEM16(esi + 0x3A) = LO16(edx);
    SET_LO16(edx, ZX8(MEM8(edi + 5)));
    SET_LO16(ecx, ZX8(LO8(ecx)));
    MEM16(esi + 0x3C) = LO16(edx);
    MEM16(esi + 0x3E) = LO16(ecx);

loc_000FC1DD: ;
    MEM32(esi + 8) = ebx;
    ecx = MEM32(edi);
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC1E8u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FC1E8: ;
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC1EEu); RECOMP_ABI_CALL(0x000FC78Bu, sub_000FC78B); /* call 0x000FC78B */

loc_000FC1EE: ;
    MEM32(esi) = eax;
    goto loc_000FC1F8;

loc_000FC1F2: ;
    MEM32(esi) = 0x48F;

loc_000FC1F8: ;
    SET_LO8(ecx, MEM8(ebp + -1));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x000FC201u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC1FBu); } /* indirect call */
    }

loc_000FC201: ;
    eax = MEM32(esi);
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FC208
 * Original: 0x000FC208 - 0x000FC2CC (196 bytes, 44 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC208(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FC208: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = MEM32(esp + 0x10);
    ecx = MEM32(esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC215u); RECOMP_ABI_CALL(0x000FC865u, sub_000FC865); /* call 0x000FC865 */

loc_000FC215: ;
    _fa = (uint32_t)(MEM8(eax + 5)) & 0xFFu; _fb = (uint32_t)(3) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax + 5), 3 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FC2A4; /* jne: not equal / not zero */

loc_000FC21F: ;
    _fa = (uint32_t)(MEM8(eax + 7)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax + 7), 1 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FC2A4; /* jne: not equal / not zero */

loc_000FC225: ;
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM8(0x1E3128) = 0x30;
    MEM8(0x1E3129) = 0x40;
    MEM32(0x1E3130) = 0xFBF73;
    MEM32(0x1E3134) = esi;
    MEM32(0x1E3138) = ebx;
    MEM32(0x1E3140) = ebx;
    MEM32(0x1E313C) = ebx;
    MEM8(0x1E3144) = LO8(ebx);
    MEM8(0x1E3145) = 1;
    MEM8(0x1E3146) = LO8(ebx);
    MEM8(0x1E3150) = 0x21;
    MEM8(0x1E3151) = 0xB;
    MEM16(0x1E3152) = LO16(ebx);
    SET_LO16(eax, ZX8(MEM8(esi + 5)));
    MEM16(0x1E3154) = LO16(eax);
    MEM16(0x1E3156) = LO16(ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC296u); RECOMP_ABI_CALL(0x000FBA05u, sub_000FBA05); /* call 0x000FBA05 */

loc_000FC296: ;
    ecx = MEM32(esi);
    PUSH32(esp, 0x1E3128);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC2A2u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FC2A2: ;
    goto loc_000FC2C7;

loc_000FC2A4: ;
    ecx = MEM32(esi);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    PUSH32(esp, ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC2AEu); RECOMP_ABI_CALL(0x000FC770u, sub_000FC770); /* call 0x000FC770 */

loc_000FC2AE: ;
    ecx = MEM32(esi);
    PUSH32(esp, 0x80000400u);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC2BAu); RECOMP_ABI_CALL(0x000FDF9Fu, sub_000FDF9F); /* call 0x000FDF9F */

loc_000FC2BA: ;
    { uint32_t _d = MEM8(esi + 4), _r = _d & ((0xFE) & 0xFFu);
      MEM8(esi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM32(esi) = ebx;
    { uint32_t _r = MEM16(0x1E310A) - 1;
      MEM16(0x1E310A) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu;
      _fas = (int32_t)(int16_t)(_fa); _fb = (_fa == 0x7FFFu); /* dec result/SF/OF; CF unchanged */ }

loc_000FC2C7: ;
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FC2CC
 * Original: 0x000FC2CC - 0x000FC38C (192 bytes, 63 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC2CC(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FC2CC: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, ebx);
    PUSH32(esp, 0x1E3160);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FC2D8u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC2D2u); } /* indirect call */
    }

loc_000FC2D8: ;
    eax = MEM32(esp + 8);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(eax + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax + 4), ebx (32-bit) */
    if (CMP_GE(_fas, _fbs)) goto loc_000FC2F2; /* jge: greater or equal (signed >=) */

loc_000FC2E3: ;
    PUSH32(esp, MEM32(esp + 0xC));
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC2EDu); RECOMP_ABI_CALL(0x000FC208u, sub_000FC208); /* call 0x000FC208 */

loc_000FC2ED: ;
    goto loc_000FC388;

loc_000FC2F2: ;
    SET_LO8(ecx, MEM8(0x1E3118));
    PUSH32(esp, esi);
    esi = MEM32(esp + 0x10);
    PUSH32(esp, edi);
    edi = esi + 0xA;
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC308u); RECOMP_ABI_CALL(0x000FB78Cu, sub_000FB78C); /* call 0x000FB78C */

loc_000FC308: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ebx (32-bit) */
    MEM32(esi + 0xE) = eax;
    SET_LO8(ecx, MEM8(0x1E3119));
    MEM8(esi + 0xB) = LO8(ecx);
    SET_LO8(ecx, MEM8(0x1E311A));
    MEM8(esi + 0xC) = LO8(ecx);
    SET_LO8(ecx, MEM8(0x1E311B));
    MEM8(esi + 0xD) = LO8(ecx);
    if (CMP_EQ(_fa, _fb)) goto loc_000FC365; /* je: equal / zero */

loc_000FC32A: ;
    SET_LO8(eax, MEM8(0x1E311A));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(2) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 2 (8-bit) */
    if (CMP_B(_fa, _fb)) goto loc_000FC365; /* jb: below (unsigned <) */

loc_000FC333: ;
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0x20) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0x20 (8-bit) */
    if (CMP_A(_fa, _fb)) goto loc_000FC365; /* ja: above (unsigned >) */

loc_000FC337: ;
    SET_LO8(eax, MEM8(esi + 0xC));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(MEM8(esi + 6)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), MEM8(esi + 6) (8-bit) */
    if (CMP_A(_fa, _fb)) goto loc_000FC365; /* ja: above (unsigned >) */

loc_000FC33F: ;
    _fa = (uint32_t)(MEM8(esi + 9)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(esi + 9), LO8(ebx) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC34B; /* je: equal / zero */

loc_000FC344: ;
    SET_LO8(eax, LO8(ecx));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(MEM8(esi + 7)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), MEM8(esi + 7) (8-bit) */
    if (CMP_A(_fa, _fb)) goto loc_000FC365; /* ja: above (unsigned >) */

loc_000FC34B: ;
    ecx = MEM32(esi);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(eax, MEM8(edi));
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC357u); RECOMP_ABI_CALL(0x000FC781u, sub_000FC781); /* call 0x000FC781 */

loc_000FC357: ;
    ecx = MEM32(esi);
    PUSH32(esp, ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC35Fu); RECOMP_ABI_CALL(0x000FDF9Fu, sub_000FDF9F); /* call 0x000FDF9F */

loc_000FC35F: ;
    { uint32_t _d = MEM8(esi + 4), _r = _d | ((8) & 0xFFu);
      MEM8(esi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    goto loc_000FC386;

loc_000FC365: ;
    ecx = MEM32(esi);
    PUSH32(esp, ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC36Du); RECOMP_ABI_CALL(0x000FC770u, sub_000FC770); /* call 0x000FC770 */

loc_000FC36D: ;
    ecx = MEM32(esi);
    PUSH32(esp, 0x80000400u);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC379u); RECOMP_ABI_CALL(0x000FDF9Fu, sub_000FDF9F); /* call 0x000FDF9F */

loc_000FC379: ;
    { uint32_t _d = MEM8(esi + 4), _r = _d & ((0xFE) & 0xFFu);
      MEM8(esi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM32(esi) = ebx;
    { uint32_t _r = MEM16(0x1E310A) - 1;
      MEM16(0x1E310A) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu;
      _fas = (int32_t)(int16_t)(_fa); _fb = (_fa == 0x7FFFu); /* dec result/SF/OF; CF unchanged */ }

loc_000FC386: ;
    POP32(esp, edi);
    POP32(esp, esi);

loc_000FC388: ;
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FC38C
 * Original: 0x000FC38C - 0x000FC5C0 (564 bytes, 176 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FC38C(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FC38C: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x28) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x28;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    eax = MEM32(ebp + 8);
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    esi = ecx;
    PUSH32(esp, edi);
    edi = edx;
    MEM32(ebp + -16) = esi;
    MEM32(ebp + -8) = ebx;
    MEM32(ebp + -12) = ebx;
    MEM32(eax) = ebx;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x000FC3AFu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC3A9u); } /* indirect call */
    }

loc_000FC3AF: ;
    edx = edi;
    ecx = esi;
    MEM8(ebp + -1) = LO8(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC3BBu); RECOMP_ABI_CALL(0x000FBA54u, sub_000FBA54); /* call 0x000FBA54 */

loc_000FC3BB: ;
    edx = eax;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, ebx (32-bit) */
    MEM32(ebp + -20) = edx;
    if (CMP_NE(_fa, _fb)) goto loc_000FC3D0; /* jne: not equal / not zero */

loc_000FC3C4: ;
    MEM32(ebp + -8) = 0x48F;
    goto loc_000FC59F;

loc_000FC3D0: ;
    _fa = (uint32_t)(MEM32(edx + 0x12)) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(edx + 0x12), ebx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC3E1; /* je: equal / zero */

loc_000FC3D5: ;
    MEM32(ebp + -8) = 0x20;
    goto loc_000FC59F;

loc_000FC3E1: ;
    SET_LO8(eax, MEM8(esi + 1));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FC3F4; /* jne: not equal / not zero */

loc_000FC3E8: ;
    MEM32(ebp + -8) = 0xE;
    goto loc_000FC59F;

loc_000FC3F4: ;
    SET_LO8(eax, LO8(eax) - 1);
    _fa = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */
    MEM8(esi + 1) = LO8(eax);
    ebx = MEM32(0x1E3110);
    eax = MEM32(ebx + 0xA7);
    MEM32(0x1E3110) = eax;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    PUSH32(esp, 0x2A);
    POP32(esp, ecx);
    edi = ebx;
    { uint32_t _c = ecx, _e = edi; uint32_t _v = eax;
    if (!g_df && (uint64_t)_e + (uint64_t)_c * 4u <= 0xFD000000u) {
      { uint32_t *_p = (uint32_t*)XBOX_PTR(_e); uint32_t _i; for (_i = 0; _i < _c; _i++) _p[_i] = _v; }
      edi = _e + _c * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < _c; _i++) MEM32(_e + _i*_st) = _v;
      edi = _e + _c * _st; }
    ecx = 0; } /* rep stosd */
    MEM16(edi) = LO16(eax); edi += RECOMP_DF_STEP(2); /* stosw */
    MEM8(edi) = LO8(eax); edi += RECOMP_DF_STEP(1); /* stosb */
    edi = MEM32(ebp + 0xC);
    MEM32(ebx) = edx;
    MEM32(ebx + 0xA3) = esi;
    SET_LO8(eax, MEM8(edi));
    SET_LO8(eax, (uint32_t)(LO8(eax)) << ((3) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    { uint32_t _s = MEM8(ebx + 0xA2);
      SET_LO8(eax, LO8(eax) ^ _s);
      _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */ }
    ecx = ebx;
    SET_LO8(eax, LO8(eax) & ((8) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    { uint32_t _d = MEM8(ebx + 0xA2), _r = _d ^ LO8(eax);
      MEM8(ebx + 0xA2) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */ }
    MEM32(edx + 0x12) = ebx;
    edx = edi;
    MEM32(ebp + -24) = ebx;
    MEM32(ebp + -12) = 1;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC44Au); RECOMP_ABI_CALL(0x000FBABEu, sub_000FBABE); /* call 0x000FBABE */

loc_000FC44A: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FC596; /* jl: less (signed <) */

loc_000FC452: ;
    eax = MEM32(esi + 8);
    ecx = ZX8(MEM8(eax));
    esi = MEM32(eax + 1);
    eax = ecx;
    ecx = (uint32_t)(ecx) >> ((2) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    edx = ebx + 0x34;
    edi = edx;
    { uint64_t _n = (uint64_t)ecx * 4u;
    if (!g_df && esi < 0xFD000000u && edi < 0xFD000000u && (uint64_t)esi + _n <= 0xFD000000u && (uint64_t)edi + _n <= 0xFD000000u) {
      uint8_t *_d = (uint8_t*)XBOX_PTR(edi), *_s = (uint8_t*)XBOX_PTR(esi);
      if ((uint64_t)edi + _n <= esi || (uint64_t)esi + _n <= edi) memcpy(_d, _s, (size_t)_n);
      else { uint32_t _i; for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*4u) = MEM32(esi + _i*4u); }
      esi += ecx * 4u; edi += ecx * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*_st) = MEM32(esi + _i*_st);
      esi += ecx * _st; edi += ecx * _st; }
    ecx = 0; } /* rep movsd */
    ecx = eax;
    ecx = ecx & 3;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint64_t _n = (uint64_t)ecx * 1u;
    if (!g_df && esi < 0xFD000000u && edi < 0xFD000000u && (uint64_t)esi + _n <= 0xFD000000u && (uint64_t)edi + _n <= 0xFD000000u) {
      uint8_t *_d = (uint8_t*)XBOX_PTR(edi), *_s = (uint8_t*)XBOX_PTR(esi);
      if ((uint64_t)edi + _n <= esi || (uint64_t)esi + _n <= edi) memcpy(_d, _s, (size_t)_n);
      else { uint32_t _i; for (_i = 0; _i < ecx; _i++) MEM8(edi + _i*1u) = MEM8(esi + _i*1u); }
      esi += ecx * 1u; edi += ecx * 1u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(1);
      for (_i = 0; _i < ecx; _i++) MEM8(edi + _i*_st) = MEM8(esi + _i*_st);
      esi += ecx * _st; edi += ecx * _st; }
    ecx = 0; } /* rep movsb */
    PUSH32(esp, 7);
    POP32(esp, ecx);
    { uint32_t _d = MEM32(ebp + -36), _r = _d & 0;
      MEM32(ebp + -36) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    esi = edx;
    edi = ebx + 0x14;
    { uint64_t _n = (uint64_t)ecx * 4u;
    if (!g_df && esi < 0xFD000000u && edi < 0xFD000000u && (uint64_t)esi + _n <= 0xFD000000u && (uint64_t)edi + _n <= 0xFD000000u) {
      uint8_t *_d = (uint8_t*)XBOX_PTR(edi), *_s = (uint8_t*)XBOX_PTR(esi);
      if ((uint64_t)edi + _n <= esi || (uint64_t)esi + _n <= edi) memcpy(_d, _s, (size_t)_n);
      else { uint32_t _i; for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*4u) = MEM32(esi + _i*4u); }
      esi += ecx * 4u; edi += ecx * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*_st) = MEM32(esi + _i*_st);
      esi += ecx * _st; edi += ecx * _st; }
    ecx = 0; } /* rep movsd */
    MEM16(edi) = MEM16(esi); esi += RECOMP_DF_STEP(2); edi += RECOMP_DF_STEP(2); /* movsw */
    edi = MEM32(ebp + -20);
    eax = ebp + -32;
    MEM32(ebp + -28) = eax;
    eax = ebp + -32;
    MEM32(ebp + -32) = eax;
    eax = ZX8(MEM8(edi + 0xC));
    { uint32_t _d = MEM32(ebx + 0x62), _r = _d & 0;
      MEM32(ebx + 0x62) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(ebx + 0x70), _r = _d & ((0) & 0xFFu);
      MEM8(ebx + 0x70) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    ecx = ebp + -40;
    MEM32(ebx + 0x5E) = ecx;
    ecx = ebx + 0x32;
    esi = ebx + 0x52;
    MEM8(esi) = 0x30;
    MEM8(ebx + 0x53) = 0x40;
    MEM32(ebx + 0x5A) = 0xFBE50;
    MEM32(ebx + 0x6A) = ecx;
    MEM32(ebx + 0x66) = eax;
    MEM8(ebx + 0x6E) = 2;
    MEM8(ebx + 0x6F) = 1;
    MEM8(ebx + 0x7A) = 0xA1;
    MEM8(ebx + 0x7B) = 1;
    MEM16(ebx + 0x7C) = 0x100;
    SET_LO16(ecx, ZX8(MEM8(edi + 5)));
    MEM16(ebx + 0x7E) = LO16(ecx);
    MEM16(ebx + 0x80) = LO16(eax);
    ecx = MEM32(edi);
    PUSH32(esp, esi);
    MEM8(ebp + -40) = 1;
    MEM8(ebp + -38) = 4;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC4EFu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FC4EF: ;
    SET_LO8(ecx, MEM8(ebp + -1));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x000FC4F8u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC4F2u); } /* indirect call */
    }

loc_000FC4F8: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, eax);
    PUSH32(esp, eax);
    PUSH32(esp, eax);
    PUSH32(esp, eax);
    eax = ebp + -40;
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A4C); PUSH32(esp, 0x000FC508u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC502u); } /* indirect call */
    }

loc_000FC508: ;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x000FC50Eu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC508u); } /* indirect call */
    }

loc_000FC50E: ;
    _fa = (uint32_t)(MEM32(ebx)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebx), 0 (32-bit) */
    MEM8(ebp + -1) = LO8(eax);
    if (CMP_EQ(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FC514u); goto loc_000FC3C4; } /* je: equal / zero */

loc_000FC51A: ;
    _fa = (uint32_t)((MEM8(edi + 4)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edi + 4), 2 (8-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FC51Eu); goto loc_000FC3C4; } /* jne: not equal / not zero */

loc_000FC524: ;
    _fa = (uint32_t)(MEM32(ebx + 0x56)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebx + 0x56), 0 (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FC532; /* jl: less (signed <) */

loc_000FC52A: ;
    eax = MEM32(ebp + -16);
    ecx = ebx;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(eax + 0x14); PUSH32(esp, 0x000FC532u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC52Fu); } /* indirect call */
    }

loc_000FC532: ;
    eax = MEM32(ebp + -16);
    _fa = (uint32_t)(MEM32(eax + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0xFA808) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax + 4), 0xFA808 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FC54A; /* jne: not equal / not zero */

loc_000FC53E: ;
    eax = MEM32(0xFA904);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC54A; /* je: equal / zero */

loc_000FC547: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(eax); PUSH32(esp, 0x000FC54Au); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC548u); } /* indirect call */
    }

loc_000FC54A: ;
    eax = MEM32(ebx + 0xC);
    MEM32(ebx + 0x62) = eax;
    eax = ebx + 0x32;
    MEM8(esi) = 0x28;
    MEM8(ebx + 0x53) = 0x41;
    MEM32(ebx + 0x5A) = 0xFBC1A;
    MEM32(ebx + 0x5E) = ebx;
    MEM32(ebx + 0x6A) = eax;
    eax = ZX8(MEM8(edi + 0xC));
    { uint32_t _d = MEM8(ebx + 0x70), _r = _d & ((0) & 0xFFu);
      MEM8(ebx + 0x70) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    _fa = (uint32_t)((MEM8(ebx + 0xA2)) & (8)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ebx + 0xA2), 8 (8-bit) */
    MEM32(ebx + 0x66) = eax;
    MEM8(ebx + 0x6E) = 2;
    MEM8(ebx + 0x6F) = 1;
    if (CMP_EQ(_fa, _fb)) goto loc_000FC58B; /* je: equal / zero */

loc_000FC583: ;
    ecx = MEM32(edi);
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC58Bu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FC58B: ;
    eax = MEM32(ebp + 8);
    { uint32_t _d = MEM32(ebp + -12), _r = _d & 0;
      MEM32(ebp + -12) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM32(eax) = ebx;
    goto loc_000FC59F;

loc_000FC596: ;
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC59Cu); RECOMP_ABI_CALL(0x000FC78Bu, sub_000FC78B); /* call 0x000FC78B */

loc_000FC59C: ;
    MEM32(ebp + -8) = eax;

loc_000FC59F: ;
    SET_LO8(ecx, MEM8(ebp + -1));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x000FC5A8u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC5A2u); } /* indirect call */
    }

loc_000FC5A8: ;
    _fa = (uint32_t)(MEM32(ebp + -12)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + -12), 0 (32-bit) */
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    if (CMP_EQ(_fa, _fb)) goto loc_000FC5B9; /* je: equal / zero */

loc_000FC5B1: ;
    ecx = MEM32(ebp + -24);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC5B9u); RECOMP_ABI_CALL(0x000FC043u, sub_000FC043); /* call 0x000FC043 */

loc_000FC5B9: ;
    eax = MEM32(ebp + -8);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FC5C0
 * Original: 0x000FC5C0 - 0x000FC714 (340 bytes, 91 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC5C0(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FC5C0: ;
    SET_LO16(eax, MEM16(0x1E310A));
    PUSH32(esp, ebx);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(ecx, 0); /* xor self */
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fb = (uint32_t)(MEM16(0x1E3108)) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp LO16(eax), MEM16(0x1E3108) (16-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_000FC702; /* jae: above or equal (unsigned >=) */

loc_000FC5D8: ;
    eax = MEM32(0x1E310C);
    _fa = (uint32_t)((MEM8(eax + 4)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(eax + 4), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC5F2; /* je: equal / zero */

loc_000FC5E3: ;
    SET_LO8(ecx, LO8(ecx) + 1);
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    edx = ZX8(LO8(ecx));
    _fa = ((int64_t)(int32_t)(edx) * (int64_t)(int32_t)(0x16) != (int64_t)(int32_t)((uint32_t)(edx) * (uint32_t)(0x16)));
    edx = (uint32_t)((int32_t)edx * (int32_t)0x16);
    _fa = (uint32_t)((MEM8(edx + eax + 4)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edx + eax + 4), 1 (8-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FC5F0u); goto loc_000FC5E3; } /* jne: not equal / not zero */

loc_000FC5F2: ;
    { uint32_t _r = MEM16(0x1E310A) + 1;
      MEM16(0x1E310A) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu;
      _fas = (int32_t)(int16_t)(_fa); _fb = (_fa == 0x8000u); /* inc result/SF/OF; CF unchanged */ }
    PUSH32(esp, esi);
    esi = ZX8(LO8(ecx));
    _fa = ((int64_t)(int32_t)(esi) * (int64_t)(int32_t)(0x16) != (int64_t)(int32_t)((uint32_t)(esi) * (uint32_t)(0x16)));
    esi = (uint32_t)((int32_t)esi * (int32_t)0x16);
    PUSH32(esp, edi);
    edi = MEM32(esp + 0x10);
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    esi = esi + eax;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    MEM8(0x1E3158) = LO8(ecx);
    PUSH32(esp, esi);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC615u); RECOMP_ABI_CALL(0x000FC770u, sub_000FC770); /* call 0x000FC770 */

loc_000FC615: ;
    SET_LO8(eax, MEM8(esi + 4));
    SET_LO8(eax, LO8(eax) & ((0xF1) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    SET_LO8(eax, LO8(eax) | ((1) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */
    ecx = edi;
    MEM32(esi) = edi;
    MEM8(esi + 4) = LO8(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC628u); RECOMP_ABI_CALL(0x000FC77Du, sub_000FC77D); /* call 0x000FC77D */

loc_000FC628: ;
    PUSH32(esp, ebx);
    PUSH32(esp, 1);
    PUSH32(esp, 3);
    ecx = edi;
    MEM8(esi + 5) = LO8(eax);
    MEM32(esi + 0x12) = ebx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC63Au); RECOMP_ABI_CALL(0x000FC86Bu, sub_000FC86B); /* call 0x000FC86B */

loc_000FC63A: ;
    SET_LO8(ecx, MEM8(eax + 2));
    PUSH32(esp, ebx);
    MEM8(esi + 8) = LO8(ecx);
    SET_LO8(eax, MEM8(eax + 4));
    PUSH32(esp, ebx);
    PUSH32(esp, 3);
    ecx = edi;
    MEM8(esi + 6) = LO8(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC651u); RECOMP_ABI_CALL(0x000FC86Bu, sub_000FC86B); /* call 0x000FC86B */

loc_000FC651: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ebx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC663; /* je: equal / zero */

loc_000FC655: ;
    SET_LO8(ecx, MEM8(eax + 2));
    MEM8(esi + 9) = LO8(ecx);
    SET_LO8(eax, MEM8(eax + 4));
    MEM8(esi + 7) = LO8(eax);
    goto loc_000FC669;

loc_000FC663: ;
    MEM8(esi + 9) = LO8(ebx);
    MEM8(esi + 7) = LO8(ebx);

loc_000FC669: ;
    PUSH32(esp, 0x10);
    POP32(esp, eax);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, edi);
    MEM8(0x1E3128) = 0x30;
    MEM8(0x1E3129) = 0x40;
    MEM32(0x1E3130) = 0xFC2CC;
    MEM32(0x1E3134) = esi;
    MEM32(0x1E3138) = ebx;
    MEM32(0x1E3140) = 0x1E3114;
    MEM32(0x1E313C) = eax;
    MEM8(0x1E3144) = 2;
    MEM8(0x1E3145) = 1;
    MEM8(0x1E3146) = LO8(ebx);
    MEM8(0x1E3150) = 0xC1;
    MEM8(0x1E3151) = 6;
    MEM16(0x1E3152) = 0x4200;
    SET_LO16(ecx, ZX8(MEM8(esi + 5)));
    PUSH32(esp, 0xFBA20);
    PUSH32(esp, 0x1E3188);
    MEM16(0x1E3154) = LO16(ecx);
    MEM16(0x1E3156) = LO16(eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019F0); PUSH32(esp, 0x000FC6EDu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FC6E7u); } /* indirect call */
    }

loc_000FC6ED: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC6F2u); RECOMP_ABI_CALL(0x000FBA05u, sub_000FBA05); /* call 0x000FBA05 */

loc_000FC6F2: ;
    PUSH32(esp, 0x1E3128);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC6FEu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FC6FE: ;
    POP32(esp, edi);
    POP32(esp, esi);
    goto loc_000FC710;

loc_000FC702: ;
    ecx = MEM32(esp + 8);
    PUSH32(esp, 0x80000100u);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC710u); RECOMP_ABI_CALL(0x000FDF9Fu, sub_000FDF9F); /* call 0x000FDF9F */

loc_000FC710: ;
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FC714
 * Original: 0x000FC714 - 0x000FC72B (23 bytes, 9 insns)
 * CC: cdecl, 0 params, returns int_zero
 * Frame: fpo_leaf
 */
void sub_000FC714(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FC714: ;
    SET_LO8(eax, MEM8(ecx + 1));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0x80) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0x80 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC728; /* je: equal / zero */

loc_000FC71B: ;
    eax = ZX8(LO8(eax));
    eax = (uint32_t)(eax) << ((5) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    { uint32_t _s = MEM32(0x1E3290);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      eax = eax + _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    esp += 4; return; /* ret */

loc_000FC728: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    esp += 4; return; /* ret */

}

/**
 * sub_000FC72B
 * Original: 0x000FC72B - 0x000FC742 (23 bytes, 9 insns)
 * CC: cdecl, 0 params, returns int_zero
 * Frame: fpo_leaf
 */
void sub_000FC72B(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FC72B: ;
    SET_LO8(eax, MEM8(ecx + 2));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0x80) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0x80 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC73F; /* je: equal / zero */

loc_000FC732: ;
    eax = ZX8(LO8(eax));
    eax = (uint32_t)(eax) << ((5) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    { uint32_t _s = MEM32(0x1E3290);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      eax = eax + _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    esp += 4; return; /* ret */

loc_000FC73F: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    esp += 4; return; /* ret */

}

/**
 * sub_000FC742
 * Original: 0x000FC742 - 0x000FC759 (23 bytes, 9 insns)
 * CC: cdecl, 0 params, returns int_zero
 * Frame: fpo_leaf
 */
void sub_000FC742(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FC742: ;
    SET_LO8(eax, MEM8(ecx + 3));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0x80) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0x80 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC756; /* je: equal / zero */

loc_000FC749: ;
    eax = ZX8(LO8(eax));
    eax = (uint32_t)(eax) << ((5) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    { uint32_t _s = MEM32(0x1E3290);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      eax = eax + _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    esp += 4; return; /* ret */

loc_000FC756: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    esp += 4; return; /* ret */

}

/**
 * sub_000FC759
 * Original: 0x000FC759 - 0x000FC76C (19 bytes, 6 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC759(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FC759: ;
    eax = MEM32(ecx + 0xC);
    PUSH32(esp, MEM32(esp + 4));
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x18;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC769u); RECOMP_ABI_CALL(0x000FF0EDu, sub_000FF0ED); /* call 0x000FF0ED */

loc_000FC769: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FC76C
 * Original: 0x000FC76C - 0x000FC770 (4 bytes, 2 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC76C(void)
{

loc_000FC76C: ;
    eax = MEM32(ecx + 0x1C);
    esp += 4; return; /* ret */

}

/**
 * sub_000FC770
 * Original: 0x000FC770 - 0x000FC77D (13 bytes, 4 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC770(void)
{

loc_000FC770: ;
    edx = MEM32(esp + 4);
    eax = MEM32(ecx + 0x1C);
    MEM32(ecx + 0x1C) = edx;
    esp += 8; return; /* ret 4 */

}

/**
 * sub_000FC77D
 * Original: 0x000FC77D - 0x000FC781 (4 bytes, 2 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC77D(void)
{

loc_000FC77D: ;
    SET_LO8(eax, MEM8(ecx + 2));
    esp += 4; return; /* ret */

}

/**
 * sub_000FC781
 * Original: 0x000FC781 - 0x000FC78B (10 bytes, 3 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC781(void)
{

loc_000FC781: ;
    SET_LO8(eax, MEM8(esp + 4));
    MEM8(ecx + 7) = LO8(eax);
    esp += 8; return; /* ret 4 */

}

/**
 * sub_000FC78B
 * Original: 0x000FC78B - 0x000FC7F9 (110 bytes, 36 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC78B(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FC78B: ;
    eax = MEM32(esp + 4);
    ecx = 0xC000000Fu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ecx (32-bit) */
    if (CMP_G(_fas, _fbs)) goto loc_000FC7D8; /* jg: greater (signed >) */

loc_000FC798: ;
    if (CMP_EQ(_fa, _fb)) goto loc_000FC7D1; /* je: equal / zero */

loc_000FC79A: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x80000000u) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x80000000u (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC7BD; /* je: equal / zero */

loc_000FC7A1: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x80000100u) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x80000100u (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC7CC; /* je: equal / zero */

loc_000FC7A8: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x80000800u) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x80000800u (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC7C5; /* je: equal / zero */

loc_000FC7AF: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0xBFFFFFFFu) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0xBFFFFFFFu (32-bit) */
    if (CMP_LE(_fas, _fbs)) goto loc_000FC7EA; /* jle: less or equal (signed <=) */

loc_000FC7B6: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0xC000000Eu) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0xC000000Eu (32-bit) */
    if (CMP_G(_fas, _fbs)) goto loc_000FC7EA; /* jg: greater (signed >) */

loc_000FC7BD: ;
    eax = 0x45D;

loc_000FC7C2: ;
    esp += 8; return; /* ret 4 */

loc_000FC7C5: ;
    eax = 0x5AA;
    { RECOMP_BACK_EDGE(0x000FC7CAu); goto loc_000FC7C2; }

loc_000FC7CC: ;
    PUSH32(esp, 0xE);

loc_000FC7CE: ;
    POP32(esp, eax);
    { RECOMP_BACK_EDGE(0x000FC7CFu); goto loc_000FC7C2; }

loc_000FC7D1: ;
    eax = 0x4C7;
    { RECOMP_BACK_EDGE(0x000FC7D6u); goto loc_000FC7C2; }

loc_000FC7D8: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0xC0000010u) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0xC0000010u (32-bit) */
    if (CMP_EQ(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FC7DDu); goto loc_000FC7BD; } /* je: equal / zero */

loc_000FC7DF: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC7F5; /* je: equal / zero */

loc_000FC7E3: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x40000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x40000000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC7EE; /* je: equal / zero */

loc_000FC7EA: ;
    PUSH32(esp, 0x1F);
    { RECOMP_BACK_EDGE(0x000FC7ECu); goto loc_000FC7CE; }

loc_000FC7EE: ;
    eax = 0x3E5;
    { RECOMP_BACK_EDGE(0x000FC7F3u); goto loc_000FC7C2; }

loc_000FC7F5: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    { RECOMP_BACK_EDGE(0x000FC7F7u); goto loc_000FC7C2; }

}

/**
 * sub_000FC7F9
 * Original: 0x000FC7F9 - 0x000FC865 (108 bytes, 33 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC7F9(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FC7F9: ;
    eax = MEM32(esp + 4);
    ecx = 0xC000000Fu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ecx (32-bit) */
    if (CMP_G(_fas, _fbs)) goto loc_000FC841; /* jg: greater (signed >) */

loc_000FC806: ;
    if (CMP_EQ(_fa, _fb)) goto loc_000FC83A; /* je: equal / zero */

loc_000FC808: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x80000000u) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x80000000u (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC82B; /* je: equal / zero */

loc_000FC80F: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x80000100u) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x80000100u (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC833; /* je: equal / zero */

loc_000FC816: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x80000800u) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x80000800u (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC833; /* je: equal / zero */

loc_000FC81D: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0xBFFFFFFFu) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0xBFFFFFFFu (32-bit) */
    if (CMP_LE(_fas, _fbs)) goto loc_000FC853; /* jle: less or equal (signed <=) */

loc_000FC824: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0xC000000Eu) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0xC000000Eu (32-bit) */
    if (CMP_G(_fas, _fbs)) goto loc_000FC853; /* jg: greater (signed >) */

loc_000FC82B: ;
    eax = 0xC0000185u;

loc_000FC830: ;
    esp += 8; return; /* ret 4 */

loc_000FC833: ;
    eax = 0xC000009Au;
    { RECOMP_BACK_EDGE(0x000FC838u); goto loc_000FC830; }

loc_000FC83A: ;
    eax = 0xC0000120u;
    { RECOMP_BACK_EDGE(0x000FC83Fu); goto loc_000FC830; }

loc_000FC841: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0xC0000010u) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0xC0000010u (32-bit) */
    if (CMP_EQ(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FC846u); goto loc_000FC82B; } /* je: equal / zero */

loc_000FC848: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC861; /* je: equal / zero */

loc_000FC84C: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x40000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x40000000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC85A; /* je: equal / zero */

loc_000FC853: ;
    eax = 0xC0000001u;
    { RECOMP_BACK_EDGE(0x000FC858u); goto loc_000FC830; }

loc_000FC85A: ;
    eax = 0x103;
    { RECOMP_BACK_EDGE(0x000FC85Fu); goto loc_000FC830; }

loc_000FC861: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    { RECOMP_BACK_EDGE(0x000FC863u); goto loc_000FC830; }

}

/**
 * sub_000FC865
 * Original: 0x000FC865 - 0x000FC86B (6 bytes, 2 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC865(void)
{

loc_000FC865: ;
    eax = MEM32(0x1E328C);
    esp += 4; return; /* ret */

}

/**
 * sub_000FC86B
 * Original: 0x000FC86B - 0x000FC8E1 (118 bytes, 49 insns)
 * CC: cdecl, 3 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FC86B(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FC86B: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    ecx = MEM32(0x1E328C);
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = ZX16(MEM16(0x1E323E));
    PUSH32(esp, edi);
    _fb = (uint32_t)(0x1E323C) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    esi = esi + 0x1E323C;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    edi = 0; /* xor self */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */

loc_000FC886: ;
    SET_LO8(edx, MEM8(ecx));
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(edx), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC8D8; /* je: equal / zero */

loc_000FC88C: ;
    eax = ZX8(LO8(edx));
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, esi (32-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_000FC8D8; /* jae: above or equal (unsigned >=) */

loc_000FC895: ;
    SET_LO8(eax, MEM8(ecx + 1));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(5) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 5 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FC8D0; /* jne: not equal / not zero */

loc_000FC89C: ;
    SET_LO8(edx, MEM8(ecx + 3));
    SET_LO8(edx, LO8(edx) & ((3) & 0xFFu));
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fb = (uint32_t)(MEM8(ebp + 8)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(edx), MEM8(ebp + 8) (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FC8D0; /* jne: not equal / not zero */

loc_000FC8A7: ;
    _fa = (uint32_t)(MEM8(ebp + 8)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebp + 8), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC8D0; /* je: equal / zero */

loc_000FC8AD: ;
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(edx, MEM8(ecx + 2));
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    edx = (uint32_t)(edx) >> ((7) & 31u);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    edx = ~edx;
    edx = edx & 1;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(MEM8(ebp + 0xC)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebp + 0xC), LO8(ebx) (8-bit) */
    SET_LO8(ebx, (CMP_EQ(_fa, _fb)) ? 1 : 0); /* sete */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, ebx (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FC8D0; /* jne: not equal / not zero */

loc_000FC8C6: ;
    SET_LO8(edx, MEM8(ebp + 0x10));
    { uint32_t _r = MEM8(ebp + 0x10) - 1;
      MEM8(ebp + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */ }
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(edx), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC8D6; /* je: equal / zero */

loc_000FC8D0: ;
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(4) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 4 (8-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FC8D2u); goto loc_000FC886; } /* jne: not equal / not zero */

loc_000FC8D4: ;
    goto loc_000FC8D8;

loc_000FC8D6: ;
    edi = ecx;

loc_000FC8D8: ;
    eax = edi;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 16; return; /* ret 12 */

}

/**
 * sub_000FC8E1
 * Original: 0x000FC8E1 - 0x000FC8E5 (4 bytes, 2 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC8E1(void)
{

loc_000FC8E1: ;
    eax = MEM32(ecx + 0x14);
    esp += 4; return; /* ret */

}

/**
 * sub_000FC8E5
 * Original: 0x000FC8E5 - 0x000FC96B (134 bytes, 49 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC8E5(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FC8E5: ;
    PUSH32(esp, ebx);
    PUSH32(esp, edi);
    edi = ecx;
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM8(edi)) & 0xFFu; _fb = (uint32_t)(5) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edi), 5 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FC913; /* jne: not equal / not zero */

loc_000FC8F0: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC8F5u); RECOMP_ABI_CALL(0x000FC714u, sub_000FC714); /* call 0x000FC714 */

loc_000FC8F5: ;
    ebx = eax;
    eax = MEM32(ebx + 8);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC913; /* je: equal / zero */

loc_000FC8FE: ;
    MEM32(edi + 8) = eax;
    eax = MEM32(esp + 0xC);
    { uint32_t _d = MEM32(eax + 4), _r = _d & 0;
      MEM32(eax + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC90Fu); RECOMP_ABI_CALL(0x000FCD37u, sub_000FCD37); /* call 0x000FCD37 */

loc_000FC90F: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    goto loc_000FC966;

loc_000FC913: ;
    SET_LO8(eax, MEM8(edi + 5));
    PUSH32(esp, esi);
    esi = MEM32(esp + 0x10);
    { uint32_t _d = MEM8(esi + 0x15), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x15) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0x16), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x16) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM8(esi + 0x14) = LO8(eax);
    SET_LO16(eax, ZX8(MEM8(edi + 6)));
    MEM16(esi + 0x1C) = LO16(eax);
    SET_LO8(eax, MEM8(edi + 4));
    { uint32_t _d = MEM32(esi + 0x18), _r = _d & 0;
      MEM32(esi + 0x18) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    SET_LO8(eax, (uint32_t)(LO8(eax)) >> ((7) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    MEM8(esi + 0x1E) = LO8(eax);
    MEM8(esi + 1) = 2;
    eax = MEM32(edi + 0xC);
    PUSH32(esp, esi);
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x18;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC94Du); RECOMP_ABI_CALL(0x000FF25Eu, sub_000FF25E); /* call 0x000FF25E */

loc_000FC94D: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FC961; /* jl: less (signed <) */

loc_000FC951: ;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, 0 (32-bit) */
    ecx = MEM32(esi + 0x10);
    MEM32(edi + 8) = ecx;
    if (CMP_EQ(_fa, _fb)) goto loc_000FC961; /* je: equal / zero */

loc_000FC95B: ;
    ecx = MEM32(esi + 0x10);
    MEM32(ebx + 8) = ecx;

loc_000FC961: ;
    { uint32_t _d = MEM32(esi + 0x10), _r = _d & 0;
      MEM32(esi + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    POP32(esp, esi);

loc_000FC966: ;
    POP32(esp, edi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FC96B
 * Original: 0x000FC96B - 0x000FC9D7 (108 bytes, 38 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC96B(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FC96B: ;
    PUSH32(esp, esi);
    esi = ecx;
    PUSH32(esp, edi);
    edi = MEM32(esi + 8);
    { uint32_t _d = MEM32(esi + 8), _r = _d & 0;
      MEM32(esi + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    _fa = (uint32_t)(MEM8(esi)) & 0xFFu; _fb = (uint32_t)(5) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(esi), 5 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FC9A4; /* jne: not equal / not zero */

loc_000FC97B: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC980u); RECOMP_ABI_CALL(0x000FC714u, sub_000FC714); /* call 0x000FC714 */

loc_000FC980: ;
    ecx = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC987u); RECOMP_ABI_CALL(0x000FC72Bu, sub_000FC72B); /* call 0x000FC72B */

loc_000FC987: ;
    goto loc_000FC995;

loc_000FC989: ;
    _fa = (uint32_t)(MEM32(eax + 8)) & 0xFFFFFFFFu; _fb = (uint32_t)(edi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax + 8), edi (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FC9C5; /* je: equal / zero */

loc_000FC98E: ;
    ecx = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC995u); RECOMP_ABI_CALL(0x000FC742u, sub_000FC742); /* call 0x000FC742 */

loc_000FC995: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FC997u); goto loc_000FC989; } /* jne: not equal / not zero */

loc_000FC999: ;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC9A0u); RECOMP_ABI_CALL(0x000FC714u, sub_000FC714); /* call 0x000FC714 */

loc_000FC9A0: ;
    { uint32_t _d = MEM32(eax + 8), _r = _d & 0;
      MEM32(eax + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }

loc_000FC9A4: ;
    eax = MEM32(esp + 0xC);
    { uint32_t _d = MEM32(eax + 0x18), _r = _d & 0;
      MEM32(eax + 0x18) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, eax);
    MEM8(eax + 1) = 0x43;
    MEM32(eax + 0x10) = edi;
    eax = MEM32(esi + 0xC);
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x18;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC9C0u); RECOMP_ABI_CALL(0x000FF25Eu, sub_000FF25E); /* call 0x000FF25E */

loc_000FC9C0: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

loc_000FC9C5: ;
    eax = MEM32(esp + 0xC);
    { uint32_t _d = MEM32(eax + 4), _r = _d & 0;
      MEM32(eax + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC9D3u); RECOMP_ABI_CALL(0x000FCD37u, sub_000FCD37); /* call 0x000FCD37 */

loc_000FC9D3: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    { RECOMP_BACK_EDGE(0x000FC9D5u); goto loc_000FC9C0; }

}

/**
 * sub_000FC9D7
 * Original: 0x000FC9D7 - 0x000FCA08 (49 bytes, 19 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FC9D7(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FC9D7: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC9DCu); RECOMP_ABI_CALL(0x000FC72Bu, sub_000FC72B); /* call 0x000FC72B */

loc_000FC9DC: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FCA05; /* je: equal / zero */

loc_000FC9E0: ;
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = ZX8(MEM8(esp + 0xC));
    esi = 0xFFFFFF7Fu;
    edi = edi & esi;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */

loc_000FC9EE: ;
    ecx = ZX8(MEM8(eax + 4));
    ecx = ecx & esi;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(edi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, edi (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FCA03; /* je: equal / zero */

loc_000FC9F8: ;
    ecx = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FC9FFu); RECOMP_ABI_CALL(0x000FC742u, sub_000FC742); /* call 0x000FC742 */

loc_000FC9FF: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FCA01u); goto loc_000FC9EE; } /* jne: not equal / not zero */

loc_000FCA03: ;
    POP32(esp, edi);
    POP32(esp, esi);

loc_000FCA05: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FCA08
 * Original: 0x000FCA08 - 0x000FCA50 (72 bytes, 25 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FCA08(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FCA08: ;
    eax = MEM32(esp + 4);
    PUSH32(esp, ebx);
    ebx = eax;
    { uint32_t _s = MEM32(0x1E3290);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      ebx = ebx - _s;
      _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    PUSH32(esp, esi);
    esi = ecx;
    MEM8(eax + 3) = 0x80;
    { uint32_t _s = MEM32(0x1E3290);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      ecx = ecx - _s;
      _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    ebx = (uint32_t)(((int32_t)(int32_t)(ebx)) >> ((5) & 31u));
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sar result */
    ecx = (uint32_t)(((int32_t)(int32_t)(ecx)) >> ((5) & 31u));
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sar result */
    MEM8(eax + 1) = LO8(ecx);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCA32u); RECOMP_ABI_CALL(0x000FC72Bu, sub_000FC72B); /* call 0x000FC72B */

loc_000FCA32: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FCA42; /* jne: not equal / not zero */

loc_000FCA36: ;
    MEM8(esi + 2) = LO8(ebx);
    goto loc_000FCA4B;

loc_000FCA3B: ;
    ecx = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCA42u); RECOMP_ABI_CALL(0x000FC742u, sub_000FC742); /* call 0x000FC742 */

loc_000FCA42: ;
    _fa = (uint32_t)(MEM8(eax + 3)) & 0xFFu; _fb = (uint32_t)(0x80) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax + 3), 0x80 (8-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FCA46u); goto loc_000FCA3B; } /* jne: not equal / not zero */

loc_000FCA48: ;
    MEM8(eax + 3) = LO8(ebx);

loc_000FCA4B: ;
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FCA50
 * Original: 0x000FCA50 - 0x000FCAAC (92 bytes, 40 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FCA50(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FCA50: ;
    PUSH32(esp, ebx);
    PUSH32(esp, ebp);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    ebp = ecx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCA5Bu); RECOMP_ABI_CALL(0x000FC72Bu, sub_000FC72B); /* call 0x000FC72B */

loc_000FCA5B: ;
    esi = MEM32(esp + 0x14);
    edi = eax;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, esi (32-bit) */
    SET_LO8(ebx, 1);
    if (CMP_NE(_fa, _fb)) goto loc_000FCA75; /* jne: not equal / not zero */

loc_000FCA67: ;
    SET_LO8(eax, MEM8(esi + 3));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0x80) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0x80 (8-bit) */
    MEM8(ebp + 2) = LO8(eax);
    if (CMP_NE(_fa, _fb)) goto loc_000FCA9B; /* jne: not equal / not zero */

loc_000FCA71: ;
    SET_LO8(ebx, 0); /* xor self */
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    goto loc_000FCA9B;

loc_000FCA75: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FCA9B; /* je: equal / zero */

loc_000FCA79: ;
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCA80u); RECOMP_ABI_CALL(0x000FC742u, sub_000FC742); /* call 0x000FC742 */

loc_000FCA80: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, esi (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FCA91; /* je: equal / zero */

loc_000FCA84: ;
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCA8Bu); RECOMP_ABI_CALL(0x000FC742u, sub_000FC742); /* call 0x000FC742 */

loc_000FCA8B: ;
    edi = eax;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FCA8Fu); goto loc_000FCA79; } /* jne: not equal / not zero */

loc_000FCA91: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FCA9B; /* je: equal / zero */

loc_000FCA95: ;
    SET_LO8(eax, MEM8(esi + 3));
    MEM8(edi + 3) = LO8(eax);

loc_000FCA9B: ;
    POP32(esp, edi);
    MEM8(esi + 3) = 0x80;
    MEM8(esi + 1) = 0x80;
    POP32(esp, esi);
    POP32(esp, ebp);
    SET_LO8(eax, LO8(ebx));
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FCAAC
 * Original: 0x000FCAAC - 0x000FCB13 (103 bytes, 37 insns)
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FCAAC(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FCAAC: ;
    eax = MEM32(esp + 4);
    edx = MEM32(eax + 4);
    edx = ZX8(MEM8(edx + 4));
    edx = edx & 0x7F;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    edx--;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(4) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 4 (32-bit) */
    MEM32(ecx + 0x14) = edx;
    if (CMP_L(_fas, _fbs)) goto loc_000FCACC; /* jl: less (signed <) */

loc_000FCAC3: ;
    MEM32(ecx + 0x14) = 0x20;
    goto loc_000FCB10;

loc_000FCACC: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    edx = edx ^ 2;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM32(ecx + 0x14) = edx;
    PUSH32(esp, edi);
    edi = MEM32(eax + esi * 4);
    _fa = (uint32_t)(MEM8(edi)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edi), 1 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FCAEE; /* jne: not equal / not zero */

loc_000FCAE0: ;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(1) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, 1 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FCB0E; /* je: equal / zero */

loc_000FCAE5: ;
    MEM32(ecx + 0x14) = 0x20;
    goto loc_000FCB0E;

loc_000FCAEE: ;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(1) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, 1 (32-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_000FCB0E; /* jbe: below or equal (unsigned <=) */

loc_000FCAF3: ;
    eax = MEM32(eax + 8);
    eax = ZX8(MEM8(eax + 4));
    eax = eax & 0x7F;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(3) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 3 (32-bit) */
    if (CMP_A(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FCB01u); goto loc_000FCAE5; } /* ja: above (unsigned >) */

loc_000FCB03: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(2) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 2 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FCB0E; /* jne: not equal / not zero */

loc_000FCB08: ;
    _fb = (uint32_t)(0x10) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edx = edx + 0x10;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    MEM32(ecx + 0x14) = edx;

loc_000FCB0E: ;
    POP32(esp, edi);
    POP32(esp, esi);

loc_000FCB10: ;
    esp += 12; return; /* ret 8 */

}

/**
 * sub_000FCB13
 * Original: 0x000FCB13 - 0x000FCC00 (237 bytes, 90 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FCB13(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FCB13: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x14) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x14;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = MEM32(ebp + 8);
    SET_LO8(eax, MEM8(esi + 1));
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)((LO8(eax)) & (0x40)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 0x40 (8-bit) */
    MEM8(ebp + -1) = LO8(ebx);
    if (CMP_EQ(_fa, _fb)) goto loc_000FCB56; /* je: equal / zero */

loc_000FCB2A: ;
    _fa = (uint32_t)(MEM32(esi + 8)) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 8), ebx (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FCB56; /* jne: not equal / not zero */

loc_000FCB2F: ;
    edx = ebp + -12;
    MEM32(ebp + -8) = edx;
    edx = ebp + -12;
    MEM32(ebp + -12) = edx;
    edx = ebp + -20;
    MEM8(ebp + -1) = 1;
    MEM8(ebp + -20) = LO8(ebx);
    MEM8(ebp + -18) = 4;
    MEM32(ebp + -16) = ebx;
    MEM32(esi + 8) = 0xFBE50;
    MEM32(esi + 0xC) = edx;

loc_000FCB56: ;
    eax = ZX8(LO8(eax));
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa == 0)) goto loc_000FCBAC; /* je: equal / zero */

loc_000FCB5D: ;
    _fb = (uint32_t)(7) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 7;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_000FCBA4; /* je: equal / zero */

loc_000FCB62: ;
    _fb = (uint32_t)(0x37) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 0x37;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_000FCB8E; /* je: equal / zero */

loc_000FCB67: ;
    _fb = (uint32_t)(3) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 3;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_000FCB86; /* je: equal / zero */

loc_000FCB6C: ;
    _fb = (uint32_t)(0x3F) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 0x3F;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_000FCB7E; /* je: equal / zero */

loc_000FCB71: ;
    _fb = (uint32_t)(0x41) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 0x41;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa != 0)) goto loc_000FCBC1; /* jne: not equal / not zero */

loc_000FCB76: ;
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCB7Cu); RECOMP_ABI_CALL(0x000FC96Bu, sub_000FC96B); /* call 0x000FC96B */

loc_000FCB7C: ;
    goto loc_000FCBCE;

loc_000FCB7E: ;
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCB84u); RECOMP_ABI_CALL(0x000FC8E5u, sub_000FC8E5); /* call 0x000FC8E5 */

loc_000FCB84: ;
    goto loc_000FCBCE;

loc_000FCB86: ;
    eax = ecx + 0x18;
    MEM32(esi + 0x18) = eax;
    goto loc_000FCBC1;

loc_000FCB8E: ;
    _fa = (uint32_t)(MEM32(esi + 0x10)) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x10), ebx (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FCB99; /* jne: not equal / not zero */

loc_000FCB93: ;
    eax = MEM32(ecx + 8);
    MEM32(esi + 0x10) = eax;

loc_000FCB99: ;
    _fa = (uint32_t)(MEM8(esi + 0x29)) & 0xFFu; _fb = (uint32_t)(9) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(esi + 0x29), 9 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FCBC1; /* jne: not equal / not zero */

loc_000FCB9F: ;
    MEM32(ecx + 0x18) = ebx;
    goto loc_000FCBC1;

loc_000FCBA4: ;
    SET_LO8(eax, MEM8(ecx + 5));
    MEM8(esi + 0x14) = LO8(eax);
    goto loc_000FCBC1;

loc_000FCBAC: ;
    SET_LO8(eax, MEM8(ecx + 5));
    MEM8(esi + 0x14) = LO8(eax);
    eax = ecx + 0x18;
    MEM32(esi + 0x18) = eax;
    SET_LO8(eax, MEM8(ecx + 4));
    SET_LO8(eax, (uint32_t)(LO8(eax)) >> ((7) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    MEM8(esi + 0x1E) = LO8(eax);

loc_000FCBC1: ;
    eax = MEM32(ecx + 0xC);
    PUSH32(esp, esi);
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x18;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCBCEu); RECOMP_ABI_CALL(0x000FF25Eu, sub_000FF25E); /* call 0x000FF25E */

loc_000FCBCE: ;
    _fa = (uint32_t)(MEM8(ebp + -1)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebp + -1), LO8(ebx) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FCBFA; /* je: equal / zero */

loc_000FCBD3: ;
    ecx = eax;
    ecx = ecx & 0xC0000000u;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0x40000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0x40000000 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FCBF4; /* jne: not equal / not zero */

loc_000FCBE3: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, ebx);
    PUSH32(esp, ebx);
    PUSH32(esp, ebx);
    PUSH32(esp, ebx);
    eax = ebp + -20;
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A4C); PUSH32(esp, 0x000FCBF1u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FCBEBu); } /* indirect call */
    }

loc_000FCBF1: ;
    eax = MEM32(esi + 4);

loc_000FCBF4: ;
    MEM32(esi + 8) = ebx;
    MEM32(esi + 0xC) = ebx;

loc_000FCBFA: ;
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FCC00
 * Original: 0x000FCC00 - 0x000FCC42 (66 bytes, 25 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FCC00(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FCC00: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 8);
    eax = esi + 4;
    edx = MEM32(eax);
    _fa = (uint32_t)(MEM8(edx)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edx), 1 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FCC1A; /* jne: not equal / not zero */

loc_000FCC0F: ;
    SET_LO8(edx, MEM8(edx + 4));
    SET_LO8(edx, LO8(edx) & ((0x7F) & 0xFFu));
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(edx), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FCC23; /* je: equal / zero */

loc_000FCC1A: ;
    MEM32(ecx + 0x14) = 0x20;
    goto loc_000FCC3E;

loc_000FCC23: ;
    edx = MEM32(esp + 0xC);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(1) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 1 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FCC32; /* jne: not equal / not zero */

loc_000FCC2C: ;
    { uint32_t _d = MEM32(ecx + 0x14), _r = _d & 0;
      MEM32(ecx + 0x14) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    goto loc_000FCC3E;

loc_000FCC32: ;
    esi = MEM32(esi);
    edx--;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    PUSH32(esp, edx);
    PUSH32(esp, eax);
    MEM32(eax) = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCC3Eu); RECOMP_ABI_CALL(0x000FCAACu, sub_000FCAAC); /* call 0x000FCAAC */

loc_000FCC3E: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FCC42
 * Original: 0x000FCC42 - 0x000FCC8D (75 bytes, 32 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FCC42(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FCC42: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x18;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = ecx;
    PUSH32(esp, 5);
    POP32(esp, esi);
    MEM32(ebp + -4) = edi;

loc_000FCC52: ;
    ecx = MEM32(ebp + esi * 4 + -24);
    esi--;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCC5Cu); RECOMP_ABI_CALL(0x000FC714u, sub_000FC714); /* call 0x000FC714 */

loc_000FCC5C: ;
    _fa = (uint32_t)(MEM8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax), 0 (8-bit) */
    MEM32(ebp + esi * 4 + -24) = eax;
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FCC63u); goto loc_000FCC52; } /* jne: not equal / not zero */

loc_000FCC65: ;
    edx = MEM32(0x101AA4);
    PUSH32(esp, 5);
    POP32(esp, eax);
    _fb = (uint32_t)(esi) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - esi;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    _fa = (uint32_t)((MEM8(edx)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edx), 1 (8-bit) */
    ecx = ebp + esi * 4 + -24;
    PUSH32(esp, eax);
    PUSH32(esp, ecx);
    ecx = edi;
    if (CMP_EQ(_fa, _fb)) goto loc_000FCC84; /* je: equal / zero */

loc_000FCC7D: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCC82u); RECOMP_ABI_CALL(0x000FCC00u, sub_000FCC00); /* call 0x000FCC00 */

loc_000FCC82: ;
    goto loc_000FCC89;

loc_000FCC84: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCC89u); RECOMP_ABI_CALL(0x000FCAACu, sub_000FCAAC); /* call 0x000FCAAC */

loc_000FCC89: ;
    POP32(esp, edi);
    POP32(esp, esi);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FCC8D
 * Original: 0x000FCC8D - 0x000FCCE7 (90 bytes, 35 insns)
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FCC8D(void)
{
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FCC8D: ;
    eax = MEM32(esp + 4);
    PUSH32(esp, edi);
    edx = ecx;
    { uint32_t _d = MEM8(edx + 0xA0), _r = _d & ((0) & 0xFFu);
      MEM8(edx + 0xA0) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(edx + 0xA1), _r = _d & ((0) & 0xFFu);
      MEM8(edx + 0xA1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM32(edx + 0x98) = eax;
    eax = MEM32(esp + 0xC);
    MEM32(edx + 0x9C) = eax;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    PUSH32(esp, 0xC);
    POP32(esp, ecx);
    edi = edx;
    { uint32_t _c = ecx, _e = edi; uint32_t _v = eax;
    if (!g_df && (uint64_t)_e + (uint64_t)_c * 4u <= 0xFD000000u) {
      { uint32_t *_p = (uint32_t*)XBOX_PTR(_e); uint32_t _i; for (_i = 0; _i < _c; _i++) _p[_i] = _v; }
      edi = _e + _c * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < _c; _i++) MEM32(_e + _i*_st) = _v;
      edi = _e + _c * _st; }
    ecx = 0; } /* rep stosd */
    MEM16(edi) = LO16(eax); edi += RECOMP_DF_STEP(2); /* stosw */
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    PUSH32(esp, 0xC);
    POP32(esp, ecx);
    edi = edx + 0x32;
    { uint32_t _c = ecx, _e = edi; uint32_t _v = eax;
    if (!g_df && (uint64_t)_e + (uint64_t)_c * 4u <= 0xFD000000u) {
      { uint32_t *_p = (uint32_t*)XBOX_PTR(_e); uint32_t _i; for (_i = 0; _i < _c; _i++) _p[_i] = _v; }
      edi = _e + _c * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < _c; _i++) MEM32(_e + _i*_st) = _v;
      edi = _e + _c * _st; }
    ecx = 0; } /* rep stosd */
    MEM16(edi) = LO16(eax); edi += RECOMP_DF_STEP(2); /* stosw */
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    PUSH32(esp, 0xC);
    POP32(esp, ecx);
    edi = edx + 0x64;
    { uint32_t _c = ecx, _e = edi; uint32_t _v = eax;
    if (!g_df && (uint64_t)_e + (uint64_t)_c * 4u <= 0xFD000000u) {
      { uint32_t *_p = (uint32_t*)XBOX_PTR(_e); uint32_t _i; for (_i = 0; _i < _c; _i++) _p[_i] = _v; }
      edi = _e + _c * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < _c; _i++) MEM32(_e + _i*_st) = _v;
      edi = _e + _c * _st; }
    ecx = 0; } /* rep stosd */
    MEM16(edi) = LO16(eax); edi += RECOMP_DF_STEP(2); /* stosw */
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    edi = edx + 0xA4;
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    eax = edx;
    POP32(esp, edi);
    esp += 12; return; /* ret 8 */

}

/**
 * sub_000FCCE7
 * Original: 0x000FCCE7 - 0x000FCD37 (80 bytes, 20 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FCCE7(void)
{
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FCCE7: ;
    edx = ZX8(MEM8(ecx + 0x79));
    eax = MEM32(ecx + 0xE0);
    edx = (uint32_t)(edx) << ((5) & 31u);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    PUSH32(esp, esi);
    esi = eax + edx + 1;
    SET_LO8(eax, MEM8(esi));
    MEM8(ecx + 0x79) = LO8(eax);
    MEM8(esi) = 0x80;
    eax = MEM32(ecx + 0xE0);
    MEM8(eax + edx + 2) = 0x80;
    eax = MEM32(ecx + 0xE0);
    MEM8(eax + edx + 3) = 0x80;
    eax = MEM32(ecx + 0xE0);
    { uint32_t _d = MEM32(eax + edx + 0x1C), _r = _d & 0;
      MEM32(eax + edx + 0x1C) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    eax = MEM32(ecx + 0xE0);
    { uint32_t _d = MEM8(eax + edx + 7), _r = _d | ((0xFF) & 0xFFu);
      MEM8(eax + edx + 7) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    eax = MEM32(ecx + 0xE0);
    _fb = (uint32_t)(edx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + edx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    POP32(esp, esi);
    esp += 4; return; /* ret */

}

/**
 * sub_000FCD37
 * Original: 0x000FCD37 - 0x000FCD4B (20 bytes, 8 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FCD37(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FCD37: ;
    eax = MEM32(esp + 4);
    ecx = MEM32(eax + 8);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FCD48; /* je: equal / zero */

loc_000FCD42: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, MEM32(eax + 0xC));
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = ecx; PUSH32(esp, 0x000FCD48u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FCD46u); } /* indirect call */
    }

loc_000FCD48: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FCD4B
 * Original: 0x000FCD4B - 0x000FCD94 (73 bytes, 26 insns)
 * CC: cdecl, 3 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FCD4B(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FCD4B: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x10) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x10;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    eax = ZX8(MEM8(ebp + 0xC));
    { uint32_t _d = MEM32(ebp + -16), _r = _d & 0;
      MEM32(ebp + -16) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _d = MEM32(ebp + -8), _r = _d & 0;
      MEM32(ebp + -8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM32(ebp + -12) = 9;
    MEM32(ebp + -4) = 0xD;
    ecx = MEM32(ebp + eax * 4 + -16);
    eax = ZX16(MEM16(ebp + 8));
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = ((int64_t)(int32_t)(eax) * (int64_t)(int32_t)(0x38) != (int64_t)(int32_t)((uint32_t)(eax) * (uint32_t)(0x38)));
    eax = (uint32_t)((int32_t)eax * (int32_t)0x38);
    PUSH32(esp, esi);
    PUSH32(esp, 6);
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    POP32(esp, esi);
    { uint64_t _dividend = ((uint64_t)edx << 32) | eax; uint32_t _dv = (uint32_t)(esi);
      eax = (uint32_t)(_dividend / _dv);
      edx = (uint32_t)(_dividend % _dv); }
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0 (32-bit) */
    POP32(esp, esi);
    if (CMP_NE(_fa, _fb)) goto loc_000FCD87; /* jne: not equal / not zero */

loc_000FCD85: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */

loc_000FCD87: ;
    _fa = (uint32_t)(MEM8(ebp + 0x10)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebp + 0x10), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FCD90; /* je: equal / zero */

loc_000FCD8D: ;
    eax = (uint32_t)(eax) << ((3) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */

loc_000FCD90: ;
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 16; return; /* ret 12 */

}

/**
 * sub_000FCD94
 * Original: 0x000FCD94 - 0x000FCDC9 (53 bytes, 22 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FCD94(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FCD94: ;
    PUSH32(esp, esi);
    eax = 0xFA798;
    esi = 0xFA7A8;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, esi (32-bit) */
    ecx = eax;
    if (CMP_AE(_fa, _fb)) goto loc_000FCDBF; /* jae: above or equal (unsigned >=) */

loc_000FCDA5: ;
    edx = MEM32(esp + 8);

loc_000FCDA9: ;
    eax = MEM32(ecx);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FCDB8; /* je: equal / zero */

loc_000FCDAF: ;
    _fa = (uint32_t)(HI8(edx)) & 0xFFu; _fb = (uint32_t)(MEM8(eax + 1)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp HI8(edx), MEM8(eax + 1) (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FCDB8; /* jne: not equal / not zero */

loc_000FCDB4: ;
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fb = (uint32_t)(MEM8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(edx), MEM8(eax) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FCDC5; /* je: equal / zero */

loc_000FCDB8: ;
    _fb = (uint32_t)(4) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + 4;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, esi (32-bit) */
    if (CMP_B(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FCDBDu); goto loc_000FCDA9; } /* jb: below (unsigned <) */

loc_000FCDBF: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */

loc_000FCDC1: ;
    POP32(esp, esi);
    esp += 8; return; /* ret 4 */

loc_000FCDC5: ;
    eax = MEM32(ecx);
    { RECOMP_BACK_EDGE(0x000FCDC7u); goto loc_000FCDC1; }

}

/**
 * sub_000FCDC9
 * Original: 0x000FCDC9 - 0x000FCDE9 (32 bytes, 13 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FCDC9(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */

loc_000FCDC9: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    SET_LO8(eax, MEM8(ebp + 0xB));
    MEM8(ebp + -4) = LO8(eax);
    SET_LO8(eax, MEM8(ebp + 0xA));
    MEM8(ebp + -3) = LO8(eax);
    eax = MEM32(ebp + 8);
    MEM8(ebp + -2) = HI8(eax);
    MEM8(ebp + -1) = LO8(eax);
    eax = MEM32(ebp + -4);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FCDE9
 * Original: 0x000FCDE9 - 0x000FCE43 (90 bytes, 33 insns)
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FCDE9(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FCDE9: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, edi);
    edi = MEM32(ebp + 8);
    esi = MEM32(edi + 0x18);
    ebx = 0x103;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x000FCE00u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FCDFAu); } /* indirect call */
    }

loc_000FCE00: ;
    _fa = (uint32_t)((MEM8(esi + 0xC)) & (6)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0xC), 6 (8-bit) */
    ecx = MEM32(ebp + 0xC);
    MEM8(ebp + 0xB) = LO8(eax);
    if (CMP_EQ(_fa, _fb)) goto loc_000FCE20; /* je: equal / zero */

loc_000FCE0C: ;
    eax = 0xC000009Du;
    SET_LO8(edx, 0); /* xor self */
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    ebx = eax;
    MEM32(ecx + 0x10) = eax;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AAC); PUSH32(esp, 0x000FCE1Eu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FCE18u); } /* indirect call */
    }

loc_000FCE1E: ;
    goto loc_000FCE31;

loc_000FCE20: ;
    eax = MEM32(ecx + 0x5C);
    { uint32_t _d = MEM8(eax + 3), _r = _d | ((1) & 0xFFu);
      MEM8(eax + 3) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0);
    PUSH32(esp, ecx);
    PUSH32(esp, edi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AA8); PUSH32(esp, 0x000FCE31u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FCE2Bu); } /* indirect call */
    }

loc_000FCE31: ;
    SET_LO8(ecx, MEM8(ebp + 0xB));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x000FCE3Au); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FCE34u); } /* indirect call */
    }

loc_000FCE3A: ;
    POP32(esp, edi);
    POP32(esp, esi);
    eax = ebx;
    POP32(esp, ebx);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FCE43
 * Original: 0x000FCE43 - 0x000FCE83 (64 bytes, 21 insns)
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FCE43(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FCE43: ;
    eax = MEM32(esp + 8);
    PUSH32(esp, esi);
    esi = MEM32(esp + 8);
    ecx = MEM32(esi + 0x10);
    MEM32(ecx + 0x10) = eax;
    ecx = 0xC0000000u;
    eax = eax & ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ecx (32-bit) */
    eax = MEM32(esi + 0x10);
    if (CMP_NE(_fa, _fb)) goto loc_000FCE66; /* jne: not equal / not zero */

loc_000FCE60: ;
    { uint32_t _d = MEM32(eax + 0x14), _r = _d & 0;
      MEM32(eax + 0x14) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    goto loc_000FCE6C;

loc_000FCE66: ;
    ecx = MEM32(esi + 0x2C);
    MEM32(eax + 0x14) = ecx;

loc_000FCE6C: ;
    ecx = MEM32(esi + 0x10);
    SET_LO8(edx, 0); /* xor self */
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AAC); PUSH32(esp, 0x000FCE77u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FCE71u); } /* indirect call */
    }

loc_000FCE77: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, MEM32(esi));
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AB0); PUSH32(esp, 0x000FCE7Fu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FCE79u); } /* indirect call */
    }

loc_000FCE7F: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FCE83
 * Original: 0x000FCE83 - 0x000FCE9F (28 bytes, 10 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FCE83(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FCE83: ;
    eax = MEM32(0x1E00FC);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x1E00FC) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x1E00FC (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FCE9E; /* je: equal / zero */

loc_000FCE8F: ;
    eax = MEM32(eax + 8);
    eax = MEM32(eax + 0x14);
    eax = MEM32(eax + 0x18);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0);
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(eax + 0x30); PUSH32(esp, 0x000FCE9Eu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FCE9Bu); } /* indirect call */
    }

loc_000FCE9E: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FCE9F
 * Original: 0x000FCE9F - 0x000FCEC6 (39 bytes, 18 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FCE9F(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FCE9F: ;
    eax = ecx;
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(eax + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax + 4), edx (32-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_000FCEC5; /* jbe: below or equal (unsigned <=) */

loc_000FCEA8: ;
    PUSH32(esp, esi);
    PUSH32(esp, edi);

loc_000FCEAA: ;
    edi = MEM32(eax);
    _fb = (uint32_t)(edx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edi = edi + edx;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, 8);
    POP32(esp, ecx);
    esi = 0x1018C8;
    _fb = (uint32_t)(0x1000) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edx = edx + 0x1000;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    { uint64_t _n = (uint64_t)ecx * 4u;
    if (!g_df && esi < 0xFD000000u && edi < 0xFD000000u && (uint64_t)esi + _n <= 0xFD000000u && (uint64_t)edi + _n <= 0xFD000000u) {
      uint8_t *_d = (uint8_t*)XBOX_PTR(edi), *_s = (uint8_t*)XBOX_PTR(esi);
      if ((uint64_t)edi + _n <= esi || (uint64_t)esi + _n <= edi) memcpy(_d, _s, (size_t)_n);
      else { uint32_t _i; for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*4u) = MEM32(esi + _i*4u); }
      esi += ecx * 4u; edi += ecx * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*_st) = MEM32(esi + _i*_st);
      esi += ecx * _st; edi += ecx * _st; }
    ecx = 0; } /* rep movsd */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(eax + 4)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, MEM32(eax + 4) (32-bit) */
    if (CMP_B(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FCEC1u); goto loc_000FCEAA; } /* jb: below (unsigned <) */

loc_000FCEC3: ;
    POP32(esp, edi);
    POP32(esp, esi);

loc_000FCEC5: ;
    esp += 4; return; /* ret */

}

/**
 * sub_000FCEC6
 * Original: 0x000FCEC6 - 0x000FCEE0 (26 bytes, 11 insns)
 * CC: cdecl, 1 params, returns int_zero
 * Frame: fpo_leaf
 */
void sub_000FCEC6(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FCEC6: ;
    eax = MEM32(esp + 4);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(1) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 1 (32-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_000FCEDB; /* jbe: below or equal (unsigned <=) */

loc_000FCECF: ;
    ecx = eax + -1;
    _fa = (uint32_t)((eax) & (ecx)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test eax, ecx (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FCEDB; /* jne: not equal / not zero */

loc_000FCED6: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    goto loc_000FCEDD;

loc_000FCEDB: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */

loc_000FCEDD: ;
    esp += 8; return; /* ret 4 */

}

/**
 * sub_000FCEE0
 * Original: 0x000FCEE0 - 0x000FCEF6 (22 bytes, 10 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FCEE0(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FCEE0: ;
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(eax, 0); /* xor self */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    ecx++;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */

loc_000FCEE5: ;
    _fa = (uint32_t)((MEM32(esp + 4)) & (ecx)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test MEM32(esp + 4), ecx (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FCEF3; /* jne: not equal / not zero */

loc_000FCEEB: ;
    SET_LO8(eax, LO8(eax) + 1);
    _fa = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    ecx = (uint32_t)(ecx) << ((1) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0x20) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0x20 (8-bit) */
    if (CMP_B(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FCEF1u); goto loc_000FCEE5; } /* jb: below (unsigned <) */

loc_000FCEF3: ;
    esp += 8; return; /* ret 4 */

}

/**
 * sub_000FCEF6
 * Original: 0x000FCEF6 - 0x000FD0DC (486 bytes, 139 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FCEF6(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FCEF6: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x14) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x14;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    edx = MEM32(ebp + 0xC);
    PUSH32(esp, ebx);
    ebx = MEM32(ebp + 8);
    ecx = MEM32(ebx + 0x10);
    eax = MEM32(ecx + 0x5C);
    PUSH32(esp, esi);
    MEM32(ebp + -12) = eax;
    eax = 0xC0000000u;
    esi = edx;
    PUSH32(esp, edi);
    edi = MEM32(ebx + 0x28);
    esi = esi & eax;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, eax (32-bit) */
    MEM32(ebp + -8) = edi;
    MEM32(ebp + -4) = ecx;
    if (CMP_NE(_fa, _fb)) goto loc_000FCF33; /* jne: not equal / not zero */

loc_000FCF24: ;
    { uint32_t _d = MEM32(ecx + 0x14), _r = _d & 0;
      MEM32(ecx + 0x14) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    eax = MEM32(ebx + 0x10);
    MEM32(eax + 0x10) = edx;
    goto loc_000FD0A8;

loc_000FCF33: ;
    SET_LO16(eax, MEM16(edi + 6));
    PUSH32(esp, MEM32(edi));
    MEM8(ebp + 0xA) = HI8(eax);
    MEM8(ebp + 0xB) = LO8(eax);
    SET_LO16(eax, MEM16(edi + 4));
    ecx = ZX16(MEM16(ebp + 0xA));
    MEM8(ebp + 0xE) = HI8(eax);
    MEM8(ebp + 0xF) = LO8(eax);
    esi = ZX16(MEM16(ebp + 0xE));
    _fa = ((int64_t)(int32_t)(esi) * (int64_t)(int32_t)(ecx) != (int64_t)(int32_t)((uint32_t)(esi) * (uint32_t)(ecx)));
    esi = (uint32_t)((int32_t)esi * (int32_t)ecx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCF59u); RECOMP_ABI_CALL(0x000FCDC9u, sub_000FCDC9); /* call 0x000FCDC9 */

loc_000FCF59: ;
    ecx = ZX16(MEM16(ebp + 0xA));
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    MEM32(ebp + 0xC) = eax;
    { uint64_t _r = (uint64_t)(uint32_t)eax * (uint64_t)(uint32_t)(ecx);
      _fa = ((_r >> 32) != 0); eax = (uint32_t)_r; edx = (uint32_t)((uint64_t)_r >> 32); }
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, 0 (32-bit) */
    MEM32(ebp + -20) = eax;
    MEM32(ebp + -16) = edx;
    if (CMP_NE(_fa, _fb)) goto loc_000FCF72; /* jne: not equal / not zero */

loc_000FCF6D: ;
    esi = 0x2000;

loc_000FCF72: ;
    PUSH32(esp, ecx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCF78u); RECOMP_ABI_CALL(0x000FCEC6u, sub_000FCEC6); /* call 0x000FCEC6 */

loc_000FCF78: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD0C9; /* je: equal / zero */

loc_000FCF80: ;
    edx = ZX16(MEM16(ebp + 0xA));
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0x1000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0x1000 (32-bit) */
    if (CMP_A(_fa, _fb)) goto loc_000FD0C9; /* ja: above (unsigned >) */

loc_000FCF90: ;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(0x4000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, 0x4000 (32-bit) */
    if (CMP_A(_fa, _fb)) goto loc_000FD0C9; /* ja: above (unsigned >) */

loc_000FCF9C: ;
    _fa = (uint32_t)((LO16(esi)) & (0xFFF)) & 0xFFFFu; _fb = (uint32_t)(0) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* test LO16(esi), 0xFFF (16-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD0C9; /* jne: not equal / not zero */

loc_000FCFA7: ;
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(ebp + 0xC)) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + 0xC), ecx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD0C9; /* je: equal / zero */

loc_000FCFB2: ;
    eax = MEM32(ebp + -16);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ecx (32-bit) */
    if (CMP_B(_fa, _fb)) goto loc_000FD0C9; /* jb: below (unsigned <) */

loc_000FCFBD: ;
    if (CMP_A(_fa, _fb)) goto loc_000FCFC8; /* ja: above (unsigned >) */

loc_000FCFBF: ;
    _fa = (uint32_t)(MEM32(ebp + -20)) & 0xFFFFFFFFu; _fb = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + -20), esi (32-bit) */
    if (CMP_B(_fa, _fb)) goto loc_000FD0C9; /* jb: below (unsigned <) */

loc_000FCFC8: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(1) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 1 (32-bit) */
    if (CMP_A(_fa, _fb)) goto loc_000FD0C9; /* ja: above (unsigned >) */

loc_000FCFD1: ;
    if (CMP_B(_fa, _fb)) goto loc_000FCFDD; /* jb: below (unsigned <) */

loc_000FCFD3: ;
    _fa = (uint32_t)(MEM32(ebp + -20)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + -20), 0 (32-bit) */
    if (CMP_A(_fa, _fb)) goto loc_000FD0C9; /* ja: above (unsigned >) */

loc_000FCFDD: ;
    ecx = MEM32(ebp + -20);
    PUSH32(esp, edx);
    MEM32(ebx + 0x160) = ecx;
    MEM32(ebx + 0x164) = eax;
    MEM32(ebx + 0x168) = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FCFF8u); RECOMP_ABI_CALL(0x000FCEE0u, sub_000FCEE0); /* call 0x000FCEE0 */

loc_000FCFF8: ;
    eax = ZX8(LO8(eax));
    MEM32(ebx + 0x158) = eax;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    PUSH32(esp, eax);
    PUSH32(esp, esi);
    PUSH32(esp, MEM32(ebp + -16));
    MEM32(ebx + 0x148) = 0xC;
    PUSH32(esp, MEM32(ebp + -20));
    edi = ebx + 0x140;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD020u); RECOMP_ABI_CALL(0x00094A40u, sub_00094A40); /* call 0x00094A40 */

loc_000FD020: ;
    MEM32(edi) = eax;
    eax = MEM32(ebp + -12);
    esi = (uint32_t)(esi) >> ((0xC) & 31u);
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    MEM32(edi + 4) = edx;
    MEM32(ebx + 0x14C) = 1;
    MEM32(ebx + 0x150) = esi;
    MEM32(ebx + 0x154) = 0x1000;
    eax = MEM32(eax + 0x10);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x70000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x70000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD087; /* je: equal / zero */

loc_000FD04F: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x74004) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x74004 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD0A5; /* jne: not equal / not zero */

loc_000FD056: ;
    eax = MEM32(ebp + -4);
    edx = MEM32(eax + 0x30);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    PUSH32(esp, 8);
    POP32(esp, ecx);
    edi = edx;
    { uint32_t _c = ecx, _e = edi; uint32_t _v = eax;
    if (!g_df && (uint64_t)_e + (uint64_t)_c * 4u <= 0xFD000000u) {
      { uint32_t *_p = (uint32_t*)XBOX_PTR(_e); uint32_t _i; for (_i = 0; _i < _c; _i++) _p[_i] = _v; }
      edi = _e + _c * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < _c; _i++) MEM32(_e + _i*_st) = _v;
      edi = _e + _c * _st; }
    ecx = 0; } /* rep stosd */
    eax = MEM32(ebx + 0x160);
    MEM32(edx + 8) = eax;
    eax = MEM32(ebx + 0x164);
    MEM32(edx + 0xC) = eax;
    MEM8(edx + 0x1A) = 1;
    eax = MEM32(ebx + 0x10);
    MEM32(eax + 0x14) = 0x20;
    goto loc_000FD09E;

loc_000FD087: ;
    eax = MEM32(ebp + -4);
    PUSH32(esp, 6);
    esi = edi;
    edi = MEM32(eax + 0x30);
    POP32(esp, ecx);
    { uint64_t _n = (uint64_t)ecx * 4u;
    if (!g_df && esi < 0xFD000000u && edi < 0xFD000000u && (uint64_t)esi + _n <= 0xFD000000u && (uint64_t)edi + _n <= 0xFD000000u) {
      uint8_t *_d = (uint8_t*)XBOX_PTR(edi), *_s = (uint8_t*)XBOX_PTR(esi);
      if ((uint64_t)edi + _n <= esi || (uint64_t)esi + _n <= edi) memcpy(_d, _s, (size_t)_n);
      else { uint32_t _i; for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*4u) = MEM32(esi + _i*4u); }
      esi += ecx * 4u; edi += ecx * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*_st) = MEM32(esi + _i*_st);
      esi += ecx * _st; edi += ecx * _st; }
    ecx = 0; } /* rep movsd */
    eax = MEM32(ebx + 0x10);
    MEM32(eax + 0x14) = 0x18;

loc_000FD09E: ;
    eax = MEM32(ebx + 0x10);
    { uint32_t _d = MEM32(eax + 0x10), _r = _d & 0;
      MEM32(eax + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }

loc_000FD0A5: ;
    edi = MEM32(ebp + -8);

loc_000FD0A8: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, edi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A04); PUSH32(esp, 0x000FD0AFu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD0A9u); } /* indirect call */
    }

loc_000FD0AF: ;
    ecx = MEM32(ebx + 0x10);
    SET_LO8(edx, 0); /* xor self */
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AAC); PUSH32(esp, 0x000FD0BAu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD0B4u); } /* indirect call */
    }

loc_000FD0BA: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, MEM32(ebx));
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AB0); PUSH32(esp, 0x000FD0C2u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD0BCu); } /* indirect call */
    }

loc_000FD0C2: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

loc_000FD0C9: ;
    eax = MEM32(ebp + -4);
    { uint32_t _d = MEM32(eax + 0x14), _r = _d & 0;
      MEM32(eax + 0x14) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    eax = MEM32(ebx + 0x10);
    MEM32(eax + 0x10) = 0xC000014Fu;
    { RECOMP_BACK_EDGE(0x000FD0DAu); goto loc_000FD0A8; }

}

/**
 * sub_000FD0DC
 * Original: 0x000FD0DC - 0x000FD15D (129 bytes, 48 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FD0DC(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FD0DC: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    eax = MEM32(edx + 0x5C);
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = ecx;
    PUSH32(esp, edi);
    edi = MEM32(eax + 8);
    MEM8(esi + 0x4F) = 0x2F;
    ecx = MEM32(esi + 0x158);
    eax = MEM32(edi);
    edx = MEM32(edi + 4);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD0FFu); RECOMP_ABI_CALL(0x0009C140u, sub_0009C140); /* call 0x0009C140 */

loc_000FD0FF: ;
    ecx = MEM32(esi + 0x158);
    ebx = MEM32(edi + 8);
    edx = eax;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM32(esi + 0x28) = eax;
    MEM32(esi + 0x2C) = eax;
    MEM32(esi + 0x30) = 0xFCE43;
    { uint32_t _c = ((LO8(ecx)) & 31u);
      ebx = (uint32_t)(ebx) >> _c;
      if (_c) { _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */ } }
    SET_LO16(ecx, MEM16(edi + 0xA));
    _fa = ((int64_t)(int16_t)(LO16(ecx)) * (int64_t)(int16_t)(0x64) != (int64_t)(int16_t)((uint32_t)(LO16(ecx)) * (uint32_t)(0x64)));
    SET_LO16(ecx, (uint32_t)((int32_t)LO16(ecx) * (int32_t)0x64));
    MEM16(esi + 0x34) = LO16(ecx);
    ecx = esi + 0x4F;
    MEM8(esi + 0x37) = LO8(eax);
    MEM8(esi + 0x36) = 2;
    edi = ecx;
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    PUSH32(esp, edx);
    MEM8(ecx) = 0x2F;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD140u); RECOMP_ABI_CALL(0x000FCDC9u, sub_000FCDC9); /* call 0x000FCDC9 */

loc_000FD140: ;
    MEM32(esi + 0x51) = eax;
    MEM8(ebp + -4) = HI8(ebx);
    MEM8(ebp + -3) = LO8(ebx);
    SET_LO16(eax, MEM16(ebp + -4));
    ecx = esi;
    MEM16(esi + 0x56) = LO16(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD158u); RECOMP_ABI_CALL(0x000FED5Au, sub_000FED5A); /* call 0x000FED5A */

loc_000FD158: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FD15D
 * Original: 0x000FD15D - 0x000FD22B (206 bytes, 72 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FD15D(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FD15D: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0xC) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0xC;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    eax = MEM32(ebp + 8);
    ecx = MEM32(eax + 0x2C);
    PUSH32(esp, edi);
    edi = MEM32(eax + 0x28);
    _fb = (uint32_t)(edi) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + edi;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, ecx (32-bit) */
    MEM32(ebp + -8) = ecx;
    if (CMP_AE(_fa, _fb)) goto loc_000FD21D; /* jae: above or equal (unsigned >=) */

loc_000FD17A: ;
    edx = edi;
    _fb = (uint32_t)(0x1018C8) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    edx = edx - 0x1018C8;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    PUSH32(esp, ebx);
    MEM32(ebp + -12) = edx;
    PUSH32(esp, esi);

loc_000FD187: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(edi)) & 0xFFFFFFFFu; _fb = (uint32_t)(0x46313539) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(edi), 0x46313539 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD201; /* jne: not equal / not zero */

loc_000FD191: ;
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(8) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 8 (32-bit) */
    MEM32(ebp + -4) = eax;
    if (CMP_EQ(_fa, _fb)) goto loc_000FD1AC; /* je: equal / zero */

loc_000FD19A: ;
    esi = MEM32(edx + eax * 4 + 0x1018C8);
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(eax * 4 + 0x1018C8)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, MEM32(eax * 4 + 0x1018C8) (32-bit) */
    if (CMP_EQ(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FD1A8u); goto loc_000FD191; } /* je: equal / zero */

loc_000FD1AA: ;
    goto loc_000FD201;

loc_000FD1AC: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, edi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A94); PUSH32(esp, 0x000FD1B3u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD1ADu); } /* indirect call */
    }

loc_000FD1B3: ;
    esi = esi | 0xFFFFFFFFu;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    _fa = (uint32_t)(MEM32(ebp + 0xC)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + 0xC), 0 (32-bit) */
    ebx = eax;
    if (CMP_L(_fas, _fbs)) goto loc_000FD1C5; /* jl: less (signed <) */

loc_000FD1BE: ;
    MEM32(ebp + 0xC) = 0xC000003Eu;

loc_000FD1C5: ;
    eax = ebx;
    eax = eax & 6;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(2) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 2 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD1E0; /* jne: not equal / not zero */

loc_000FD1CE: ;
    esi = ebx;
    esi = esi & 0xFFFFFFFDu;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    esi = esi | 4;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, esi);
    PUSH32(esp, 0x20);
    PUSH32(esp, edi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A90); PUSH32(esp, 0x000FD1E0u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD1DAu); } /* indirect call */
    }

loc_000FD1E0: ;
    { uint32_t _r = MEM32(ebp + -4) - 1;
      MEM32(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu;
      _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */ }
    eax = MEM32(ebp + -4);
    MEM32(edi + eax * 4) = 0x4C494146;
    if ((_fa != 0)) { RECOMP_BACK_EDGE(0x000FD1EDu); goto loc_000FD1E0; } /* jne: not equal / not zero */

loc_000FD1EF: ;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(0xFFFFFFFFu) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, 0xFFFFFFFFu (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD1FE; /* je: equal / zero */

loc_000FD1F4: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, ebx);
    PUSH32(esp, 0x20);
    PUSH32(esp, edi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A90); PUSH32(esp, 0x000FD1FEu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD1F8u); } /* indirect call */
    }

loc_000FD1FE: ;
    ecx = MEM32(ebp + -8);

loc_000FD201: ;
    edx = MEM32(ebp + -12);
    eax = 0x1000;
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edi = edi + eax;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edx = edx + eax;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, ecx (32-bit) */
    MEM32(ebp + -12) = edx;
    if (CMP_B(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FD212u); goto loc_000FD187; } /* jb: below (unsigned <) */

loc_000FD218: ;
    eax = MEM32(ebp + 8);
    POP32(esp, esi);
    POP32(esp, ebx);

loc_000FD21D: ;
    PUSH32(esp, MEM32(ebp + 0xC));
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD226u); RECOMP_ABI_CALL(0x000FCE43u, sub_000FCE43); /* call 0x000FCE43 */

loc_000FD226: ;
    POP32(esp, edi);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FD22B
 * Original: 0x000FD22B - 0x000FD411 (486 bytes, 133 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FD22B(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FD22B: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = MEM32(ebp + 8);
    ebx = MEM32(esi + 0xC);
    ecx = MEM32(esi + 0x10);
    ebx = ebx & 0xF0000000u;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(MEM32(ebp + 0xC)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + 0xC), 0 (32-bit) */
    PUSH32(esp, edi);
    edi = MEM32(ecx + 0x5C);
    MEM32(ebp + 8) = ecx;
    if (CMP_L(_fas, _fbs)) goto loc_000FD301; /* jl: less (signed <) */

loc_000FD250: ;
    _fb = (uint32_t)(0x10000000) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ebx = ebx + 0x10000000;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(0x20000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, 0x20000000 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD269; /* jne: not equal / not zero */

loc_000FD25E: ;
    _fa = (uint32_t)((MEM8(esi + 0xF)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0xF), 2 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD27C; /* jne: not equal / not zero */

loc_000FD264: ;
    ebx = 0x40000000;

loc_000FD269: ;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(0x40000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, 0x40000000 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD27C; /* jne: not equal / not zero */

loc_000FD271: ;
    _fa = (uint32_t)((MEM8(esi + 0xF)) & (4)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0xF), 4 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD27C; /* jne: not equal / not zero */

loc_000FD277: ;
    ebx = 0x60000000;

loc_000FD27C: ;
    eax = MEM32(esi + 0xC);
    edx = 0xFFFFFFF;
    eax = eax & edx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax | ebx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(0x20000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, 0x20000000 (32-bit) */
    MEM32(esi + 0xC) = eax;
    if (CMP_EQ(_fa, _fb)) goto loc_000FD3BA; /* je: equal / zero */

loc_000FD297: ;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(0x30000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, 0x30000000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD38E; /* je: equal / zero */

loc_000FD2A3: ;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(0x40000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, 0x40000000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD36E; /* je: equal / zero */

loc_000FD2AF: ;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(0x50000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, 0x50000000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD33C; /* je: equal / zero */

loc_000FD2BB: ;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(0x60000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, 0x60000000 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD40A; /* jne: not equal / not zero */

loc_000FD2C7: ;
    eax = eax & edx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    MEM32(esi + 0xC) = eax;
    eax = MEM32(0x1E00FC);
    edx = MEM32(eax);
    eax = MEM32(eax + 4);
    MEM32(eax) = edx;
    MEM32(edx + 4) = eax;
    eax = MEM32(edi + 4);
    MEM32(ecx + 0x14) = eax;
    eax = MEM32(ebp + 0xC);
    SET_LO8(edx, 0); /* xor self */
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    MEM32(ecx + 0x10) = eax;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AAC); PUSH32(esp, 0x000FD2EFu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD2E9u); } /* indirect call */
    }

loc_000FD2EF: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD2F4u); RECOMP_ABI_CALL(0x000FCE83u, sub_000FCE83); /* call 0x000FCE83 */

loc_000FD2F4: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, MEM32(esi));
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AB0); PUSH32(esp, 0x000FD2FCu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD2F6u); } /* indirect call */
    }

loc_000FD2FC: ;
    goto loc_000FD40A;

loc_000FD301: ;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(0x20000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, 0x20000000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD315; /* je: equal / zero */

loc_000FD309: ;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(0x40000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, 0x40000000 (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FD30Fu); goto loc_000FD277; } /* jne: not equal / not zero */

loc_000FD315: ;
    _fa = (uint32_t)(MEM32(ebp + 0xC)) & 0xFFFFFFFFu; _fb = (uint32_t)(0xC000003Eu) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + 0xC), 0xC000003Eu (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FD31Cu); goto loc_000FD277; } /* jne: not equal / not zero */

loc_000FD322: ;
    ecx = esi + 0x28;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD32Au); RECOMP_ABI_CALL(0x000FCE9Fu, sub_000FCE9F); /* call 0x000FCE9F */

loc_000FD32A: ;
    { uint32_t _d = MEM32(ebp + 0xC), _r = _d & 0;
      MEM32(ebp + 0xC) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    ecx = MEM32(ebp + 8);
    _fb = (uint32_t)(0x10000000) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ebx = ebx + 0x10000000;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    { RECOMP_BACK_EDGE(0x000FD337u); goto loc_000FD27C; }

loc_000FD33C: ;
    { uint32_t _d = MEM32(esi + 0x38), _r = _d & 0;
      MEM32(esi + 0x38) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM8(esi + 0x37) = 6;
    eax = MEM32(esi + 0x1C);
    MEM32(esi + 0x3C) = eax;
    MEM8(esi + 0x4F) = 0x2A;
    eax = MEM32(edi + 8);
    { uint32_t _s = MEM32(esi + 0x1C);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      eax = eax - _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    { uint32_t _s = MEM32(edi + 4);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      eax = eax + _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    MEM32(esi + 0x28) = eax;
    eax = MEM32(esi + 0x168);
    MEM32(esi + 0x2C) = eax;
    eax = MEM32(edi + 0xC);
    { uint32_t _s = MEM32(esi + 0x1C);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      eax = eax - _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }

loc_000FD369: ;
    { uint32_t _s = MEM32(edi + 4);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      eax = eax + _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    goto loc_000FD3DB;

loc_000FD36E: ;
    MEM32(esi + 0x28) = 0x1E0104;
    eax = MEM32(esi + 0x168);
    { uint32_t _s = MEM32(esi + 0x1C);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      eax = eax - _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    MEM8(esi + 0x37) = 1;
    MEM32(esi + 0x2C) = eax;
    MEM8(esi + 0x4F) = 0x28;
    eax = MEM32(edi + 0xC);
    { RECOMP_BACK_EDGE(0x000FD38Cu); goto loc_000FD369; }

loc_000FD38E: ;
    eax = MEM32(esi + 0x2C);
    MEM32(esi + 0x38) = eax;
    MEM8(esi + 0x37) = 6;
    eax = esi + 0x168;
    ecx = MEM32(eax);
    MEM32(esi + 0x3C) = ecx;
    ecx = MEM32(edi + 8);
    MEM32(esi + 0x28) = ecx;
    eax = MEM32(eax);
    MEM32(esi + 0x2C) = eax;
    MEM8(esi + 0x4F) = 0x2A;
    eax = MEM32(edi + 0xC);
    { uint32_t _s = MEM32(esi + 0x38);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      eax = eax - _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    goto loc_000FD3DB;

loc_000FD3BA: ;
    MEM32(esi + 0x28) = 0x1E0104;
    eax = MEM32(esi + 0x168);
    { uint32_t _s = MEM32(esi + 0x18);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      eax = eax - _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    MEM8(esi + 0x37) = 1;
    MEM32(esi + 0x2C) = eax;
    MEM8(esi + 0x4F) = 0x28;
    eax = MEM32(edi + 0xC);
    { uint32_t _s = MEM32(esi + 0x2C);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      eax = eax - _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }

loc_000FD3DB: ;
    edi = esi + 0x158;
    ecx = MEM32(edi);
    { uint32_t _c = ((LO8(ecx)) & 31u);
      eax = (uint32_t)(eax) >> _c;
      if (_c) { _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */ } }
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD3EBu); RECOMP_ABI_CALL(0x000FCDC9u, sub_000FCDC9); /* call 0x000FCDC9 */

loc_000FD3EB: ;
    MEM32(esi + 0x51) = eax;
    ecx = MEM32(edi);
    eax = MEM32(esi + 0x2C);
    { uint32_t _c = ((LO8(ecx)) & 31u);
      eax = (uint32_t)(eax) >> _c;
      if (_c) { _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */ } }
    ecx = esi;
    MEM8(ebp + 0xE) = HI8(eax);
    MEM8(ebp + 0xF) = LO8(eax);
    SET_LO16(eax, MEM16(ebp + 0xE));
    MEM16(esi + 0x56) = LO16(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD40Au); RECOMP_ABI_CALL(0x000FED5Au, sub_000FED5A); /* call 0x000FED5A */

loc_000FD40A: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FD411
 * Original: 0x000FD411 - 0x000FD58C (379 bytes, 110 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FD411(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FD411: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = MEM32(ebp + 8);
    ebx = MEM32(esi + 0x10);
    edx = MEM32(ebx + 0x5C);
    PUSH32(esp, edi);
    edi = MEM32(esi + 0xC);
    edi = edi & 0xF0000000u;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(MEM32(ebp + 0xC)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + 0xC), 0 (32-bit) */
    MEM32(ebp + 8) = edx;
    if (CMP_L(_fas, _fbs)) goto loc_000FD43A; /* jl: less (signed <) */

loc_000FD432: ;
    _fb = (uint32_t)(0x10000000) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edi = edi + 0x10000000;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    goto loc_000FD46F;

loc_000FD43A: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0x20000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0x20000000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD44A; /* je: equal / zero */

loc_000FD442: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0x30000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0x30000000 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD46A; /* jne: not equal / not zero */

loc_000FD44A: ;
    _fa = (uint32_t)(MEM32(ebp + 0xC)) & 0xFFFFFFFFu; _fb = (uint32_t)(0xC000003Eu) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + 0xC), 0xC000003Eu (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD46A; /* jne: not equal / not zero */

loc_000FD453: ;
    ecx = esi + 0x28;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD45Bu); RECOMP_ABI_CALL(0x000FCE9Fu, sub_000FCE9F); /* call 0x000FCE9F */

loc_000FD45B: ;
    { uint32_t _d = MEM32(ebp + 0xC), _r = _d & 0;
      MEM32(ebp + 0xC) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    edx = MEM32(ebp + 8);
    _fb = (uint32_t)(0x10000000) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edi = edi + 0x10000000;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    goto loc_000FD46F;

loc_000FD46A: ;
    edi = 0x50000000;

loc_000FD46F: ;
    eax = MEM32(esi + 0xC);
    ecx = 0xFFFFFFF;
    eax = eax & ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax | edi;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0x20000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0x20000000 (32-bit) */
    MEM32(esi + 0xC) = eax;
    if (CMP_EQ(_fa, _fb)) goto loc_000FD536; /* je: equal / zero */

loc_000FD48A: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0x30000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0x30000000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD51D; /* je: equal / zero */

loc_000FD496: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0x40000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0x40000000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD4E6; /* je: equal / zero */

loc_000FD49E: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0x50000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0x50000000 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD585; /* jne: not equal / not zero */

loc_000FD4AA: ;
    eax = eax & ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    MEM32(esi + 0xC) = eax;
    eax = MEM32(0x1E00FC);
    ecx = MEM32(eax);
    eax = MEM32(eax + 4);
    MEM32(eax) = ecx;
    MEM32(ecx + 4) = eax;
    eax = MEM32(edx + 4);
    MEM32(ebx + 0x14) = eax;
    eax = MEM32(ebp + 0xC);
    SET_LO8(edx, 0); /* xor self */
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    ecx = ebx;
    MEM32(ebx + 0x10) = eax;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AAC); PUSH32(esp, 0x000FD4D4u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD4CEu); } /* indirect call */
    }

loc_000FD4D4: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD4D9u); RECOMP_ABI_CALL(0x000FCE83u, sub_000FCE83); /* call 0x000FCE83 */

loc_000FD4D9: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, MEM32(esi));
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AB0); PUSH32(esp, 0x000FD4E1u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD4DBu); } /* indirect call */
    }

loc_000FD4E1: ;
    goto loc_000FD585;

loc_000FD4E6: ;
    MEM8(esi + 0x4F) = 0x2A;
    MEM8(esi + 0x37) = 6;
    eax = MEM32(esi + 0x168);
    { uint32_t _s = MEM32(esi + 0x18);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      eax = eax - _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    MEM32(esi + 0x38) = eax;
    eax = MEM32(esi + 0x168);
    { uint32_t _s = MEM32(esi + 0x1C);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      eax = eax - _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    MEM32(esi + 0x3C) = eax;
    eax = MEM32(edx + 8);
    MEM32(esi + 0x28) = eax;
    eax = MEM32(esi + 0x168);
    MEM32(esi + 0x2C) = eax;
    eax = MEM32(edx + 0xC);
    { uint32_t _s = MEM32(esi + 0x38);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      eax = eax - _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    goto loc_000FD556;

loc_000FD51D: ;
    eax = MEM32(esi + 0x2C);
    _fb = (uint32_t)(0x1E0104) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x1E0104;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    MEM32(esi + 0x28) = eax;
    eax = MEM32(esi + 0x1C);
    MEM32(esi + 0x2C) = eax;
    eax = MEM32(edx + 0xC);
    { uint32_t _s = MEM32(edx + 4);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      eax = eax + _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    goto loc_000FD556;

loc_000FD536: ;
    MEM8(esi + 0x37) = 1;
    MEM8(esi + 0x4F) = 0x28;
    MEM32(esi + 0x28) = 0x1E0104;
    ecx = MEM32(esi + 0x168);
    { uint32_t _s = MEM32(esi + 0x18);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      ecx = ecx - _s;
      _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    MEM32(esi + 0x2C) = ecx;
    eax = MEM32(edx + 0xC);
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */

loc_000FD556: ;
    edi = esi + 0x158;
    ecx = MEM32(edi);
    { uint32_t _c = ((LO8(ecx)) & 31u);
      eax = (uint32_t)(eax) >> _c;
      if (_c) { _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */ } }
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD566u); RECOMP_ABI_CALL(0x000FCDC9u, sub_000FCDC9); /* call 0x000FCDC9 */

loc_000FD566: ;
    MEM32(esi + 0x51) = eax;
    ecx = MEM32(edi);
    eax = MEM32(esi + 0x2C);
    { uint32_t _c = ((LO8(ecx)) & 31u);
      eax = (uint32_t)(eax) >> _c;
      if (_c) { _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */ } }
    ecx = esi;
    MEM8(ebp + 0xE) = HI8(eax);
    MEM8(ebp + 0xF) = LO8(eax);
    SET_LO16(eax, MEM16(ebp + 0xE));
    MEM16(esi + 0x56) = LO16(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD585u); RECOMP_ABI_CALL(0x000FED5Au, sub_000FED5A); /* call 0x000FED5A */

loc_000FD585: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FD58C
 * Original: 0x000FD58C - 0x000FD5E4 (88 bytes, 33 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FD58C(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FD58C: ;
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    PUSH32(esp, 8);
    POP32(esp, edi);
    PUSH32(esp, edi);
    esi = ecx;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A9C); PUSH32(esp, 0x000FD59Au); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD594u); } /* indirect call */
    }

loc_000FD59A: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD5AC; /* jne: not equal / not zero */

loc_000FD59E: ;
    eax = MEM32(esi + 0x10);
    { uint32_t _d = MEM32(eax + 0x14), _r = _d & 0;
      MEM32(eax + 0x14) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    eax = 0xC000009Au;
    goto loc_000FD5E1;

loc_000FD5AC: ;
    MEM32(esi + 0x28) = eax;
    MEM32(esi + 0x2C) = edi;
    ecx = esi + 0x4F;
    MEM32(esi + 0x30) = 0xFCEF6;
    MEM16(esi + 0x34) = 0xA;
    MEM8(esi + 0x36) = 2;
    MEM8(esi + 0x37) = 1;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    edi = ecx;
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM8(ecx) = 0x25;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD5DCu); RECOMP_ABI_CALL(0x000FED5Au, sub_000FED5A); /* call 0x000FED5A */

loc_000FD5DC: ;
    eax = 0x103;

loc_000FD5E1: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FD5E4
 * Original: 0x000FD5E4 - 0x000FD686 (162 bytes, 53 insns)
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FD5E4(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FD5E4: ;
    edx = MEM32(esp + 8);
    PUSH32(esp, esi);
    esi = MEM32(esp + 8);
    { uint32_t _d = MEM8(esi + 0xF), _r = _d & ((0xF) & 0xFFu);
      MEM8(esi + 0xF) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    ecx = MEM32(esi + 0x10);
    PUSH32(esp, edi);
    eax = 0xC0000000u;
    edi = edx;
    edi = edi & eax;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, eax (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FD61B; /* jne: not equal / not zero */

loc_000FD602: ;
    { uint32_t _d = MEM32(ecx + 0x14), _r = _d & 0;
      MEM32(ecx + 0x14) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM32(ecx + 0x10) = edx;
    SET_LO8(edx, 0); /* xor self */
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AAC); PUSH32(esp, 0x000FD611u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD60Bu); } /* indirect call */
    }

loc_000FD611: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, MEM32(esi));
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AB0); PUSH32(esp, 0x000FD619u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD613u); } /* indirect call */
    }

loc_000FD619: ;
    goto loc_000FD681;

loc_000FD61B: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    edi = esi + 0x4F;
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM16(esi + 0x34) = 8;
    MEM8(esi + 0x36) = 2;
    _fa = (uint32_t)((MEM8(esi + 0xF)) & (8)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0xF), 8 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD63D; /* je: equal / zero */

loc_000FD634: ;
    MEM32(esi + 0x30) = 0xFD411;
    goto loc_000FD644;

loc_000FD63D: ;
    MEM32(esi + 0x30) = 0xFD22B;

loc_000FD644: ;
    { uint32_t _d = MEM8(esi + 0xF), _r = _d | ((0x10) & 0xFFu);
      MEM8(esi + 0xF) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    edi = MEM32(0x1E00FC);
    edx = 0x1E00FC;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, edx (32-bit) */
    eax = ecx + 0x54;
    if (CMP_NE(_fa, _fb)) goto loc_000FD66F; /* jne: not equal / not zero */

loc_000FD65A: ;
    MEM32(eax) = edi;
    MEM32(ecx + 0x58) = edx;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0);
    MEM32(edi + 4) = eax;
    PUSH32(esp, esi);
    MEM32(0x1E00FC) = eax;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(esi + 0x30); PUSH32(esp, 0x000FD66Du); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD66Au); } /* indirect call */
    }

loc_000FD66D: ;
    goto loc_000FD681;

loc_000FD66F: ;
    esi = MEM32(0x1E0100);
    MEM32(eax) = edx;
    MEM32(ecx + 0x58) = esi;
    MEM32(esi) = eax;
    MEM32(0x1E0100) = eax;

loc_000FD681: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FD686
 * Original: 0x000FD686 - 0x000FD756 (208 bytes, 67 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FD686(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FD686: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ebx);
    ebx = MEM32(ebp + 8);
    PUSH32(esp, esi);
    esi = MEM32(ebp + 0xC);
    eax = MEM32(esi + 0x5C);
    eax = MEM32(eax + 0x10);
    _fb = (uint32_t)(0x70000) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 0x70000;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    PUSH32(esp, edi);
    if ((_fa == 0)) goto loc_000FD709; /* je: equal / zero */

loc_000FD69F: ;
    _fb = (uint32_t)(0x14) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 0x14;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_000FD6FD; /* je: equal / zero */

loc_000FD6A4: ;
    _fb = (uint32_t)(0x3FF0) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 0x3FF0;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_000FD6B9; /* je: equal / zero */

loc_000FD6AB: ;
    { uint32_t _d = MEM32(esi + 0x14), _r = _d & 0;
      MEM32(esi + 0x14) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    eax = 0xC0000010u;
    goto loc_000FD73A;

loc_000FD6B9: ;
    edx = MEM32(esi + 0x30);
    PUSH32(esp, 8);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    POP32(esp, ecx);
    edi = edx;
    { uint32_t _c = ecx, _e = edi; uint32_t _v = eax;
    if (!g_df && (uint64_t)_e + (uint64_t)_c * 4u <= 0xFD000000u) {
      { uint32_t *_p = (uint32_t*)XBOX_PTR(_e); uint32_t _i; for (_i = 0; _i < _c; _i++) _p[_i] = _v; }
      edi = _e + _c * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < _c; _i++) MEM32(_e + _i*_st) = _v;
      edi = _e + _c * _st; }
    ecx = 0; } /* rep stosd */
    eax = MEM32(ebx + 0x160);
    { uint32_t _s = MEM32(ebx + 0x164);
      eax = eax | _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */ }
    if ((_fa != 0)) goto loc_000FD6DE; /* jne: not equal / not zero */

loc_000FD6D3: ;
    edx = esi;
    ecx = ebx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD6DCu); RECOMP_ABI_CALL(0x000FD58Cu, sub_000FD58C); /* call 0x000FD58C */

loc_000FD6DC: ;
    goto loc_000FD733;

loc_000FD6DE: ;
    eax = MEM32(ebx + 0x160);
    MEM32(edx + 8) = eax;
    eax = MEM32(ebx + 0x164);
    MEM32(edx + 0xC) = eax;
    MEM8(edx + 0x1A) = 1;
    MEM32(esi + 0x14) = 0x20;
    goto loc_000FD731;

loc_000FD6FD: ;
    ecx = MEM32(ebp + 8);
    edx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD707u); RECOMP_ABI_CALL(0x000FD0DCu, sub_000FD0DC); /* call 0x000FD0DC */

loc_000FD707: ;
    goto loc_000FD74F;

loc_000FD709: ;
    eax = MEM32(ebx + 0x160);
    { uint32_t _s = MEM32(ebx + 0x164);
      eax = eax | _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */ }
    edi = MEM32(esi + 0x30);
    if ((_fa == 0)) { RECOMP_BACK_EDGE(0x000FD718u); goto loc_000FD6D3; } /* je: equal / zero */

loc_000FD71A: ;
    PUSH32(esp, 6);
    esi = ebx + 0x140;
    POP32(esp, ecx);
    { uint64_t _n = (uint64_t)ecx * 4u;
    if (!g_df && esi < 0xFD000000u && edi < 0xFD000000u && (uint64_t)esi + _n <= 0xFD000000u && (uint64_t)edi + _n <= 0xFD000000u) {
      uint8_t *_d = (uint8_t*)XBOX_PTR(edi), *_s = (uint8_t*)XBOX_PTR(esi);
      if ((uint64_t)edi + _n <= esi || (uint64_t)esi + _n <= edi) memcpy(_d, _s, (size_t)_n);
      else { uint32_t _i; for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*4u) = MEM32(esi + _i*4u); }
      esi += ecx * 4u; edi += ecx * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < ecx; _i++) MEM32(edi + _i*_st) = MEM32(esi + _i*_st);
      esi += ecx * _st; edi += ecx * _st; }
    ecx = 0; } /* rep movsd */
    ecx = MEM32(ebp + 0xC);
    MEM32(ecx + 0x14) = 0x18;
    esi = ecx;

loc_000FD731: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */

loc_000FD733: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x103) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x103 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD74F; /* je: equal / zero */

loc_000FD73A: ;
    SET_LO8(edx, 0); /* xor self */
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    ecx = esi;
    MEM32(esi + 0x10) = eax;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AAC); PUSH32(esp, 0x000FD747u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD741u); } /* indirect call */
    }

loc_000FD747: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, MEM32(ebx));
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AB0); PUSH32(esp, 0x000FD74Fu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD749u); } /* indirect call */
    }

loc_000FD74F: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FD756
 * Original: 0x000FD756 - 0x000FD8E6 (400 bytes, 138 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FD756(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    int _cf = 0; /* carry flag */

loc_000FD756: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0xC) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    _cf = (int)((uint32_t)(esp) < (uint32_t)(0xC));
    esp = esp - 0xC;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    { uint32_t _d = MEM32(ebp + -4), _r = _d & 0;
      _cf = 0; /* logical op clears CF */
      MEM32(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, ebx);
    eax = edx;
    PUSH32(esp, esi);
    esi = ecx;
    ecx = MEM32(eax + 0x5C);
    edx = MEM32(ecx + 0xC);
    ebx = MEM32(ecx + 4);
    PUSH32(esp, edi);
    edi = 0xFFF;
    _fa = (uint32_t)((edi) & (edx)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test edi, edx (32-bit) */
    _cf = 0; /* nothing borrows from zero */
    MEM32(ebp + -8) = eax;
    MEM32(ebp + -12) = edx;
    if (CMP_NE(_fa, _fb)) goto loc_000FD7D2; /* jne: not equal / not zero */

loc_000FD77F: ;
    _fa = (uint32_t)((edi) & (ebx)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test edi, ebx (32-bit) */
    _cf = 0; /* nothing borrows from zero */
    if (CMP_NE(_fa, _fb)) goto loc_000FD7D2; /* jne: not equal / not zero */

loc_000FD783: ;
    _cf = 0; /* xor clears CF */
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    edi = ebx;
    _fb = (uint32_t)(edx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    _cf = (int)((((uint64_t)(edi) + (uint64_t)(edx)) >> 32) & 1);
    edi = edi + edx;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    { uint32_t _s = MEM32(ecx + 0x10); uint64_t _t = (uint64_t)(eax) + (uint64_t)(_s) + (uint64_t)_cf; _cf = (int)((_t >> 32) & 1); _fb = (((uint32_t)(eax) ^ (uint32_t)_t) & ((uint32_t)(_s) ^ (uint32_t)_t)) >> 31 & 1u; eax = (uint32_t)_t; }  /* adc */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* adc result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(esi + 0x164)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, MEM32(esi + 0x164) (32-bit) */
    _cf = (int)(_fa < _fb);
    if (CMP_G(_fas, _fbs)) goto loc_000FD7CF; /* jg: greater (signed >) */

loc_000FD794: ;
    if (CMP_L(_fas, _fbs)) goto loc_000FD79E; /* jl: less (signed <) */

loc_000FD796: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(esi + 0x160)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, MEM32(esi + 0x160) (32-bit) */
    _cf = (int)(_fa < _fb);
    if (CMP_A(_fa, _fb)) goto loc_000FD7CF; /* ja: above (unsigned >) */

loc_000FD79E: ;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, 0 (32-bit) */
    _cf = 0; /* nothing borrows from zero */
    if (CMP_NE(_fa, _fb)) goto loc_000FD7AA; /* jne: not equal / not zero */

loc_000FD7A2: ;
    eax = MEM32(ebp + -8);
    { uint32_t _d = MEM32(eax + 0x10), _r = _d & ebx;
      _cf = 0; /* logical op clears CF */
      MEM32(eax + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    goto loc_000FD7DF;

loc_000FD7AA: ;
    _fa = (uint32_t)((MEM8(ecx + 2)) & (0x80)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ecx + 2), 0x80 (8-bit) */
    _cf = 0; /* nothing borrows from zero */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD7BB; /* je: equal / zero */

loc_000FD7B0: ;
    eax = MEM32(ecx + 8);
    MEM32(ebp + -4) = eax;
    eax = MEM32(ebp + -8);
    goto loc_000FD7C7;

loc_000FD7BB: ;
    eax = MEM32(ebp + -8);
    edi = MEM32(eax + 0x30);
    { uint32_t _s = MEM32(ecx + 8);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      _cf = (int)((((uint64_t)(edi) + (uint64_t)(_s)) >> 32) & 1);
      edi = edi + _s;
      _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    MEM32(ebp + -4) = edi;

loc_000FD7C7: ;
    edi = MEM32(ebp + -4);
    MEM32(ecx + 8) = edi;
    goto loc_000FD7D9;

loc_000FD7CF: ;
    eax = MEM32(ebp + -8);

loc_000FD7D2: ;
    MEM32(eax + 0x10) = 0xC000000Du;

loc_000FD7D9: ;
    _fa = (uint32_t)(MEM32(ebp + -4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + -4), 0 (32-bit) */
    _cf = 0; /* nothing borrows from zero */
    if (CMP_NE(_fa, _fb)) goto loc_000FD7FA; /* jne: not equal / not zero */

loc_000FD7DF: ;
    { uint32_t _d = MEM32(eax + 0x14), _r = _d & 0;
      _cf = 0; /* logical op clears CF */
      MEM32(eax + 0x14) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    _cf = 0; /* xor clears CF */
    SET_LO8(edx, 0); /* xor self */
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    ecx = eax;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AAC); PUSH32(esp, 0x000FD7EDu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD7E7u); } /* indirect call */
    }

loc_000FD7ED: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, MEM32(esi));
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AB0); PUSH32(esp, 0x000FD7F5u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD7EFu); } /* indirect call */
    }

loc_000FD7F5: ;
    goto loc_000FD8E1;

loc_000FD7FA: ;
    _cf = 0; /* xor clears CF */
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    edi = esi + 0x4F;
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    _fa = (uint32_t)(MEM8(ecx)) & 0xFFu; _fb = (uint32_t)(3) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ecx), 3 (8-bit) */
    _cf = (int)(_fa < _fb);
    if (CMP_NE(_fa, _fb)) goto loc_000FD893; /* jne: not equal / not zero */

loc_000FD80C: ;
    edi = MEM32(esi + 0x168);
    eax = edx;
    _cf = 0; /* xor clears CF */
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    { uint64_t _dividend = ((uint64_t)edx << 32) | eax; uint32_t _dv = (uint32_t)(edi);
      eax = (uint32_t)(_dividend / _dv);
      edx = (uint32_t)(_dividend % _dv); }
    { uint32_t _d = MEM8(esi + 0xF), _r = _d & ((0xF1) & 0xFFu);
      _cf = 0; /* logical op clears CF */
      MEM8(esi + 0xF) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    ecx = MEM32(esi + 0xC);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    _cf = 0; /* nothing borrows from zero */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD84F; /* je: equal / zero */

loc_000FD823: ;
    eax = edi;
    _fb = (uint32_t)(edx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    _cf = (int)((uint32_t)(eax) < (uint32_t)(edx));
    eax = eax - edx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ebx (32-bit) */
    _cf = (int)(_fa < _fb);
    MEM32(esi + 0x18) = eax;
    if (CMP_BE(_fa, _fb)) goto loc_000FD83E; /* jbe: below or equal (unsigned <=) */

loc_000FD82E: ;
    _cf = 0; /* logical op clears CF */
    ecx = ecx | 0x8000000;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    _fb = (uint32_t)(ebx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    _cf = (int)((uint32_t)(eax) < (uint32_t)(ebx));
    eax = eax - ebx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    MEM32(esi + 0xC) = ecx;
    MEM32(esi + 0x1C) = eax;
    goto loc_000FD866;

loc_000FD83E: ;
    { uint32_t _d = MEM32(ebp + -12), _r = _d + eax;
      _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      _cf = (int)((((uint64_t)(_d) + (uint64_t)(eax)) >> 32) & 1);
      MEM32(ebp + -12) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    { uint32_t _d = MEM32(ebp + -4), _r = _d + eax;
      _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      _cf = (int)((((uint64_t)(_d) + (uint64_t)(eax)) >> 32) & 1);
      MEM32(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    _cf = (int)((uint32_t)(ebx) < (uint32_t)(eax));
    ebx = ebx - eax;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    _cf = 0; /* logical op clears CF */
    ecx = ecx | 0x2000000;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(esi + 0xC) = ecx;

loc_000FD84F: ;
    _cf = 0; /* xor clears CF */
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax = ebx;
    { uint64_t _dividend = ((uint64_t)edx << 32) | eax; uint32_t _dv = (uint32_t)(edi);
      eax = (uint32_t)(_dividend / _dv);
      edx = (uint32_t)(_dividend % _dv); }
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    _cf = 0; /* nothing borrows from zero */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD862; /* je: equal / zero */

loc_000FD859: ;
    _fb = (uint32_t)(edx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    _cf = (int)((uint32_t)(ebx) < (uint32_t)(edx));
    ebx = ebx - edx;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    { uint32_t _d = MEM8(esi + 0xF), _r = _d | ((4) & 0xFFu);
      _cf = 0; /* logical op clears CF */
      MEM8(esi + 0xF) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    MEM32(esi + 0x1C) = edx;

loc_000FD862: ;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, 0 (32-bit) */
    _cf = 0; /* nothing borrows from zero */
    if (CMP_NE(_fa, _fb)) goto loc_000FD870; /* jne: not equal / not zero */

loc_000FD866: ;
    PUSH32(esp, 0);
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD86Eu); RECOMP_ABI_CALL(0x000FD5E4u, sub_000FD5E4); /* call 0x000FD5E4 */

loc_000FD86E: ;
    goto loc_000FD8E1;

loc_000FD870: ;
    _fa = (uint32_t)((MEM8(esi + 0xF)) & (0xE)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0xF), 0xE (8-bit) */
    _cf = 0; /* nothing borrows from zero */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD87F; /* je: equal / zero */

loc_000FD876: ;
    MEM32(esi + 0x30) = 0xFD5E4;
    goto loc_000FD886;

loc_000FD87F: ;
    MEM32(esi + 0x30) = 0xFCE43;

loc_000FD886: ;
    edx = MEM32(ebp + -12);
    MEM8(esi + 0x37) = 2;
    MEM8(esi + 0x4F) = 0x2A;
    goto loc_000FD8A2;

loc_000FD893: ;
    MEM32(esi + 0x30) = 0xFD15D;
    MEM8(esi + 0x37) = 1;
    MEM8(esi + 0x4F) = 0x28;

loc_000FD8A2: ;
    edi = MEM32(esi + 0x158);
    eax = MEM32(ebp + -4);
    ecx = edi;
    { uint32_t _c = ((LO8(ecx)) & 31u);
      if (_c) _cf = (int)(((uint32_t)(edx) >> (((_c) - 1) & 31u)) & 1u);
      edx = (uint32_t)(edx) >> _c;
      if (_c) { _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */ } }
    MEM32(esi + 0x28) = eax;
    MEM32(esi + 0x2C) = ebx;
    MEM16(esi + 0x34) = 8;
    PUSH32(esp, edx);
    MEM8(esi + 0x36) = 2;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD8C5u); RECOMP_ABI_CALL(0x000FCDC9u, sub_000FCDC9); /* call 0x000FCDC9 */

loc_000FD8C5: ;
    ecx = edi;
    { uint32_t _c = ((LO8(ecx)) & 31u);
      if (_c) _cf = (int)(((uint32_t)(ebx) >> (((_c) - 1) & 31u)) & 1u);
      ebx = (uint32_t)(ebx) >> _c;
      if (_c) { _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */ } }
    MEM32(esi + 0x51) = eax;
    ecx = esi;
    MEM8(ebp + -2) = HI8(ebx);
    MEM8(ebp + -1) = LO8(ebx);
    SET_LO16(eax, MEM16(ebp + -2));
    MEM16(esi + 0x56) = LO16(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD8E1u); RECOMP_ABI_CALL(0x000FED5Au, sub_000FED5A); /* call 0x000FED5A */

loc_000FD8E1: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FD8E6
 * Original: 0x000FD8E6 - 0x000FD957 (113 bytes, 45 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FD8E6(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FD8E6: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ebx);
    ebx = MEM32(ebp + 8);
    eax = MEM32(ebx + 0x18);
    PUSH32(esp, esi);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, edi);
    edi = MEM32(ebp + 0xC);
    esi = MEM32(edi + 0x5C);
    MEM32(ebp + 8) = eax;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AB8); PUSH32(esp, 0x000FD901u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD8FBu); } /* indirect call */
    }

loc_000FD901: ;
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FD91F; /* je: equal / zero */

loc_000FD905: ;
    SET_LO8(edx, 0); /* xor self */
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    ecx = edi;
    MEM32(edi + 0x10) = 0xC0000240u;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AAC); PUSH32(esp, 0x000FD916u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD910u); } /* indirect call */
    }

loc_000FD916: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AB0); PUSH32(esp, 0x000FD91Du); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD917u); } /* indirect call */
    }

loc_000FD91D: ;
    goto loc_000FD950;

loc_000FD91F: ;
    MEM32(esi + 0x14) = ebx;
    ebx = MEM32(ebp + 8);
    MEM32(ebx + 0x10) = edi;
    eax = ZX8(MEM8(esi));
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa == 0)) goto loc_000FD947; /* je: equal / zero */

loc_000FD92F: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa == 0)) goto loc_000FD940; /* je: equal / zero */

loc_000FD932: ;
    _fb = (uint32_t)(7) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 7;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa != 0)) goto loc_000FD950; /* jne: not equal / not zero */

loc_000FD937: ;
    PUSH32(esp, edi);
    PUSH32(esp, ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD93Eu); RECOMP_ABI_CALL(0x000FD686u, sub_000FD686); /* call 0x000FD686 */

loc_000FD93E: ;
    goto loc_000FD950;

loc_000FD940: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, edi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101AB4); PUSH32(esp, 0x000FD947u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD941u); } /* indirect call */
    }

loc_000FD947: ;
    edx = edi;
    ecx = ebx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD950u); RECOMP_ABI_CALL(0x000FD756u, sub_000FD756); /* call 0x000FD756 */

loc_000FD950: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FD957
 * Original: 0x000FD957 - 0x000FD969 (18 bytes, 6 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FD957(void)
{
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FD957: ;
    eax = ecx;
    { uint32_t _d = MEM8(eax), _r = _d | ((0xFF) & 0xFFu);
      MEM8(eax) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    MEM8(eax + 1) = 0x80;
    MEM8(eax + 2) = 0x80;
    MEM8(eax + 3) = 0x80;
    esp += 4; return; /* ret */

}

/**
 * sub_000FD969
 * Original: 0x000FD969 - 0x000FD99B (50 bytes, 17 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FD969(void)
{
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FD969: ;
    eax = MEM32(esp + 4);
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = ecx;
    ecx = MEM32(esi + 0xE0);
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    eax = (uint32_t)(((int32_t)(int32_t)(eax)) >> ((5) & 31u));
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sar result */
    edx = ZX8(LO8(eax));
    edx = (uint32_t)(edx) << ((5) & 31u);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    { uint32_t _d = MEM8(edx + ecx), _r = _d | ((0xFF) & 0xFFu);
      MEM8(edx + ecx) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    SET_LO8(ebx, MEM8(esi + 0x79));
    ecx = MEM32(esi + 0xE0);
    MEM8(edx + ecx + 1) = LO8(ebx);
    MEM8(esi + 0x79) = LO8(eax);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp += 8; return; /* ret 4 */

}

/**
 * sub_000FD99B
 * Original: 0x000FD99B - 0x000FDA62 (199 bytes, 58 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FD99B(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    int _cf = 0; /* carry flag */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FD99B: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = ecx;
    ecx = 0x1E31B0;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD9AAu); RECOMP_ABI_CALL(0x000FCCE7u, sub_000FCCE7); /* call 0x000FCCE7 */

loc_000FD9AA: ;
    esi = eax;
    _cf = 0; /* xor clears CF */
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, ebx (32-bit) */
    _cf = (int)(_fa < _fb);
    if (CMP_EQ(_fa, _fb)) goto loc_000FDA5C; /* je: equal / zero */

loc_000FD9B6: ;
    SET_LO8(eax, MEM8(esp + 0x10));
    MEM8(esi) = 0xFE;
    MEM8(esi + 4) = LO8(eax);
    MEM32(esi + 0x10) = ebx;
    eax = MEM32(edi + 0xC);
    PUSH32(esp, esi);
    ecx = edi;
    MEM32(esi + 0xC) = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FD9D1u); RECOMP_ABI_CALL(0x000FCA08u, sub_000FCA08); /* call 0x000FCA08 */

loc_000FD9D1: ;
    _fa = (uint32_t)(MEM8(0x1E31B0)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B0), LO8(ebx) (8-bit) */
    _cf = (int)(_fa < _fb);
    SET_LO8(eax, MEM8(esp + 0x14));
    if (CMP_EQ(_fa, _fb)) goto loc_000FDA17; /* je: equal / zero */

loc_000FD9DD: ;
    MEM8(esi + 5) = LO8(eax);
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E0); PUSH32(esp, 0x000FD9E6u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FD9E0u); } /* indirect call */
    }

loc_000FD9E6: ;
    MEM32(esi + 0x18) = eax;
    { uint32_t _d = MEM32(esi + 0x18), _r = _d + 0x186A0;
      _fb = (uint32_t)(0x186A0) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      _cf = (int)((((uint64_t)(_d) + (uint64_t)(0x186A0)) >> 32) & 1);
      MEM32(esi + 0x18) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    MEM32(esi + 0x1C) = edx;
    MEM32(esi + 0x10) = ebx;
    { uint32_t _d = MEM32(esi + 0x1C); uint64_t _t = (uint64_t)(_d) + (uint64_t)(ebx) + (uint64_t)_cf; _cf = (int)((_t >> 32) & 1); _fb = (((uint32_t)(_d) ^ (uint32_t)_t) & ((uint32_t)(ebx) ^ (uint32_t)_t)) >> 31 & 1u; MEM32(esi + 0x1C) = (uint32_t)_t; _fa = (uint32_t)((uint32_t)_t) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* adc result */ }  /* adc */
    eax = MEM32(0x1E322C);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ebx (32-bit) */
    _cf = (int)(_fa < _fb);
    if (CMP_NE(_fa, _fb)) goto loc_000FDA0D; /* jne: not equal / not zero */

loc_000FDA02: ;
    MEM32(0x1E322C) = esi;
    goto loc_000FDA5C;

loc_000FDA0A: ;
    eax = MEM32(eax + 0x10);

loc_000FDA0D: ;
    _fa = (uint32_t)(MEM32(eax + 0x10)) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax + 0x10), ebx (32-bit) */
    _cf = (int)(_fa < _fb);
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FDA10u); goto loc_000FDA0A; } /* jne: not equal / not zero */

loc_000FDA12: ;
    MEM32(eax + 0x10) = esi;
    goto loc_000FDA5C;

loc_000FDA17: ;
    MEM8(esi) = 0xFD;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E31E4);
    MEM8(0x1E31B2) = LO8(eax);
    _cf = 0; /* logical op clears CF */
    ecx = ecx | 0xFFFFFFFFu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    PUSH32(esp, ecx);
    eax = 0xFFF0BDC0u;
    PUSH32(esp, eax);
    MEM8(0x1E31B0) = 1;
    MEM8(0x1E31B1) = LO8(ebx);
    MEM32(0x1E3230) = esi;
    MEM8(0x1E31B3) = 0x80;
    MEM8(esi + 5) = LO8(ebx);
    PUSH32(esp, 0x1E3200);
    MEM8(0x1E3228) = LO8(ebx);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019D8); PUSH32(esp, 0x000FDA5Cu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FDA56u); } /* indirect call */
    }

loc_000FDA5C: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FDA62
 * Original: 0x000FDA62 - 0x000FDA84 (34 bytes, 9 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDA62(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDA62: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E31E4);
    ecx = ecx | 0xFFFFFFFFu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    PUSH32(esp, ecx);
    eax = 0xFD050F80u;
    PUSH32(esp, eax);
    PUSH32(esp, 0x1E3200);
    MEM8(0x1E3228) = 1;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019D8); PUSH32(esp, 0x000FDA83u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FDA7Du); } /* indirect call */
    }

loc_000FDA83: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FDA84
 * Original: 0x000FDA84 - 0x000FDAD5 (81 bytes, 20 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDA84(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDA84: ;
    _fa = (uint32_t)(MEM32(esp + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esp + 4), 0 (32-bit) */
    MEM8(0x1E31B3) = 0x81;
    if (CMP_GE(_fas, _fbs)) goto loc_000FDA9F; /* jge: greater or equal (signed >=) */

loc_000FDA92: ;
    PUSH32(esp, MEM32(esp + 8));
    PUSH32(esp, 0);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDA9Du); RECOMP_ABI_CALL(0x000FDECDu, sub_000FDECD); /* call 0x000FDECD */

loc_000FDA9D: ;
    goto loc_000FDAD2;

loc_000FDA9F: ;
    _fa = (uint32_t)(MEM32(esp + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0x1000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esp + 4), 0x1000000 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FDAB1; /* jne: not equal / not zero */

loc_000FDAA9: ;
    eax = MEM32(esp + 8);
    { uint32_t _d = MEM8(eax + 4), _r = _d | ((0x80) & 0xFFu);
      MEM8(eax + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }

loc_000FDAB1: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E31E4);
    ecx = ecx | 0xFFFFFFFFu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    PUSH32(esp, ecx);
    eax = 0xFFFE7960u;
    PUSH32(esp, eax);
    PUSH32(esp, 0x1E3200);
    MEM8(0x1E3228) = 2;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019D8); PUSH32(esp, 0x000FDAD2u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FDACCu); } /* indirect call */
    }

loc_000FDAD2: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FDAD5
 * Original: 0x000FDAD5 - 0x000FDB00 (43 bytes, 10 insns)
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDAD5(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDAD5: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E31E4);
    ecx = ecx | 0xFFFFFFFFu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    PUSH32(esp, ecx);
    eax = 0xFFFFB1E0u;
    PUSH32(esp, eax);
    PUSH32(esp, 0x1E3200);
    MEM8(0x1E31B3) = 0x84;
    MEM8(0x1E3228) = 3;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019D8); PUSH32(esp, 0x000FDAFDu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FDAF7u); } /* indirect call */
    }

loc_000FDAFD: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FDB00
 * Original: 0x000FDB00 - 0x000FDB31 (49 bytes, 25 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDB00(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FDB00: ;
    PUSH32(esp, ebx);
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(ebx, 0); /* xor self */
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    edx++;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    PUSH32(esp, esi);
    SET_LO8(eax, LO8(edx));

loc_000FDB09: ;
    esi = ZX8(LO8(ebx));
    _fa = (uint32_t)((MEM32(ecx + esi * 4 + 8)) & (edx)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test MEM32(ecx + esi * 4 + 8), edx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDB23; /* je: equal / zero */

loc_000FDB12: ;
    edx = (uint32_t)(edx) << ((1) & 31u);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    if ((_fa != 0)) goto loc_000FDB1B; /* jne: not equal / not zero */

loc_000FDB16: ;
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(ebx, LO8(ebx) + 1);
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    edx++;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */

loc_000FDB1B: ;
    SET_LO8(eax, LO8(eax) + 1);
    _fa = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0x80) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0x80 (8-bit) */
    if (CMP_B(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FDB1Fu); goto loc_000FDB09; } /* jb: below (unsigned <) */

loc_000FDB21: ;
    goto loc_000FDB2C;

loc_000FDB23: ;
    esi = ZX8(LO8(ebx));
    ecx = ecx + esi * 4 + 8;
    { uint32_t _d = MEM32(ecx), _r = _d | edx;
      MEM32(ecx) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */ }

loc_000FDB2C: ;
    POP32(esp, esi);
    SET_LO8(eax, LO8(eax) & ((0x7F) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    POP32(esp, ebx);
    esp += 4; return; /* ret */

}

/**
 * sub_000FDB31
 * Original: 0x000FDB31 - 0x000FDB65 (52 bytes, 26 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDB31(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FDB31: ;
    PUSH32(esp, ebx);
    SET_LO8(ebx, 0); /* xor self */
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    SET_LO8(edx, LO8(edx) - 1);
    _fa = (uint32_t)(LO8(edx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fb = (uint32_t)(0x1F) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(edx), 0x1F (8-bit) */
    PUSH32(esp, esi);
    if (CMP_BE(_fa, _fb)) goto loc_000FDB50; /* jbe: below or equal (unsigned <=) */

loc_000FDB3C: ;
    SET_LO8(eax, LO8(edx));
    _fb = (uint32_t)(0x20) & 0xFFu; _fbs = (int32_t)(int8_t)(_fb); /* sub source, before the write */
    SET_LO8(eax, LO8(eax) - ((0x20) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* sub result */
    SET_LO8(eax, (uint32_t)(LO8(eax)) >> ((5) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    SET_LO8(eax, LO8(eax) + 1);
    _fa = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    eax = ZX8(LO8(eax));
    SET_LO8(ebx, LO8(eax));

loc_000FDB4A: ;
    _fb = (uint32_t)(0xE0) & 0xFFu; _fbs = (int32_t)(int8_t)(_fb); /* add source, before the write */
    SET_LO8(edx, LO8(edx) + ((0xE0) & 0xFFu));
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* add result */
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa != 0)) { RECOMP_BACK_EDGE(0x000FDB4Eu); goto loc_000FDB4A; } /* jne: not equal / not zero */

loc_000FDB50: ;
    eax = ZX8(LO8(ebx));
    esi = 0; /* xor self */
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax = ecx + eax * 4 + 8;
    esi++;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    SET_LO8(ecx, LO8(edx));
    { uint32_t _c = ((LO8(ecx)) & 31u);
      esi = (uint32_t)(esi) << _c;
      if (_c) { _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */ } }
    esi = ~esi;
    { uint32_t _d = MEM32(eax), _r = _d & esi;
      MEM32(eax) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    POP32(esp, esi);
    POP32(esp, ebx);
    esp += 4; return; /* ret */

}

/**
 * sub_000FDB65
 * Original: 0x000FDB65 - 0x000FDB7A (21 bytes, 6 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDB65(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDB65: ;
    eax = MEM32(esp + 4);
    ecx = MEM32(eax + -20);
    PUSH32(esp, 5);
    PUSH32(esp, MEM32(esp + 0xC));
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDB77u); RECOMP_ABI_CALL(0x000FD99Bu, sub_000FD99B); /* call 0x000FD99B */

loc_000FDB77: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FDB7A
 * Original: 0x000FDB7A - 0x000FDBDC (98 bytes, 39 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDB7A(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDB7A: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = MEM32(0x1E3230);
    PUSH32(esp, edi);
    edi = MEM32(esi + 0xC);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edi = edi + 0x18;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(MEM8(0x1E31B1)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B1), LO8(ebx) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDB9C; /* je: equal / zero */

loc_000FDB93: ;
    PUSH32(esp, esi);
    PUSH32(esp, ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDB9Au); RECOMP_ABI_CALL(0x000FDECDu, sub_000FDECD); /* call 0x000FDECD */

loc_000FDB9A: ;
    goto loc_000FDBD8;

loc_000FDB9C: ;
    ecx = esi;
    MEM8(0x1E31B3) = LO8(ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDBA9u); RECOMP_ABI_CALL(0x000FC714u, sub_000FC714); /* call 0x000FC714 */

loc_000FDBA9: ;
    _fa = (uint32_t)(MEM8(eax)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax), LO8(ebx) (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FDBC4; /* jne: not equal / not zero */

loc_000FDBAD: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(eax, MEM8(esi + 4));
    PUSH32(esp, esi);
    PUSH32(esp, 0xFDA84);
    eax = eax & 0x7F;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    PUSH32(esp, eax);
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDBC2u); RECOMP_ABI_CALL(0x000FFFC4u, sub_000FFFC4); /* call 0x000FFFC4 */

loc_000FDBC2: ;
    goto loc_000FDBD8;

loc_000FDBC4: ;
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(ecx, MEM8(esi + 4));
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    ecx = ecx & 0xFFFFFF7Fu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    PUSH32(esp, ecx);
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDBD8u); RECOMP_ABI_CALL(0x000FF656u, sub_000FF656); /* call 0x000FF656 */

loc_000FDBD8: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FDBDC
 * Original: 0x000FDBDC - 0x000FDBE1 (5 bytes, 1 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDBDC(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDBDC: ;
    g_seh_ebp = ebp; sub_000FDA84(); return; /* tail jmp 0x000FDA84 */

}

/**
 * sub_000FDBE1
 * Original: 0x000FDBE1 - 0x000FDC57 (118 bytes, 47 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDBE1(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDBE1: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = ecx;
    SET_LO8(eax, MEM8(esi + 7));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0xFF) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0xFF (8-bit) */
    PUSH32(esp, edi);
    if (CMP_EQ(_fa, _fb)) goto loc_000FDC08; /* je: equal / zero */

loc_000FDBED: ;
    ecx = MEM32(esi + 0x10);
    ecx = MEM32(ecx + 0x14);
    eax = ZX8(LO8(eax));
    eax = MEM32(ecx + eax * 4);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDC08; /* je: equal / zero */

loc_000FDBFD: ;
    PUSH32(esp, 0);
    PUSH32(esp, MEM32(esi + 0x14));
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDC08u); RECOMP_ABI_CALL(0x000FB6D6u, sub_000FB6D6); /* call 0x000FB6D6 */

loc_000FDC08: ;
    _fa = (uint32_t)(MEM8(esi)) & 0xFFu; _fb = (uint32_t)(5) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(esi), 5 (8-bit) */
    ebx = 0x1E31B0;
    if (CMP_NE(_fa, _fb)) goto loc_000FDC3C; /* jne: not equal / not zero */

loc_000FDC12: ;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDC19u); RECOMP_ABI_CALL(0x000FC714u, sub_000FC714); /* call 0x000FC714 */

loc_000FDC19: ;
    edi = eax;
    PUSH32(esp, esi);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDC23u); RECOMP_ABI_CALL(0x000FCA50u, sub_000FCA50); /* call 0x000FCA50 */

loc_000FDC23: ;
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FDC4B; /* jne: not equal / not zero */

loc_000FDC27: ;
    SET_LO8(edx, MEM8(edi + 5));
    ecx = MEM32(edi + 0xC);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDC32u); RECOMP_ABI_CALL(0x000FDB31u, sub_000FDB31); /* call 0x000FDB31 */

loc_000FDC32: ;
    PUSH32(esp, edi);
    ecx = ebx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDC3Au); RECOMP_ABI_CALL(0x000FD969u, sub_000FD969); /* call 0x000FD969 */

loc_000FDC3A: ;
    goto loc_000FDC4B;

loc_000FDC3C: ;
    SET_LO8(edx, MEM8(esi + 5));
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(edx), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDC4B; /* je: equal / zero */

loc_000FDC43: ;
    ecx = MEM32(esi + 0xC);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDC4Bu); RECOMP_ABI_CALL(0x000FDB31u, sub_000FDB31); /* call 0x000FDB31 */

loc_000FDC4B: ;
    PUSH32(esp, esi);
    ecx = ebx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDC53u); RECOMP_ABI_CALL(0x000FD969u, sub_000FD969); /* call 0x000FD969 */

loc_000FDC53: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FDC57
 * Original: 0x000FDC57 - 0x000FDCA9 (82 bytes, 34 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDC57(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDC57: ;
    ecx = MEM32(esp + 4);
    _fa = (uint32_t)(MEM8(ecx)) & 0xFFu; _fb = (uint32_t)(4) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ecx), 4 (8-bit) */
    PUSH32(esp, esi);
    if (CMP_NE(_fa, _fb)) goto loc_000FDC93; /* jne: not equal / not zero */

loc_000FDC61: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDC66u); RECOMP_ABI_CALL(0x000FC72Bu, sub_000FC72B); /* call 0x000FC72B */

loc_000FDC66: ;
    esi = eax;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDCA5; /* je: equal / zero */

loc_000FDC6C: ;
    PUSH32(esp, edi);

loc_000FDC6D: ;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDC74u); RECOMP_ABI_CALL(0x000FC742u, sub_000FC742); /* call 0x000FC742 */

loc_000FDC74: ;
    edi = eax;
    eax = MEM32(esi + 0x10);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDC83; /* je: equal / zero */

loc_000FDC7D: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(eax + 0xC); PUSH32(esp, 0x000FDC81u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FDC7Eu); } /* indirect call */
    }

loc_000FDC81: ;
    goto loc_000FDC8A;

loc_000FDC83: ;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDC8Au); RECOMP_ABI_CALL(0x000FDBE1u, sub_000FDBE1); /* call 0x000FDBE1 */

loc_000FDC8A: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0 (32-bit) */
    esi = edi;
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FDC8Eu); goto loc_000FDC6D; } /* jne: not equal / not zero */

loc_000FDC90: ;
    POP32(esp, edi);
    goto loc_000FDCA5;

loc_000FDC93: ;
    eax = MEM32(ecx + 0x10);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDCA0; /* je: equal / zero */

loc_000FDC9A: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, ecx);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(eax + 0xC); PUSH32(esp, 0x000FDC9Eu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FDC9Bu); } /* indirect call */
    }

loc_000FDC9E: ;
    goto loc_000FDCA5;

loc_000FDCA0: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDCA5u); RECOMP_ABI_CALL(0x000FDBE1u, sub_000FDBE1); /* call 0x000FDBE1 */

loc_000FDCA5: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FDCA9
 * Original: 0x000FDCA9 - 0x000FDD4A (161 bytes, 41 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDCA9(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDCA9: ;
    PUSH32(esp, ebx);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM8(0x1E31B1)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B1), LO8(ebx) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDCBD; /* je: equal / zero */

loc_000FDCB4: ;
    PUSH32(esp, MEM32(esp + 0xC));
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDCBDu); RECOMP_ABI_CALL(0x000FDC57u, sub_000FDC57); /* call 0x000FDC57 */

loc_000FDCBD: ;
    eax = MEM32(0x1E322C);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ebx (32-bit) */
    MEM8(0x1E31B1) = LO8(ebx);
    if (CMP_NE(_fa, _fb)) goto loc_000FDCDA; /* jne: not equal / not zero */

loc_000FDCCC: ;
    MEM32(0x1E3230) = ebx;
    MEM8(0x1E31B0) = LO8(ebx);
    goto loc_000FDD46;

loc_000FDCDA: ;
    MEM32(0x1E3230) = eax;
    ecx = MEM32(eax + 0x10);
    MEM32(0x1E322C) = ecx;
    SET_LO8(ecx, MEM8(eax + 5));
    MEM8(0x1E31B2) = LO8(ecx);
    MEM8(0x1E31B3) = 0x80;
    MEM8(eax) = 0xFD;
    eax = MEM32(0x1E3230);
    MEM32(eax + 0x10) = ebx;
    eax = MEM32(0x1E3230);
    MEM8(eax + 5) = LO8(ebx);
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E0); PUSH32(esp, 0x000FDD11u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FDD0Bu); } /* indirect call */
    }

loc_000FDD11: ;
    ecx = MEM32(0x1E3230);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(ecx + 0x1C)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, MEM32(ecx + 0x1C) (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FDD2A; /* jl: less (signed <) */

loc_000FDD1C: ;
    if (CMP_G(_fas, _fbs)) goto loc_000FDD23; /* jg: greater (signed >) */

loc_000FDD1E: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(ecx + 0x18)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, MEM32(ecx + 0x18) (32-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_000FDD2A; /* jbe: below or equal (unsigned <=) */

loc_000FDD23: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDD28u); RECOMP_ABI_CALL(0x000FDB7Au, sub_000FDB7A); /* call 0x000FDB7A */

loc_000FDD28: ;
    goto loc_000FDD46;

loc_000FDD2A: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E31E4);
    MEM8(0x1E3228) = LO8(ebx);
    PUSH32(esp, MEM32(ecx + 0x1C));
    PUSH32(esp, MEM32(ecx + 0x18));
    PUSH32(esp, 0x1E3200);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019D8); PUSH32(esp, 0x000FDD46u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FDD40u); } /* indirect call */
    }

loc_000FDD46: ;
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FDD4A
 * Original: 0x000FDD4A - 0x000FDDC1 (119 bytes, 40 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDD4A(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDD4A: ;
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    PUSH32(esp, MEM32(esp + 0xC));
    edi = ecx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDD57u); RECOMP_ABI_CALL(0x000FC9D7u, sub_000FC9D7); /* call 0x000FC9D7 */

loc_000FDD57: ;
    esi = eax;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDDBC; /* je: equal / zero */

loc_000FDD5D: ;
    PUSH32(esp, esi);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDD65u); RECOMP_ABI_CALL(0x000FCA50u, sub_000FCA50); /* call 0x000FCA50 */

loc_000FDD65: ;
    _fa = (uint32_t)(MEM8(esi)) & 0xFFu; _fb = (uint32_t)(0xFE) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(esi), 0xFE (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FDD9C; /* jne: not equal / not zero */

loc_000FDD6A: ;
    eax = MEM32(0x1E322C);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, esi (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FDD80; /* jne: not equal / not zero */

loc_000FDD73: ;
    eax = MEM32(esi + 0x10);
    MEM32(0x1E322C) = eax;
    goto loc_000FDD8B;

loc_000FDD7D: ;
    eax = MEM32(eax + 0x10);

loc_000FDD80: ;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(eax + 0x10)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, MEM32(eax + 0x10) (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FDD83u); goto loc_000FDD7D; } /* jne: not equal / not zero */

loc_000FDD85: ;
    ecx = MEM32(esi + 0x10);
    MEM32(eax + 0x10) = ecx;

loc_000FDD8B: ;
    { uint32_t _d = MEM32(esi + 0x10), _r = _d & 0;
      MEM32(esi + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, esi);
    ecx = 0x1E31B0;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDD9Au); RECOMP_ABI_CALL(0x000FD969u, sub_000FD969); /* call 0x000FD969 */

loc_000FDD9A: ;
    goto loc_000FDDBC;

loc_000FDD9C: ;
    _fa = (uint32_t)(MEM8(0x1E31B0)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B0), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDDB6; /* je: equal / zero */

loc_000FDDA5: ;
    _fa = (uint32_t)(MEM32(0x1E3230)) & 0xFFFFFFFFu; _fb = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(0x1E3230), esi (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FDDB6; /* jne: not equal / not zero */

loc_000FDDAD: ;
    MEM8(0x1E31B1) = 1;
    goto loc_000FDDBC;

loc_000FDDB6: ;
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDDBCu); RECOMP_ABI_CALL(0x000FDC57u, sub_000FDC57); /* call 0x000FDC57 */

loc_000FDDBC: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FDDC1
 * Original: 0x000FDDC1 - 0x000FDE06 (69 bytes, 30 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FDDC1(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FDDC1: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    _fa = (uint32_t)(MEM8(ecx)) & 0xFFu; _fb = (uint32_t)(5) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ecx), 5 (8-bit) */
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    if (CMP_NE(_fa, _fb)) goto loc_000FDDD5; /* jne: not equal / not zero */

loc_000FDDCC: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDDD1u); RECOMP_ABI_CALL(0x000FC714u, sub_000FC714); /* call 0x000FC714 */

loc_000FDDD1: ;
    esi = eax;
    goto loc_000FDDD7;

loc_000FDDD5: ;
    esi = ecx;

loc_000FDDD7: ;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDDDEu); RECOMP_ABI_CALL(0x000FC714u, sub_000FC714); /* call 0x000FC714 */

loc_000FDDDE: ;
    edi = eax;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDE02; /* je: equal / zero */

loc_000FDDE4: ;
    SET_LO8(eax, MEM8(esi + 4));
    SET_LO8(eax, LO8(eax) & ((0x7F) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    MEM8(ebp + -4) = LO8(eax);
    PUSH32(esp, MEM32(ebp + -4));
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDDF6u); RECOMP_ABI_CALL(0x000FDD4Au, sub_000FDD4A); /* call 0x000FDD4A */

loc_000FDDF6: ;
    PUSH32(esp, 5);
    PUSH32(esp, MEM32(ebp + -4));
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDE02u); RECOMP_ABI_CALL(0x000FD99Bu, sub_000FD99B); /* call 0x000FD99B */

loc_000FDE02: ;
    POP32(esp, edi);
    POP32(esp, esi);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FDE06
 * Original: 0x000FDE06 - 0x000FDE87 (129 bytes, 49 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FDE06(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FDE06: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    SET_LO8(ebx, 0); /* xor self */
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    { uint32_t _d = MEM8(ebp + -4), _r = _d & LO8(ebx);
      MEM8(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    PUSH32(esp, edi);
    edi = 0; /* xor self */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM8(0x1E31B1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B1), 0 (8-bit) */
    esi = ecx;
    MEM8(0x1E31B3) = 0xA;
    if (CMP_NE(_fa, _fb)) goto loc_000FDE48; /* jne: not equal / not zero */

loc_000FDE26: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDE2Bu); RECOMP_ABI_CALL(0x000FC714u, sub_000FC714); /* call 0x000FC714 */

loc_000FDE2B: ;
    edi = eax;
    PUSH32(esp, esi);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDE35u); RECOMP_ABI_CALL(0x000FCA50u, sub_000FCA50); /* call 0x000FCA50 */

loc_000FDE35: ;
    SET_LO8(eax, MEM8(0x1E31B2));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDE48; /* je: equal / zero */

loc_000FDE3E: ;
    SET_LO8(ebx, LO8(eax));
    SET_LO8(eax, MEM8(esi + 4));
    SET_LO8(eax, LO8(eax) & ((0x7F) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    MEM8(ebp + -4) = LO8(eax);

loc_000FDE48: ;
    SET_LO8(edx, MEM8(esi + 5));
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(edx), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDE57; /* je: equal / zero */

loc_000FDE4F: ;
    ecx = MEM32(esi + 0xC);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDE57u); RECOMP_ABI_CALL(0x000FDB31u, sub_000FDB31); /* call 0x000FDB31 */

loc_000FDE57: ;
    PUSH32(esp, esi);
    ecx = 0x1E31B0;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDE62u); RECOMP_ABI_CALL(0x000FD969u, sub_000FD969); /* call 0x000FD969 */

loc_000FDE62: ;
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDE73; /* je: equal / zero */

loc_000FDE66: ;
    SET_LO8(ebx, LO8(ebx) - 1);
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */
    ecx = edi;
    PUSH32(esp, ebx);
    PUSH32(esp, MEM32(ebp + -4));
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDE73u); RECOMP_ABI_CALL(0x000FD99Bu, sub_000FD99B); /* call 0x000FD99B */

loc_000FDE73: ;
    { uint32_t _d = MEM8(0x1E31B1), _r = _d & ((0) & 0xFFu);
      MEM8(0x1E31B1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    PUSH32(esp, esi);
    PUSH32(esp, 0);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDE82u); RECOMP_ABI_CALL(0x000FDCA9u, sub_000FDCA9); /* call 0x000FDCA9 */

loc_000FDE82: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FDE87
 * Original: 0x000FDE87 - 0x000FDE9A (19 bytes, 5 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDE87(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDE87: ;
    eax = MEM32(esp + 4);
    PUSH32(esp, MEM32(esp + 8));
    ecx = MEM32(eax + -20);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDE97u); RECOMP_ABI_CALL(0x000FDD4Au, sub_000FDD4A); /* call 0x000FDD4A */

loc_000FDE97: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FDE9A
 * Original: 0x000FDE9A - 0x000FDECD (51 bytes, 13 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDE9A(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDE9A: ;
    ecx = MEM32(esp + 8);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(esp + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esp + 4), eax (32-bit) */
    MEM8(0x1E31B3) = 9;
    if (CMP_GE(_fas, _fbs)) goto loc_000FDEB8; /* jge: greater or equal (signed >=) */

loc_000FDEAD: ;
    _fa = (uint32_t)(MEM8(0x1E31B1)) & 0xFFu; _fb = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B1), LO8(eax) (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FDEC0; /* jne: not equal / not zero */

loc_000FDEB5: ;
    MEM8(ecx + 5) = LO8(eax);

loc_000FDEB8: ;
    _fa = (uint32_t)(MEM8(0x1E31B1)) & 0xFFu; _fb = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B1), LO8(eax) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDEC5; /* je: equal / zero */

loc_000FDEC0: ;
    MEM8(0x1E31B2) = LO8(eax);

loc_000FDEC5: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDECAu); RECOMP_ABI_CALL(0x000FDE06u, sub_000FDE06); /* call 0x000FDE06 */

loc_000FDECA: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FDECD
 * Original: 0x000FDECD - 0x000FDF3A (109 bytes, 36 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDECD(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDECD: ;
    _fa = (uint32_t)(MEM8(0x1E31B1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B1), 0 (8-bit) */
    PUSH32(esp, esi);
    MEM8(0x1E31B3) = 8;
    if (CMP_NE(_fa, _fb)) goto loc_000FDF26; /* jne: not equal / not zero */

loc_000FDEDE: ;
    esi = MEM32(esp + 0xC);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDEE9u); RECOMP_ABI_CALL(0x000FC714u, sub_000FC714); /* call 0x000FC714 */

loc_000FDEE9: ;
    _fa = (uint32_t)(MEM8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax), 0 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FDF0F; /* jne: not equal / not zero */

loc_000FDEEE: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(eax, MEM8(esi + 4));
    eax = eax & 0x7F;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    PUSH32(esp, eax);
    eax = MEM32(esi + 0xC);
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x18;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDF03u); RECOMP_ABI_CALL(0x00100011u, sub_00100011); /* call 0x00100011 */

loc_000FDF03: ;
    PUSH32(esp, esi);
    PUSH32(esp, 0);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDF0Du); RECOMP_ABI_CALL(0x000FDE9Au, sub_000FDE9A); /* call 0x000FDE9A */

loc_000FDF0D: ;
    goto loc_000FDF36;

loc_000FDF0F: ;
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(ecx, MEM8(esi + 4));
    PUSH32(esp, 1);
    PUSH32(esp, esi);
    ecx = ecx & 0xFFFFFF7Fu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    PUSH32(esp, ecx);
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDF24u); RECOMP_ABI_CALL(0x000FF656u, sub_000FF656); /* call 0x000FF656 */

loc_000FDF24: ;
    goto loc_000FDF36;

loc_000FDF26: ;
    ecx = MEM32(esp + 0xC);
    { uint32_t _d = MEM8(0x1E31B2), _r = _d & ((0) & 0xFFu);
      MEM8(0x1E31B2) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDF36u); RECOMP_ABI_CALL(0x000FDE06u, sub_000FDE06); /* call 0x000FDE06 */

loc_000FDF36: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FDF3A
 * Original: 0x000FDF3A - 0x000FDF9F (101 bytes, 22 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FDF3A(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FDF3A: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E3200);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FDF45u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FDF3Fu); } /* indirect call */
    }

loc_000FDF45: ;
    eax = MEM32(esp + 4);
    MEM8(0x1E31B3) = 3;
    _fa = (uint32_t)(MEM32(eax + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax + 4), 0 (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FDF69; /* jl: less (signed <) */

loc_000FDF56: ;
    _fa = (uint32_t)(MEM8(0x1E31B1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B1), 0 (8-bit) */
    MEM32(0x1E31BC) = 0xFDAD5;
    if (CMP_EQ(_fa, _fb)) goto loc_000FDF73; /* je: equal / zero */

loc_000FDF69: ;
    MEM32(0x1E31BC) = 0xFDECD;

loc_000FDF73: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    MEM8(0x1E31B4) = 0x1C;
    MEM8(0x1E31B5) = 0x43;
    eax = MEM32(esi + 0xC);
    PUSH32(esp, 0x1E31B4);
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x18;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDF97u); RECOMP_ABI_CALL(0x000FF25Eu, sub_000FF25E); /* call 0x000FF25E */

loc_000FDF97: ;
    { uint32_t _d = MEM32(esi + 8), _r = _d & 0;
      MEM32(esi + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FDF9F
 * Original: 0x000FDF9F - 0x000FE0D2 (307 bytes, 97 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FDF9F(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FDF9F: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fa = (uint32_t)(MEM32(ebp + 8)) & 0xFFFFFFFFu; _fb = (uint32_t)(0x80000400u) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + 8), 0x80000400u (32-bit) */
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    esi = ecx;
    MEM8(0x1E31B3) = 7;
    if (CMP_NE(_fa, _fb)) goto loc_000FDFBD; /* jne: not equal / not zero */

loc_000FDFB7: ;
    { uint32_t _d = MEM32(esi + 0x10), _r = _d & 0;
      MEM32(esi + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    goto loc_000FDFDF;

loc_000FDFBD: ;
    SET_LO8(eax, MEM8(esi + 7));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0xFF) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0xFF (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDFDF; /* je: equal / zero */

loc_000FDFC4: ;
    ecx = MEM32(esi + 0x10);
    ecx = MEM32(ecx + 0x14);
    eax = ZX8(LO8(eax));
    eax = MEM32(ecx + eax * 4);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FDFDF; /* je: equal / zero */

loc_000FDFD4: ;
    PUSH32(esp, 1);
    PUSH32(esp, MEM32(esi + 0x14));
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FDFDFu); RECOMP_ABI_CALL(0x000FB6D6u, sub_000FB6D6); /* call 0x000FB6D6 */

loc_000FDFDF: ;
    SET_LO8(ecx, MEM8(esi));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fb = (uint32_t)(2) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ecx), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE0A9; /* je: equal / zero */

loc_000FDFEA: ;
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ecx), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE0A9; /* je: equal / zero */

loc_000FDFF3: ;
    edi = MEM32(esi + 8);
    { uint32_t _d = MEM32(esi + 8), _r = _d & 0;
      MEM32(esi + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fb = (uint32_t)(5) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ecx), 5 (8-bit) */
    eax = esi;
    ebx = 0xFDCA9;
    if (CMP_NE(_fa, _fb)) goto loc_000FE05F; /* jne: not equal / not zero */

loc_000FE006: ;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE00Du); RECOMP_ABI_CALL(0x000FC742u, sub_000FC742); /* call 0x000FC742 */

loc_000FE00D: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE056; /* je: equal / zero */

loc_000FE011: ;
    edx = MEM32(0x1E328C);

loc_000FE017: ;
    ecx = ZX8(MEM8(edx));
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edx = edx + ecx;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(MEM8(edx + 1)) & 0xFFu; _fb = (uint32_t)(4) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edx + 1), 4 (8-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FE020u); goto loc_000FE017; } /* jne: not equal / not zero */

loc_000FE022: ;
    MEM32(0x1E328C) = edx;
    SET_LO8(ecx, MEM8(edx + 2));
    MEM8(eax + 2) = LO8(ecx);
    edx = MEM32(0x1E328C);
    SET_LO8(ecx, MEM8(edx + 5));
    MEM8(ebp + 9) = LO8(ecx);
    SET_LO8(ecx, MEM8(edx + 6));
    MEM8(ebp + 0xA) = LO8(ecx);
    SET_LO8(ecx, MEM8(edx + 7));
    MEM8(ebp + 0xB) = LO8(ecx);
    MEM8(ebp + 8) = 0x82;
    PUSH32(esp, MEM32(ebp + 8));
    ecx = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE054u); RECOMP_ABI_CALL(0x000FE0D2u, sub_000FE0D2); /* call 0x000FE0D2 */

loc_000FE054: ;
    goto loc_000FE0CB;

loc_000FE056: ;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE05Du); RECOMP_ABI_CALL(0x000FC714u, sub_000FC714); /* call 0x000FC714 */

loc_000FE05D: ;
    goto loc_000FE077;

loc_000FE05F: ;
    _fa = (uint32_t)(MEM32(ebp + 8)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + 8), 0 (32-bit) */
    if (CMP_GE(_fas, _fbs)) goto loc_000FE077; /* jge: greater or equal (signed >=) */

loc_000FE065: ;
    _fa = (uint32_t)(MEM32(esi + 0x10)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x10), 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FE072; /* jne: not equal / not zero */

loc_000FE06B: ;
    { uint32_t _d = MEM8(0x1E31B2), _r = _d & ((0) & 0xFFu);
      MEM8(0x1E31B2) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }

loc_000FE072: ;
    ebx = 0xFDECD;

loc_000FE077: ;
    MEM32(0x1E31C0) = eax;
    MEM8(0x1E31B4) = 0x1C;
    MEM8(0x1E31B5) = 0x43;
    MEM32(0x1E31BC) = ebx;
    MEM32(0x1E31C4) = edi;
    eax = MEM32(eax + 0xC);
    PUSH32(esp, 0x1E31B4);
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x18;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE0A7u); RECOMP_ABI_CALL(0x000FF25Eu, sub_000FF25E); /* call 0x000FF25E */

loc_000FE0A7: ;
    goto loc_000FE0CB;

loc_000FE0A9: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(ebp + 8)) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + 8), eax (32-bit) */
    if (CMP_GE(_fas, _fbs)) goto loc_000FE0C4; /* jge: greater or equal (signed >=) */

loc_000FE0B0: ;
    _fa = (uint32_t)(MEM32(esi + 0x10)) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x10), eax (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FE0BB; /* jne: not equal / not zero */

loc_000FE0B5: ;
    { uint32_t _d = MEM8(0x1E31B2), _r = _d & LO8(eax);
      MEM8(0x1E31B2) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }

loc_000FE0BB: ;
    PUSH32(esp, esi);
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE0C2u); RECOMP_ABI_CALL(0x000FDECDu, sub_000FDECD); /* call 0x000FDECD */

loc_000FE0C2: ;
    goto loc_000FE0CB;

loc_000FE0C4: ;
    PUSH32(esp, esi);
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE0CBu); RECOMP_ABI_CALL(0x000FDCA9u, sub_000FDCA9); /* call 0x000FDCA9 */

loc_000FE0CB: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FE0D2
 * Original: 0x000FE0D2 - 0x000FE106 (52 bytes, 18 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FE0D2(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FE0D2: ;
    PUSH32(esp, esi);
    esi = ecx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE0DAu); RECOMP_ABI_CALL(0x000FCC42u, sub_000FCC42); /* call 0x000FCC42 */

loc_000FE0DA: ;
    _fa = (uint32_t)(MEM32(esi + 0x14)) & 0xFFFFFFFFu; _fb = (uint32_t)(0x20) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x14), 0x20 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE0F6; /* je: equal / zero */

loc_000FE0E0: ;
    PUSH32(esp, MEM32(esp + 8));
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE0E9u); RECOMP_ABI_CALL(0x000FCD94u, sub_000FCD94); /* call 0x000FCD94 */

loc_000FE0E9: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    MEM32(esi + 0x10) = eax;
    if (CMP_EQ(_fa, _fb)) goto loc_000FE0F6; /* je: equal / zero */

loc_000FE0F0: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(eax + 8); PUSH32(esp, 0x000FE0F4u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FE0F1u); } /* indirect call */
    }

loc_000FE0F4: ;
    goto loc_000FE102;

loc_000FE0F6: ;
    ecx = esi;
    PUSH32(esp, 0x80000400u);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE102u); RECOMP_ABI_CALL(0x000FDF9Fu, sub_000FDF9F); /* call 0x000FDF9F */

loc_000FE102: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FE106
 * Original: 0x000FE106 - 0x000FE1E1 (219 bytes, 51 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FE106(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FE106: ;
    PUSH32(esp, ebx);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E3200);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FE112u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FE10Cu); } /* indirect call */
    }

loc_000FE112: ;
    edx = MEM32(esp + 8);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM8(0x1E31B3) = 2;
    _fa = (uint32_t)(MEM32(edx + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(edx + 4), ebx (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FE1D3; /* jl: less (signed <) */

loc_000FE128: ;
    _fa = (uint32_t)(MEM8(0x1E31B1)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B1), LO8(ebx) (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FE1D3; /* jne: not equal / not zero */

loc_000FE134: ;
    _fa = (uint32_t)(MEM32(edx + 0x14)) & 0xFFFFFFFFu; _fb = (uint32_t)(8) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(edx + 0x14), 8 (32-bit) */
    if (CMP_B(_fa, _fb)) goto loc_000FE1CC; /* jb: below (unsigned <) */

loc_000FE13E: ;
    SET_LO8(eax, MEM8(0x1E323B));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0x40) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0x40 (8-bit) */
    if (CMP_A(_fa, _fb)) goto loc_000FE1CC; /* ja: above (unsigned >) */

loc_000FE14B: ;
    _fa = (uint32_t)(MEM8(0x1E3235)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E3235), 1 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FE1CC; /* jne: not equal / not zero */

loc_000FE154: ;
    SET_LO8(ecx, MEM8(0x1E3234));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fb = (uint32_t)(8) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ecx), 8 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE164; /* je: equal / zero */

loc_000FE15F: ;
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fb = (uint32_t)(0x12) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ecx), 0x12 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FE1CC; /* jne: not equal / not zero */

loc_000FE164: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0x10);
    ecx = MEM32(esi + 0xC);
    MEM8(esi + 6) = LO8(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE174u); RECOMP_ABI_CALL(0x000FDB00u, sub_000FDB00); /* call 0x000FDB00 */

loc_000FE174: ;
    MEM8(esi + 5) = LO8(eax);
    MEM32(0x1E31BC) = 0xFDF3A;
    MEM32(0x1E31CC) = ebx;
    MEM32(0x1E31C8) = ebx;
    MEM8(0x1E31DC) = LO8(ebx);
    MEM8(0x1E31DD) = 5;
    SET_LO16(eax, ZX8(MEM8(esi + 5)));
    MEM16(0x1E31DE) = LO16(eax);
    MEM16(0x1E31E0) = LO16(ebx);
    MEM16(0x1E31E2) = LO16(ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE1B8u); RECOMP_ABI_CALL(0x000FDA62u, sub_000FDA62); /* call 0x000FDA62 */

loc_000FE1B8: ;
    eax = MEM32(esi + 0xC);
    PUSH32(esp, 0x1E31B4);
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x18;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE1C9u); RECOMP_ABI_CALL(0x000FF25Eu, sub_000FF25E); /* call 0x000FF25E */

loc_000FE1C9: ;
    POP32(esp, esi);
    goto loc_000FE1DD;

loc_000FE1CC: ;
    MEM32(edx + 4) = 0x80000600u;

loc_000FE1D3: ;
    PUSH32(esp, MEM32(esp + 0xC));
    PUSH32(esp, edx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE1DDu); RECOMP_ABI_CALL(0x000FDF3Au, sub_000FDF3A); /* call 0x000FDF3A */

loc_000FE1DD: ;
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FE1E1
 * Original: 0x000FE1E1 - 0x000FE31E (317 bytes, 94 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FE1E1(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FE1E1: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ebx);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, esi);
    PUSH32(esp, 0x1E3200);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FE1F1u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FE1EBu); } /* indirect call */
    }

loc_000FE1F1: ;
    ecx = MEM32(ebp + 8);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM8(0x1E31B3) = 6;
    _fa = (uint32_t)(MEM32(ecx + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ecx + 4), ebx (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FE30F; /* jl: less (signed <) */

loc_000FE206: ;
    _fa = (uint32_t)(MEM8(0x1E31B1)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B1), LO8(ebx) (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FE30F; /* jne: not equal / not zero */

loc_000FE212: ;
    esi = MEM32(ebp + 0xC);
    MEM32(esi + 0x18) = ebx;
    eax = 0x1E323C;

loc_000FE21D: ;
    edx = ZX8(MEM8(eax));
    _fb = (uint32_t)(edx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + edx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x1E328C) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x1E328C (32-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_000FE2FE; /* jae: above or equal (unsigned >=) */

loc_000FE22D: ;
    _fa = (uint32_t)(MEM8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE2FE; /* je: equal / zero */

loc_000FE236: ;
    _fa = (uint32_t)(MEM8(eax + 1)) & 0xFFu; _fb = (uint32_t)(4) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax + 1), 4 (8-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FE23Au); goto loc_000FE21D; } /* jne: not equal / not zero */

loc_000FE23C: ;
    _fa = (uint32_t)(MEM8(0x1E3240)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E3240), 1 (8-bit) */
    MEM32(0x1E328C) = eax;
    if (CMP_EQ(_fa, _fb)) goto loc_000FE2C9; /* je: equal / zero */

loc_000FE24A: ;
    _fa = (uint32_t)(MEM8(0x1E322B)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E322B), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE2C9; /* je: equal / zero */

loc_000FE253: ;
    MEM8(esi) = 4;
    MEM8(esi + 2) = 0x80;
    _fa = (uint32_t)(MEM8(0x1E3240)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E3240), 0 (8-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_000FE2BA; /* jbe: below or equal (unsigned <=) */

loc_000FE263: ;
    eax = ZX8(MEM8(0x1E322B));
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ebx (32-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_000FE2BA; /* jbe: below or equal (unsigned <=) */

loc_000FE26E: ;
    ecx = 0x1E31B0;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE278u); RECOMP_ABI_CALL(0x000FCCE7u, sub_000FCCE7); /* call 0x000FCCE7 */

loc_000FE278: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE2BA; /* je: equal / zero */

loc_000FE27C: ;
    MEM8(eax) = 5;
    SET_LO8(ecx, MEM8(esi + 4));
    SET_LO8(ecx, LO8(ecx) & ((0x80) & 0xFFu));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    SET_LO8(edx, LO8(ebx));
    SET_LO8(edx, LO8(edx) + 1);
    _fa = (uint32_t)(LO8(edx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    SET_LO8(ecx, LO8(ecx) | LO8(edx));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */
    MEM8(eax + 4) = LO8(ecx);
    SET_LO8(ecx, MEM8(esi + 5));
    MEM8(eax + 5) = LO8(ecx);
    ecx = MEM32(esi + 8);
    MEM32(eax + 8) = ecx;
    ecx = MEM32(esi + 0xC);
    MEM32(eax + 0xC) = ecx;
    SET_LO8(ecx, MEM8(esi + 6));
    MEM8(eax + 6) = LO8(ecx);
    PUSH32(esp, eax);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE2AEu); RECOMP_ABI_CALL(0x000FCA08u, sub_000FCA08); /* call 0x000FCA08 */

loc_000FE2AE: ;
    eax = ZX8(MEM8(0x1E3240));
    ebx++;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, eax (32-bit) */
    if (CMP_B(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FE2B8u); goto loc_000FE263; } /* jb: below (unsigned <) */

loc_000FE2BA: ;
    { uint32_t _d = MEM32(esi + 8), _r = _d & 0;
      MEM32(esi + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE2C5u); RECOMP_ABI_CALL(0x000FC72Bu, sub_000FC72B); /* call 0x000FC72B */

loc_000FE2C5: ;
    esi = eax;
    goto loc_000FE2CC;

loc_000FE2C9: ;
    MEM8(esi) = 3;

loc_000FE2CC: ;
    eax = MEM32(0x1E328C);
    SET_LO8(eax, MEM8(eax + 2));
    MEM8(esi + 2) = LO8(eax);
    eax = MEM32(0x1E328C);
    SET_LO8(ecx, MEM8(eax + 5));
    MEM8(ebp + 0xD) = LO8(ecx);
    SET_LO8(ecx, MEM8(eax + 6));
    SET_LO8(eax, MEM8(eax + 7));
    MEM8(ebp + 0xE) = LO8(ecx);
    MEM8(ebp + 0xF) = LO8(eax);
    MEM8(ebp + 0xC) = 0x82;
    PUSH32(esp, MEM32(ebp + 0xC));
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE2FCu); RECOMP_ABI_CALL(0x000FE0D2u, sub_000FE0D2); /* call 0x000FE0D2 */

loc_000FE2FC: ;
    goto loc_000FE318;

loc_000FE2FE: ;
    { uint32_t _d = MEM8(0x1E31B2), _r = _d & ((0) & 0xFFu);
      MEM8(0x1E31B2) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM32(ecx + 4) = 0x80000400u;
    PUSH32(esp, esi);
    goto loc_000FE312;

loc_000FE30F: ;
    PUSH32(esp, MEM32(ebp + 0xC));

loc_000FE312: ;
    PUSH32(esp, ecx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE318u); RECOMP_ABI_CALL(0x000FDF3Au, sub_000FDF3A); /* call 0x000FDF3A */

loc_000FE318: ;
    POP32(esp, esi);
    POP32(esp, ebx);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FE31E
 * Original: 0x000FE31E - 0x000FE41B (253 bytes, 59 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FE31E(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FE31E: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    esi = ecx;
    edi = MEM32(esi + 0xC);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edi = edi + 0x18;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(MEM8(0x1E31B1)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B1), LO8(ebx) (8-bit) */
    MEM8(0x1E31B3) = 1;
    if (CMP_EQ(_fa, _fb)) goto loc_000FE346; /* je: equal / zero */

loc_000FE33A: ;
    PUSH32(esp, esi);
    PUSH32(esp, ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE341u); RECOMP_ABI_CALL(0x000FDECDu, sub_000FDECD); /* call 0x000FDECD */

loc_000FE341: ;
    goto loc_000FE417;

loc_000FE346: ;
    PUSH32(esp, ebp);
    MEM8(0x1E31B4) = 0x20;
    MEM8(0x1E31B5) = 2;
    MEM32(0x1E31BC) = ebx;
    MEM8(0x1E31C9) = LO8(ebx);
    MEM8(0x1E31CA) = LO8(ebx);
    MEM8(0x1E31CB) = LO8(ebx);
    MEM16(0x1E31D0) = 8;
    SET_LO8(eax, MEM8(esi + 4));
    ebp = 0x1E31B4;
    PUSH32(esp, ebp);
    SET_LO8(eax, (uint32_t)(LO8(eax)) >> ((7) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    PUSH32(esp, edi);
    MEM8(0x1E31D2) = LO8(eax);
    MEM8(0x1E31C8) = LO8(ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE393u); RECOMP_ABI_CALL(0x000FF25Eu, sub_000FF25E); /* call 0x000FF25E */

loc_000FE393: ;
    eax = MEM32(0x1E31C4);
    MEM32(esi + 8) = eax;
    MEM8(0x1E31B4) = 0x30;
    MEM8(0x1E31B5) = 0x40;
    MEM32(0x1E31BC) = 0xFE106;
    MEM32(0x1E31C0) = esi;
    eax = MEM32(esi + 8);
    PUSH32(esp, 8);
    MEM32(0x1E31C4) = eax;
    POP32(esp, eax);
    MEM32(0x1E31CC) = 0x1E3234;
    MEM32(0x1E31C8) = eax;
    MEM8(0x1E31D0) = 2;
    MEM8(0x1E31D1) = LO8(ebx);
    MEM8(0x1E31D2) = LO8(ebx);
    MEM8(0x1E31DC) = 0x80;
    MEM8(0x1E31DD) = 6;
    MEM16(0x1E31DE) = 0x100;
    MEM16(0x1E31E0) = LO16(ebx);
    MEM16(0x1E31E2) = LO16(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE40Fu); RECOMP_ABI_CALL(0x000FDA62u, sub_000FDA62); /* call 0x000FDA62 */

loc_000FE40F: ;
    PUSH32(esp, ebp);
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE416u); RECOMP_ABI_CALL(0x000FF25Eu, sub_000FF25E); /* call 0x000FF25E */

loc_000FE416: ;
    POP32(esp, ebp);

loc_000FE417: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FE41B
 * Original: 0x000FE41B - 0x000FE4D4 (185 bytes, 43 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FE41B(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FE41B: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E3200);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FE429u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FE423u); } /* indirect call */
    }

loc_000FE429: ;
    eax = MEM32(ebp + 8);
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM8(0x1E31B3) = 5;
    _fa = (uint32_t)(MEM32(eax + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax + 4), edx (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FE45C; /* jl: less (signed <) */

loc_000FE43A: ;
    _fa = (uint32_t)(MEM8(0x1E31B1)) & 0xFFu; _fb = (uint32_t)(LO8(edx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B1), LO8(edx) (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FE45C; /* jne: not equal / not zero */

loc_000FE442: ;
    SET_LO16(ecx, MEM16(0x1E323E));
    _fa = (uint32_t)(LO16(ecx)) & 0xFFFFu; _fb = (uint32_t)(0x50) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp LO16(ecx), 0x50 (16-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_000FE469; /* jbe: below or equal (unsigned <=) */

loc_000FE44F: ;
    MEM8(0x1E31B2) = LO8(edx);
    MEM32(eax + 4) = 0x80000400u;

loc_000FE45C: ;
    PUSH32(esp, MEM32(ebp + 0xC));
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE465u); RECOMP_ABI_CALL(0x000FDF3Au, sub_000FDF3A); /* call 0x000FDF3A */

loc_000FE465: ;
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

loc_000FE469: ;
    ecx = ZX16(LO16(ecx));
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(eax + 0x14)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, MEM32(eax + 0x14) (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE47A; /* je: equal / zero */

loc_000FE471: ;
    MEM32(eax + 4) = 0x80000000u;
    { RECOMP_BACK_EDGE(0x000FE478u); goto loc_000FE45C; }

loc_000FE47A: ;
    SET_LO16(eax, ZX8(MEM8(0x1E3241)));
    MEM32(0x1E31BC) = 0xFE1E1;
    MEM32(0x1E31CC) = edx;
    MEM32(0x1E31C8) = edx;
    MEM8(0x1E31DC) = LO8(edx);
    MEM8(0x1E31DD) = 9;
    MEM16(0x1E31DE) = LO16(eax);
    MEM16(0x1E31E0) = LO16(edx);
    MEM16(0x1E31E2) = LO16(edx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE4BEu); RECOMP_ABI_CALL(0x000FDA62u, sub_000FDA62); /* call 0x000FDA62 */

loc_000FE4BE: ;
    eax = MEM32(ebp + 0xC);
    eax = MEM32(eax + 0xC);
    PUSH32(esp, 0x1E31B4);
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x18;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE4D2u); RECOMP_ABI_CALL(0x000FF25Eu, sub_000FF25E); /* call 0x000FF25E */

loc_000FE4D2: ;
    { RECOMP_BACK_EDGE(0x000FE4D2u); goto loc_000FE465; }

}

/**
 * sub_000FE4D4
 * Original: 0x000FE4D4 - 0x000FE61F (331 bytes, 83 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FE4D4(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FE4D4: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    PUSH32(esp, ebx);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM8(0x1E31B1)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(0x1E31B1), LO8(ebx) (8-bit) */
    PUSH32(esp, esi);
    esi = edx;
    MEM8(0x1E31B3) = 4;
    if (CMP_EQ(_fa, _fb)) goto loc_000FE4F9; /* je: equal / zero */

loc_000FE4ED: ;
    PUSH32(esp, esi);
    PUSH32(esp, ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE4F4u); RECOMP_ABI_CALL(0x000FDECDu, sub_000FDECD); /* call 0x000FDECD */

loc_000FE4F4: ;
    goto loc_000FE61B;

loc_000FE4F9: ;
    SET_LO8(eax, MEM8(0x1E3238));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), LO8(ebx) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE536; /* je: equal / zero */

loc_000FE502: ;
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(9) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 9 (8-bit) */
    SET_LO8(eax, (CMP_NE(_fa, _fb)) ? 1 : 0); /* setne */
    SET_LO8(eax, LO8(eax) + 1);
    _fa = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    MEM8(esi) = LO8(eax);
    SET_LO8(eax, MEM8(0x1E3238));
    MEM8(ebp + -3) = LO8(eax);
    SET_LO8(eax, MEM8(0x1E3239));
    MEM8(ebp + -2) = LO8(eax);
    SET_LO8(eax, MEM8(0x1E323A));
    MEM8(ebp + -1) = LO8(eax);
    MEM8(ebp + -4) = 0x81;
    PUSH32(esp, MEM32(ebp + -4));
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE531u); RECOMP_ABI_CALL(0x000FE0D2u, sub_000FE0D2); /* call 0x000FE0D2 */

loc_000FE531: ;
    goto loc_000FE61B;

loc_000FE536: ;
    SET_LO16(eax, ZX8(MEM8(0x1E323B)));
    MEM16(0x1E31D0) = LO16(eax);
    MEM8(0x1E31B4) = 0x20;
    MEM8(0x1E31B5) = 2;
    MEM32(0x1E31BC) = ebx;
    MEM8(0x1E31C9) = LO8(ebx);
    MEM8(0x1E31CA) = LO8(ebx);
    MEM8(0x1E31CB) = LO8(ebx);
    SET_LO8(eax, MEM8(esi + 4));
    SET_LO8(eax, (uint32_t)(LO8(eax)) >> ((7) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    MEM8(0x1E31D2) = LO8(eax);
    SET_LO8(eax, MEM8(esi + 5));
    PUSH32(esp, edi);
    MEM8(0x1E31C8) = LO8(eax);
    eax = MEM32(esi + 0xC);
    edi = 0x1E31B4;
    PUSH32(esp, edi);
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x18;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE590u); RECOMP_ABI_CALL(0x000FF25Eu, sub_000FF25E); /* call 0x000FF25E */

loc_000FE590: ;
    eax = MEM32(0x1E31C4);
    MEM32(esi + 8) = eax;
    MEM8(0x1E31B4) = 0x30;
    MEM8(0x1E31B5) = 0x40;
    MEM32(0x1E31BC) = 0xFE41B;
    MEM32(0x1E31C0) = esi;
    eax = MEM32(esi + 8);
    PUSH32(esp, 0x50);
    MEM32(0x1E31C4) = eax;
    POP32(esp, eax);
    MEM32(0x1E31CC) = 0x1E323C;
    MEM32(0x1E31C8) = eax;
    MEM8(0x1E31D0) = 2;
    MEM8(0x1E31D1) = 1;
    MEM8(0x1E31D2) = LO8(ebx);
    MEM8(0x1E31DC) = 0x80;
    MEM8(0x1E31DD) = 6;
    MEM16(0x1E31DE) = 0x200;
    MEM16(0x1E31E0) = LO16(ebx);
    MEM16(0x1E31E2) = LO16(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE60Du); RECOMP_ABI_CALL(0x000FDA62u, sub_000FDA62); /* call 0x000FDA62 */

loc_000FE60D: ;
    eax = MEM32(esi + 0xC);
    PUSH32(esp, edi);
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x18;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE61Au); RECOMP_ABI_CALL(0x000FF25Eu, sub_000FF25E); /* call 0x000FF25E */

loc_000FE61A: ;
    POP32(esp, edi);

loc_000FE61B: ;
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FE61F
 * Original: 0x000FE61F - 0x000FE673 (84 bytes, 25 insns)
 * Category: game_input
 * CC: cdecl, 4 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FE61F(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FE61F: ;
    eax = ZX8(MEM8(0x1E3228));
    _fb = (uint32_t)(0) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 0;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_000FE66B; /* je: equal / zero */

loc_000FE62B: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa == 0)) goto loc_000FE653; /* je: equal / zero */

loc_000FE62E: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa == 0)) goto loc_000FE646; /* je: equal / zero */

loc_000FE631: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa != 0)) goto loc_000FE670; /* jne: not equal / not zero */

loc_000FE634: ;
    edx = MEM32(0x1E3230);
    ecx = 0x1E31B4;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE644u); RECOMP_ABI_CALL(0x000FE4D4u, sub_000FE4D4); /* call 0x000FE4D4 */

loc_000FE644: ;
    goto loc_000FE670;

loc_000FE646: ;
    ecx = MEM32(0x1E3230);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE651u); RECOMP_ABI_CALL(0x000FE31Eu, sub_000FE31E); /* call 0x000FE31E */

loc_000FE651: ;
    goto loc_000FE670;

loc_000FE653: ;
    eax = MEM32(0x1E3230);
    eax = MEM32(eax + 0xC);
    PUSH32(esp, 0x1E31B4);
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x18;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE669u); RECOMP_ABI_CALL(0x000FF0EDu, sub_000FF0ED); /* call 0x000FF0ED */

loc_000FE669: ;
    goto loc_000FE670;

loc_000FE66B: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE670u); RECOMP_ABI_CALL(0x000FDB7Au, sub_000FDB7A); /* call 0x000FDB7A */

loc_000FE670: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 20; return; /* ret 16 */

}

/**
 * sub_000FE673
 * Original: 0x000FE673 - 0x000FE779 (262 bytes, 68 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FE673(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FE673: ;
    PUSH32(esp, ebp);
    PUSH32(esp, esi);
    esi = ecx;
    _fa = (uint32_t)((MEM8(esi + 0xD)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0xD), 1 (8-bit) */
    ebp = MEM32(esi + 8);
    PUSH32(esp, edi);
    edi = edx;
    if (CMP_EQ(_fa, _fb)) goto loc_000FE691; /* je: equal / zero */

loc_000FE683: ;
    eax = esi + 0x70;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FE68Du); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FE687u); } /* indirect call */
    }

loc_000FE68D: ;
    { uint32_t _d = MEM8(esi + 0xD), _r = _d & ((0xFE) & 0xFFu);
      MEM8(esi + 0xD) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }

loc_000FE691: ;
    eax = MEM32(esi + 0xC);
    _fa = (uint32_t)((LO8(eax)) & (6)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 6 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE6A6; /* je: equal / zero */

loc_000FE698: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0xC000009Du);
    PUSH32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(esi + 0x30); PUSH32(esp, 0x000FE6A1u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FE69Eu); } /* indirect call */
    }

loc_000FE6A1: ;
    goto loc_000FE775;

loc_000FE6A6: ;
    eax = eax | 0x1000;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    PUSH32(esp, ebx);
    MEM32(esi + 0xC) = eax;
    eax = MEM32(esi + 0x20);
    MEM32(esi + 0x6C) = edi;
    edi = esi + 0xB8;
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM8(edi) = 0x18;
    MEM8(esi + 0xB9) = 5;
    MEM32(esi + 0xC0) = ebx;
    MEM32(esi + 0xC8) = eax;
    MEM32(esi + 0xCC) = 4;
    ecx = MEM32(ebp);
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE6E6u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FE6E6: ;
    { uint32_t _d = MEM8(esi + 0xD), _r = _d | ((3) & 0xFFu);
      MEM8(esi + 0xD) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    edx = esi + 0x98;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, edx);
    ecx = ecx | 0xFFFFFFFFu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    PUSH32(esp, ecx);
    eax = 0xFFF0BDC0u;
    PUSH32(esp, eax);
    eax = esi + 0x70;
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019D8); PUSH32(esp, 0x000FE705u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FE6FFu); } /* indirect call */
    }

loc_000FE705: ;
    MEM8(edi) = 0x30;
    MEM8(esi + 0xB9) = 0x40;
    MEM32(esi + 0xC0) = 0xFEB5A;
    MEM32(esi + 0xC4) = esi;
    MEM32(esi + 0xC8) = ebx;
    MEM32(esi + 0xD0) = ebx;
    MEM32(esi + 0xCC) = ebx;
    MEM8(esi + 0xD4) = LO8(ebx);
    MEM8(esi + 0xD5) = LO8(ebx);
    MEM8(esi + 0xD6) = LO8(ebx);
    MEM8(esi + 0xE0) = 2;
    MEM8(esi + 0xE1) = 1;
    MEM16(esi + 0xE2) = LO16(ebx);
    SET_LO16(eax, ZX8(MEM8(ebp + 5)));
    MEM16(esi + 0xE4) = LO16(eax);
    MEM16(esi + 0xE6) = LO16(ebx);
    ecx = MEM32(ebp);
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE774u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FE774: ;
    POP32(esp, ebx);

loc_000FE775: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FE779
 * Original: 0x000FE779 - 0x000FE7FD (132 bytes, 48 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FE779(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FE779: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    PUSH32(esp, edi);
    edi = 0; /* xor self */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)((MEM8(esi + 0xD)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0xD), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE795; /* je: equal / zero */

loc_000FE787: ;
    eax = esi + 0x70;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FE791u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FE78Bu); } /* indirect call */
    }

loc_000FE791: ;
    { uint32_t _d = MEM8(esi + 0xD), _r = _d & ((0xFE) & 0xFFu);
      MEM8(esi + 0xD) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }

loc_000FE795: ;
    { uint32_t _d = MEM8(esi + 0xD), _r = _d & ((0xFD) & 0xFFu);
      MEM8(esi + 0xD) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    eax = MEM32(esp + 0xC);
    eax = MEM32(eax + 4);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_GE(_fas, _fbs)) goto loc_000FE7AC; /* jge: greater or equal (signed >=) */

loc_000FE7A4: ;
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE7AAu); RECOMP_ABI_CALL(0x000FC7F9u, sub_000FC7F9); /* call 0x000FC7F9 */

loc_000FE7AA: ;
    edi = eax;

loc_000FE7AC: ;
    _fa = (uint32_t)(MEM32(esi + 0x5F)) & 0xFFFFFFFFu; _fb = (uint32_t)(0x53425355) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x5F), 0x53425355 (32-bit) */
    eax = 0xC0000001u;
    if (CMP_EQ(_fa, _fb)) goto loc_000FE7BC; /* je: equal / zero */

loc_000FE7BA: ;
    edi = eax;

loc_000FE7BC: ;
    ecx = MEM32(esi + 0x63);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(esi + 0x44)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, MEM32(esi + 0x44) (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE7C6; /* je: equal / zero */

loc_000FE7C4: ;
    edi = eax;

loc_000FE7C6: ;
    SET_LO8(ecx, MEM8(esi + 0x6B));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fb = (uint32_t)(2) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ecx), 2 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FE7D0; /* jne: not equal / not zero */

loc_000FE7CE: ;
    edi = eax;

loc_000FE7D0: ;
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ecx), 1 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FE7DA; /* jne: not equal / not zero */

loc_000FE7D5: ;
    edi = 0xC000003Eu;

loc_000FE7DA: ;
    eax = 0xC0000000u;
    ecx = edi;
    ecx = ecx & eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, eax (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FE7F2; /* jne: not equal / not zero */

loc_000FE7E7: ;
    edx = edi;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE7F0u); RECOMP_ABI_CALL(0x000FE673u, sub_000FE673); /* call 0x000FE673 */

loc_000FE7F0: ;
    goto loc_000FE7F8;

loc_000FE7F2: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0);
    PUSH32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(esi + 0x30); PUSH32(esp, 0x000FE7F8u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FE7F5u); } /* indirect call */
    }

loc_000FE7F8: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FE7FD
 * Original: 0x000FE7FD - 0x000FE886 (137 bytes, 37 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FE7FD(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FE7FD: ;
    PUSH32(esp, esi);
    esi = ecx;
    eax = MEM32(esi + 0x20);
    { uint32_t _d = MEM8(esi + 0xD5), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0xD5) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0xD6), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0xD6) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM32(esi + 0xC8) = eax;
    PUSH32(esp, edi);
    eax = esi + 0x5F;
    MEM32(esi + 0xD0) = eax;
    eax = ZX16(MEM16(esi + 0x34));
    PUSH32(esp, 0xFFFFFFFFu);
    edx = ((int32_t)eax < 0) ? 0xFFFFFFFF : 0; /* cdq */
    PUSH32(esp, 0xFFFE7960u);
    PUSH32(esp, edx);
    edi = esi + 0xB8;
    PUSH32(esp, eax);
    MEM8(edi) = 0x28;
    MEM8(esi + 0xB9) = 0x41;
    MEM32(esi + 0xC0) = 0xFE779;
    MEM32(esi + 0xC4) = esi;
    MEM32(esi + 0xCC) = 0xD;
    MEM8(esi + 0xD4) = 2;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE865u); RECOMP_ABI_CALL(0x00094480u, sub_00094480); /* call 0x00094480 */

loc_000FE865: ;
    ecx = esi + 0x98;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, ecx);
    PUSH32(esp, edx);
    PUSH32(esp, eax);
    eax = esi + 0x70;
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019D8); PUSH32(esp, 0x000FE878u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FE872u); } /* indirect call */
    }

loc_000FE878: ;
    eax = MEM32(esi + 8);
    ecx = MEM32(eax);
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE883u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FE883: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FE886
 * Original: 0x000FE886 - 0x000FE983 (253 bytes, 80 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FE886(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    int _jf_000FE918 = 0; /* per-edge flags of joins */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FE886: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    eax = MEM32(esi + 0xC);
    edx = 0x800;
    _fa = (uint32_t)((edx) & (eax)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test edx, eax (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FE8D5; /* je: equal / zero */

loc_000FE897: ;
    eax = eax & 0xFFFFF7FFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx = esi + 0xB8;
    _fa = (uint32_t)(MEM32(esp + 8)) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esp + 8), ecx (32-bit) */
    MEM32(esi + 0xC) = eax;
    if (CMP_NE(_fa, _fb)) goto loc_000FE8B3; /* jne: not equal / not zero */

loc_000FE8AB: ;
    ecx = MEM32(esi + 0xEC);
    goto loc_000FE8B9;

loc_000FE8B3: ;
    ecx = MEM32(esi + 0xBC);

loc_000FE8B9: ;
    eax = eax & 0xFFFFF9FFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    PUSH32(esp, ecx);
    MEM32(esi + 0xC) = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE8C7u); RECOMP_ABI_CALL(0x000FC7F9u, sub_000FC7F9); /* call 0x000FC7F9 */

loc_000FE8C7: ;
    edx = eax;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE8D0u); RECOMP_ABI_CALL(0x000FE673u, sub_000FE673); /* call 0x000FE673 */

loc_000FE8D0: ;
    goto loc_000FE97F;

loc_000FE8D5: ;
    ecx = MEM32(esp + 8);
    _fa = (uint32_t)(MEM32(ecx + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ecx + 4), 0 (32-bit) */
    PUSH32(esp, edi);
    if (CMP_L(_fas, _fbs)) goto loc_000FE929; /* jl: less (signed <) */

loc_000FE8E0: ;
    _fa = (uint32_t)((LO8(eax)) & (6)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 6 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FE929; /* jne: not equal / not zero */

loc_000FE8E4: ;
    edx = MEM32(esi + 0x6C);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(esi + 0x2C)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, MEM32(esi + 0x2C) (32-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_000FE8F8; /* jae: above or equal (unsigned >=) */

loc_000FE8EC: ;
    edx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE8F3u); RECOMP_ABI_CALL(0x000FE983u, sub_000FE983); /* call 0x000FE983 */

loc_000FE8F3: ;
    goto loc_000FE97E;

loc_000FE8F8: ;
    edi = esi + 0xB8;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(edi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, edi (32-bit) */
    edx = 0x200;
    if (CMP_NE(_fa, _fb)) goto loc_000FE911; /* jne: not equal / not zero */

loc_000FE907: ;
    eax = eax & 0xFFFFFDFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)((HI8(eax)) & (4)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test HI8(eax), 4 (8-bit) */
    _jf_000FE918 = (CMP_NE(_fa, _fb)) ? 1 : 0; /* flags of this edge */
    goto loc_000FE918;

loc_000FE911: ;
    eax = eax & 0xFFFFFBFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)((edx) & (eax)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test edx, eax (32-bit) */
    _jf_000FE918 = (CMP_NE(_fa, _fb)) ? 1 : 0; /* flags of this edge */

loc_000FE918: ;
    MEM32(esi + 0xC) = eax;
    if (_jf_000FE918 /* jne: not equal / not zero */) goto loc_000FE97E;

loc_000FE91D: ;
    { uint32_t _d = MEM32(esi + 0xC), _r = _d | edx;
      MEM32(esi + 0xC) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */ }
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE927u); RECOMP_ABI_CALL(0x000FE7FDu, sub_000FE7FD); /* call 0x000FE7FD */

loc_000FE927: ;
    goto loc_000FE97E;

loc_000FE929: ;
    edi = esi + 0xB8;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(edi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, edi (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FE958; /* jne: not equal / not zero */

loc_000FE933: ;
    eax = eax & 0xFFFFFDFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)((HI8(eax)) & (4)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test HI8(eax), 4 (8-bit) */
    MEM32(esi + 0xC) = eax;
    if (CMP_EQ(_fa, _fb)) goto loc_000FE96D; /* je: equal / zero */

loc_000FE940: ;
    eax = eax | edx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(esi + 0xC) = eax;
    eax = esi + 0xE8;
    PUSH32(esp, eax);

loc_000FE94C: ;
    eax = MEM32(esi + 8);
    ecx = MEM32(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE956u); RECOMP_ABI_CALL(0x000FC759u, sub_000FC759); /* call 0x000FC759 */

loc_000FE956: ;
    goto loc_000FE97E;

loc_000FE958: ;
    eax = eax & 0xFFFFFBFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)((HI8(eax)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test HI8(eax), 2 (8-bit) */
    MEM32(esi + 0xC) = eax;
    if (CMP_EQ(_fa, _fb)) goto loc_000FE96D; /* je: equal / zero */

loc_000FE965: ;
    eax = eax | edx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(esi + 0xC) = eax;
    PUSH32(esp, edi);
    { RECOMP_BACK_EDGE(0x000FE96Bu); goto loc_000FE94C; }

loc_000FE96D: ;
    PUSH32(esp, MEM32(ecx + 4));
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE975u); RECOMP_ABI_CALL(0x000FC7F9u, sub_000FC7F9); /* call 0x000FC7F9 */

loc_000FE975: ;
    edx = eax;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FE97Eu); RECOMP_ABI_CALL(0x000FE673u, sub_000FE673); /* call 0x000FE673 */

loc_000FE97E: ;
    POP32(esp, edi);

loc_000FE97F: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FE983
 * Original: 0x000FE983 - 0x000FEA49 (198 bytes, 73 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FE983(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FE983: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = edx;
    SET_LO8(eax, MEM8(edi + 0x37));
    esi = ecx;
    SET_LO8(ecx, LO8(eax));
    SET_LO8(ecx, LO8(ecx) & ((3) & 0xFFu));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ecx), 1 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FE9A4; /* jne: not equal / not zero */

loc_000FE99B: ;
    ebx = MEM32(edi + 0x20);
    MEM8(ebp + -1) = 2;
    goto loc_000FE9AB;

loc_000FE9A4: ;
    ebx = MEM32(edi + 0x24);
    MEM8(ebp + -1) = 1;

loc_000FE9AB: ;
    _fa = (uint32_t)((LO8(eax)) & (4)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 4 (8-bit) */
    edx = MEM32(edi + 0x6C);
    if (CMP_EQ(_fa, _fb)) goto loc_000FE9DA; /* je: equal / zero */

loc_000FE9B2: ;
    ecx = MEM32(edi + 0x38);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, ecx (32-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_000FE9C1; /* jae: above or equal (unsigned >=) */

loc_000FE9B9: ;
    eax = edx + 0x1E0104;
    goto loc_000FE9DF;

loc_000FE9C1: ;
    eax = MEM32(edi + 0x3C);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, eax (32-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_000FE9CF; /* jae: above or equal (unsigned >=) */

loc_000FE9C8: ;
    eax = MEM32(edi + 0x28);
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    goto loc_000FE9DD;

loc_000FE9CF: ;
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    ecx = ecx - eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    eax = ecx + edx + 0x1E0104;
    goto loc_000FE9DF;

loc_000FE9DA: ;
    eax = MEM32(edi + 0x28);

loc_000FE9DD: ;
    _fb = (uint32_t)(edx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + edx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */

loc_000FE9DF: ;
    ecx = MEM32(edi + 0x2C);
    _fb = (uint32_t)(edx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    ecx = ecx - edx;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0x400) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0x400 (32-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_000FE9F1; /* jbe: below or equal (unsigned <=) */

loc_000FE9EC: ;
    ecx = 0x400;

loc_000FE9F1: ;
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edx = edx + ecx;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    MEM32(edi + 0x6C) = edx;
    { uint32_t _d = MEM8(esi + 0x1D), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x1D) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0x1E), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x1E) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM32(esi + 0x18) = eax;
    SET_LO8(eax, MEM8(ebp + -1));
    edx = edi + 0x98;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, edx);
    MEM32(esi + 0x14) = ecx;
    MEM8(esi + 0x1C) = LO8(eax);
    ecx = ecx | 0xFFFFFFFFu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    PUSH32(esp, ecx);
    eax = 0xFFE91CA0u;
    PUSH32(esp, eax);
    eax = edi + 0x70;
    PUSH32(esp, eax);
    MEM8(esi) = 0x28;
    MEM8(esi + 1) = 0x41;
    MEM32(esi + 8) = 0xFE886;
    MEM32(esi + 0xC) = edi;
    MEM32(esi + 0x10) = ebx;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019D8); PUSH32(esp, 0x000FEA39u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FEA33u); } /* indirect call */
    }

loc_000FEA39: ;
    eax = MEM32(edi + 8);
    ecx = MEM32(eax);
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FEA44u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FEA44: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FEA49
 * Original: 0x000FEA49 - 0x000FEAB1 (104 bytes, 33 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FEA49(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FEA49: ;
    eax = MEM32(esp + 4);
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(eax + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax + 4), ecx (32-bit) */
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    if (CMP_L(_fas, _fbs)) goto loc_000FEA98; /* jl: less (signed <) */

loc_000FEA59: ;
    _fa = (uint32_t)((MEM8(esi + 0xC)) & (6)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0xC), 6 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FEA98; /* jne: not equal / not zero */

loc_000FEA5F: ;
    _fa = (uint32_t)(MEM32(esi + 0x28)) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x28), ecx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEA8F; /* je: equal / zero */

loc_000FEA64: ;
    MEM32(esi + 0x6C) = ecx;
    ecx = esi + 0xB8;
    edx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FEA74u); RECOMP_ABI_CALL(0x000FE983u, sub_000FE983); /* call 0x000FE983 */

loc_000FEA74: ;
    eax = MEM32(esi + 0x6C);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(esi + 0x2C)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, MEM32(esi + 0x2C) (32-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_000FEAAD; /* jae: above or equal (unsigned >=) */

loc_000FEA7C: ;
    { uint32_t _d = MEM8(esi + 0xD), _r = _d | ((4) & 0xFFu);
      MEM8(esi + 0xD) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    ecx = esi + 0xE8;
    edx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FEA8Du); RECOMP_ABI_CALL(0x000FE983u, sub_000FE983); /* call 0x000FE983 */

loc_000FEA8D: ;
    goto loc_000FEAAD;

loc_000FEA8F: ;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FEA96u); RECOMP_ABI_CALL(0x000FE7FDu, sub_000FE7FD); /* call 0x000FE7FD */

loc_000FEA96: ;
    goto loc_000FEAAD;

loc_000FEA98: ;
    { uint32_t _d = MEM8(esi + 0xD), _r = _d & ((0xFD) & 0xFFu);
      MEM8(esi + 0xD) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    PUSH32(esp, MEM32(eax + 4));
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FEAA4u); RECOMP_ABI_CALL(0x000FC7F9u, sub_000FC7F9); /* call 0x000FC7F9 */

loc_000FEAA4: ;
    edx = eax;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FEAADu); RECOMP_ABI_CALL(0x000FE673u, sub_000FE673); /* call 0x000FE673 */

loc_000FEAAD: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FEAB1
 * Original: 0x000FEAB1 - 0x000FEB5A (169 bytes, 44 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FEAB1(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FEAB1: ;
    PUSH32(esp, esi);
    esi = ecx;
    PUSH32(esp, edi);
    edi = esi + 0x40;
    MEM32(edi) = 0x43425355;
    eax = MEM32(esi + 0x10);
    MEM32(edi + 4) = eax;
    eax = MEM32(esi + 0x2C);
    MEM32(edi + 8) = eax;
    SET_LO8(eax, MEM8(esi + 0x37));
    { uint32_t _d = MEM8(edi + 0xD), _r = _d & ((0) & 0xFFu);
      MEM8(edi + 0xD) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    SET_LO8(eax, (uint32_t)(LO8(eax)) << ((7) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    edx = esi + 0x98;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, edx);
    MEM8(edi + 0xC) = LO8(eax);
    ecx = ecx | 0xFFFFFFFFu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    PUSH32(esp, ecx);
    eax = 0xFFF3CB00u;
    PUSH32(esp, eax);
    eax = esi + 0x70;
    MEM8(edi + 0xE) = 0xA;
    { uint32_t _d = MEM8(esi + 0xD), _r = _d | ((1) & 0xFFu);
      MEM8(esi + 0xD) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019D8); PUSH32(esp, 0x000FEAFAu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FEAF4u); } /* indirect call */
    }

loc_000FEAFA: ;
    ecx = MEM32(esi + 0x24);
    { uint32_t _d = MEM8(esi + 0xD), _r = _d | ((2) & 0xFFu);
      MEM8(esi + 0xD) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    { uint32_t _d = MEM8(esi + 0xD5), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0xD5) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0xD6), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0xD6) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    eax = esi + 0xB8;
    MEM8(eax) = 0x28;
    PUSH32(esp, eax);
    eax = MEM32(esi + 8);
    MEM8(esi + 0xB9) = 0x41;
    MEM32(esi + 0xC0) = 0xFEA49;
    MEM32(esi + 0xC4) = esi;
    MEM32(esi + 0xC8) = ecx;
    MEM32(esi + 0xD0) = edi;
    MEM32(esi + 0xCC) = 0x1F;
    MEM8(esi + 0xD4) = 1;
    ecx = MEM32(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FEB57u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FEB57: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FEB5A
 * Original: 0x000FEB5A - 0x000FED5A (512 bytes, 120 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FEB5A(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FEB5A: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = MEM32(esp + 0x10);
    eax = MEM32(esi + 0xC);
    ebx = MEM32(esi + 8);
    PUSH32(esp, edi);
    edi = eax;
    eax = eax & 0xFFFFFDFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    edi = edi & 0x7000;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)((HI8(eax)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test HI8(eax), 1 (8-bit) */
    MEM32(esi + 0xC) = eax;
    if (CMP_EQ(_fa, _fb)) goto loc_000FEB8A; /* je: equal / zero */

loc_000FEB7C: ;
    eax = esi + 0x70;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FEB86u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FEB80u); } /* indirect call */
    }

loc_000FEB86: ;
    { uint32_t _d = MEM8(esi + 0xD), _r = _d & ((0xFE) & 0xFFu);
      MEM8(esi + 0xD) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }

loc_000FEB8A: ;
    eax = MEM32(esi + 0xC);
    _fa = (uint32_t)((LO8(eax)) & (6)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 6 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEB98; /* je: equal / zero */

loc_000FEB91: ;
    PUSH32(esp, 0xC000009Du);
    goto loc_000FEBF9;

loc_000FEB98: ;
    edx = MEM32(esp + 0x10);
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(edx + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(edx + 4), ecx (32-bit) */
    if (CMP_GE(_fas, _fbs)) goto loc_000FEBB4; /* jge: greater or equal (signed >=) */

loc_000FEBA3: ;
    eax = eax & 0xFFFF8FFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    MEM32(esi + 0xC) = eax;
    ecx = MEM32(ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FEBB2u); RECOMP_ABI_CALL(0x000FDDC1u, sub_000FDDC1); /* call 0x000FDDC1 */

loc_000FEBB2: ;
    { RECOMP_BACK_EDGE(0x000FEBB2u); goto loc_000FEB91; }

loc_000FEBB4: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0x1000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0x1000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEC83; /* je: equal / zero */

loc_000FEBC0: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0x2000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0x2000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEC02; /* je: equal / zero */

loc_000FEBC8: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0x4000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0x4000 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FED54; /* jne: not equal / not zero */

loc_000FEBD4: ;
    eax = eax & 0xFFFFBFFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    MEM32(esi + 0xC) = eax;
    SET_LO8(eax, MEM8(esi + 0x36));
    SET_LO8(ecx, LO8(eax));
    SET_LO8(ecx, LO8(ecx) - 1);
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    MEM8(esi + 0x36) = LO8(ecx);
    if (CMP_EQ(_fa, _fb)) goto loc_000FEBF6; /* je: equal / zero */

loc_000FEBEA: ;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FEBF1u); RECOMP_ABI_CALL(0x000FEAB1u, sub_000FEAB1); /* call 0x000FEAB1 */

loc_000FEBF1: ;
    goto loc_000FED54;

loc_000FEBF6: ;
    PUSH32(esp, MEM32(esi + 0x6C));

loc_000FEBF9: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(esi + 0x30); PUSH32(esp, 0x000FEBFDu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FEBFAu); } /* indirect call */
    }

loc_000FEBFD: ;
    goto loc_000FED54;

loc_000FEC02: ;
    { uint32_t _d = MEM8(esi + 0xD5), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0xD5) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0xD6), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0xD6) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    eax = eax & 0xFFFFDFFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax | 0x4000;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    { uint32_t _d = MEM8(esi + 0xE1), _r = _d | ((0xFF) & 0xFFu);
      MEM8(esi + 0xE1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    edi = esi + 0xB8;
    MEM32(esi + 0xC) = eax;
    MEM8(edi) = 0x30;
    MEM8(esi + 0xB9) = 0x40;
    MEM32(esi + 0xC0) = 0xFEB5A;
    MEM32(esi + 0xC4) = esi;
    MEM32(esi + 0xC8) = ecx;
    MEM32(esi + 0xD0) = ecx;
    MEM32(esi + 0xCC) = ecx;
    MEM8(esi + 0xD4) = 1;
    MEM8(esi + 0xE0) = 0x21;
    MEM16(esi + 0xE2) = LO16(ecx);
    SET_LO16(eax, ZX8(MEM8(ebx + 4)));
    MEM16(esi + 0xE4) = LO16(eax);
    MEM16(esi + 0xE6) = LO16(ecx);
    goto loc_000FED29;

loc_000FEC83: ;
    eax = eax & 0xFFFFEFFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax | 0x2000;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(esi + 0xC) = eax;
    eax = MEM32(esi + 0x24);
    edi = esi + 0xB8;
    MEM8(edi) = 0x18;
    MEM8(esi + 0xB9) = 5;
    MEM32(esi + 0xC0) = ecx;
    MEM32(esi + 0xC8) = eax;
    MEM32(esi + 0xCC) = 4;
    ecx = MEM32(ebx);
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FECC1u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FECC1: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    { uint32_t _d = MEM8(esi + 0xD4), _r = _d & LO8(eax);
      MEM8(esi + 0xD4) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0xD5), _r = _d & LO8(eax);
      MEM8(esi + 0xD5) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0xD6), _r = _d & LO8(eax);
      MEM8(esi + 0xD6) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM8(edi) = 0x30;
    MEM8(esi + 0xB9) = 0x40;
    MEM32(esi + 0xC0) = 0xFEB5A;
    MEM32(esi + 0xC4) = esi;
    MEM32(esi + 0xC8) = eax;
    MEM32(esi + 0xD0) = eax;
    MEM32(esi + 0xCC) = eax;
    MEM8(esi + 0xE0) = 2;
    MEM8(esi + 0xE1) = 1;
    MEM16(esi + 0xE2) = LO16(eax);
    SET_LO16(ecx, ZX8(MEM8(ebx + 6)));
    MEM16(esi + 0xE4) = LO16(ecx);
    MEM16(esi + 0xE6) = LO16(eax);

loc_000FED29: ;
    { uint32_t _d = MEM8(esi + 0xD), _r = _d | ((3) & 0xFFu);
      MEM8(esi + 0xD) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    edx = esi + 0x98;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, edx);
    ecx = ecx | 0xFFFFFFFFu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    PUSH32(esp, ecx);
    eax = 0xFFF0BDC0u;
    PUSH32(esp, eax);
    eax = esi + 0x70;
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019D8); PUSH32(esp, 0x000FED48u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FED42u); } /* indirect call */
    }

loc_000FED48: ;
    { uint32_t _d = MEM8(esi + 0xD), _r = _d | ((2) & 0xFFu);
      MEM8(esi + 0xD) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    ecx = MEM32(ebx);
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FED54u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FED54: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FED5A
 * Original: 0x000FED5A - 0x000FED88 (46 bytes, 17 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FED5A(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FED5A: ;
    PUSH32(esp, ebx);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, esi);
    esi = ecx;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x000FED64u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FED5Eu); } /* indirect call */
    }

loc_000FED64: ;
    _fa = (uint32_t)((MEM8(esi + 0xC)) & (6)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0xC), 6 (8-bit) */
    SET_LO8(ebx, LO8(eax));
    if (CMP_EQ(_fa, _fb)) goto loc_000FED77; /* je: equal / zero */

loc_000FED6C: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0xC000009Du);
    PUSH32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(esi + 0x30); PUSH32(esp, 0x000FED75u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FED72u); } /* indirect call */
    }

loc_000FED75: ;
    goto loc_000FED7E;

loc_000FED77: ;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FED7Eu); RECOMP_ABI_CALL(0x000FEAB1u, sub_000FEAB1); /* call 0x000FEAB1 */

loc_000FED7E: ;
    POP32(esp, esi);
    SET_LO8(ecx, LO8(ebx));
    POP32(esp, ebx);
    g_seh_ebp = ebp; RECOMP_ITAIL(MEM32(0x1019DC)); return; /* indirect tail jmp */

}

/**
 * sub_000FED88
 * Original: 0x000FED88 - 0x000FED9B (19 bytes, 6 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FED88(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FED88: ;
    eax = MEM32(0x1F38A8);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FED9A; /* je: equal / zero */

loc_000FED91: ;
    ecx = MEM32(eax + 0x18);
    MEM32(0x1F38A8) = ecx;

loc_000FED9A: ;
    esp += 4; return; /* ret */

}

/**
 * sub_000FED9B
 * Original: 0x000FED9B - 0x000FEF0F (372 bytes, 133 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FED9B(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FED9B: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0xC) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0xC;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    { uint32_t _d = MEM32(ebp + -8), _r = _d & 0;
      MEM32(ebp + -8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    ebx = edx;
    MEM32(ebp + -12) = ecx;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x000FEDB2u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FEDACu); } /* indirect call */
    }

loc_000FEDB2: ;
    MEM8(ebp + -1) = LO8(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FEDBAu); RECOMP_ABI_CALL(0x000FED88u, sub_000FED88); /* call 0x000FED88 */

loc_000FEDBA: ;
    esi = eax;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FEDCC; /* jne: not equal / not zero */

loc_000FEDC0: ;
    MEM32(ebp + -8) = 0x80000100u;
    goto loc_000FEEFA;

loc_000FEDCC: ;
    PUSH32(esp, edi);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    PUSH32(esp, 0xC);
    POP32(esp, ecx);
    edi = esi;
    { uint32_t _c = ecx, _e = edi; uint32_t _v = eax;
    if (!g_df && (uint64_t)_e + (uint64_t)_c * 4u <= 0xFD000000u) {
      { uint32_t *_p = (uint32_t*)XBOX_PTR(_e); uint32_t _i; for (_i = 0; _i < _c; _i++) _p[_i] = _v; }
      edi = _e + _c * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < _c; _i++) MEM32(_e + _i*_st) = _v;
      edi = _e + _c * _st; }
    ecx = 0; } /* rep stosd */
    eax = esi;
    { uint32_t _s = MEM32(0x1F38A0);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      eax = eax - _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    MEM32(esi + 0x14) = eax;
    SET_LO8(eax, MEM8(ebx + 0x16));
    MEM8(esi + 0x11) = LO8(eax);
    SET_LO8(eax, MEM8(ebx + 0x17));
    MEM8(esi + 0x13) = LO8(eax);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(eax, MEM8(ebx + 0x1E));
    PUSH32(esp, eax);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(eax, MEM8(esi + 0x11));
    PUSH32(esp, eax);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO16(eax, MEM16(ebx + 0x1C));
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FEE05u); RECOMP_ABI_CALL(0x000FCD4Bu, sub_000FCD4B); /* call 0x000FCD4B */

loc_000FEE05: ;
    MEM16(esi + 0x22) = LO16(eax);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(eax, MEM8(ebx + 0x14));
    { uint32_t _s = MEM32(esi);
      eax = eax ^ _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    eax = eax & 0x7F;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint32_t _d = MEM32(esi), _r = _d ^ eax;
      MEM32(esi) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    eax = ZX8(MEM8(ebx + 0x15));
    ecx = MEM32(esi);
    eax = (uint32_t)(eax) << ((7) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    eax = eax ^ ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax = eax & 0x780;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax ^ ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM8(esi + 0x11)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(esi + 0x11), 0 (8-bit) */
    MEM32(esi) = eax;
    if (CMP_NE(_fa, _fb)) goto loc_000FEE38; /* jne: not equal / not zero */

loc_000FEE2F: ;
    eax = eax & 0xFFFFE7FFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    MEM32(esi) = eax;
    goto loc_000FEE52;

loc_000FEE38: ;
    _fa = (uint32_t)((MEM8(ebx + 0x15)) & (0x80)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ebx + 0x15), 0x80 (8-bit) */
    PUSH32(esp, 0);
    POP32(esp, ecx);
    SET_LO8(ecx, (CMP_NE(_fa, _fb)) ? 1 : 0); /* setne */
    ecx++;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    ecx = (uint32_t)(ecx) << ((0xB) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    ecx = ecx ^ eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ecx = ecx & 0x1800;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx = ecx ^ eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM32(esi) = ecx;

loc_000FEE52: ;
    ecx = MEM32(esi);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(eax, MEM8(ebx + 0x1E));
    ecx = ecx & 0xFFFF5FFFu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax & 1;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax | 2;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    eax = (uint32_t)(eax) << ((0xD) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    eax = eax | ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(esi) = eax;
    ecx = ZX16(MEM16(ebx + 0x1C));
    ecx = (uint32_t)(ecx) << ((0x10) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    ecx = ecx ^ eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ecx = ecx & 0x7FF0000;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx = ecx ^ eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM32(esi) = ecx;
    MEM32(esi + 0xC) = eax;
    MEM32(esi + 8) = eax;
    MEM32(esi + 4) = eax;
    edx = MEM32(ebx + 0x18);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, eax (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEEB8; /* je: equal / zero */

loc_000FEE91: ;
    eax = ecx;
    edi = 0; /* xor self */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ecx = (uint32_t)(ecx) >> ((7) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    ecx = ecx & 0xF;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    edi++;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    eax = eax & 0x1800;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint32_t _c = ((LO8(ecx)) & 31u);
      edi = (uint32_t)(edi) << _c;
      if (_c) { _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */ } }
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x1000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x1000 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FEEAD; /* jne: not equal / not zero */

loc_000FEEAA: ;
    edi = (uint32_t)(edi) << ((0x10) & 31u);
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */

loc_000FEEAD: ;
    _fa = (uint32_t)((MEM32(edx)) & (edi)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test MEM32(edx), edi (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEEB8; /* je: equal / zero */

loc_000FEEB1: ;
    MEM32(esi + 8) = 2;

loc_000FEEB8: ;
    SET_LO8(eax, MEM8(esi + 0x11));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    POP32(esp, edi);
    if (CMP_EQ(_fa, _fb)) goto loc_000FEED3; /* je: equal / zero */

loc_000FEEC0: ;
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(2) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEED3; /* je: equal / zero */

loc_000FEEC4: ;
    ecx = MEM32(ebp + -12);
    edx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FEECEu); RECOMP_ABI_CALL(0x0010024Fu, sub_0010024F); /* call 0x0010024F */

loc_000FEECE: ;
    MEM32(ebp + -8) = eax;
    goto loc_000FEEDD;

loc_000FEED3: ;
    ecx = MEM32(ebp + -12);
    edx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FEEDDu); RECOMP_ABI_CALL(0x00100135u, sub_00100135); /* call 0x00100135 */

loc_000FEEDD: ;
    _fa = (uint32_t)(MEM32(ebp + -8)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + -8), 0 (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FEEE8; /* jl: less (signed <) */

loc_000FEEE3: ;
    MEM32(ebx + 0x10) = esi;
    goto loc_000FEEFA;

loc_000FEEE8: ;
    { uint32_t _d = MEM32(ebx + 0x10), _r = _d & 0;
      MEM32(ebx + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    eax = MEM32(0x1F38A8);
    MEM32(esi + 0x18) = eax;
    MEM32(0x1F38A8) = esi;

loc_000FEEFA: ;
    esi = MEM32(ebp + -8);
    SET_LO8(ecx, MEM8(ebp + -1));
    MEM32(ebx + 4) = esi;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x000FEF09u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FEF03u); } /* indirect call */
    }

loc_000FEF09: ;
    eax = esi;
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FEF0F
 * Original: 0x000FEF0F - 0x000FEF30 (33 bytes, 12 insns)
 * CC: cdecl, 0 params, returns int_zero
 * Frame: fpo_leaf
 */
void sub_000FEF0F(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FEF0F: ;
    ecx = MEM32(edx + 0x10);
    eax = MEM32(ecx + 8);
    eax = eax & 1;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    MEM32(edx + 0x14) = eax;
    _fa = (uint32_t)(MEM8(ecx + 0x26)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ecx + 0x26), 0 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FEF27; /* jne: not equal / not zero */

loc_000FEF21: ;
    _fa = (uint32_t)(MEM8(ecx + 0x27)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ecx + 0x27), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEF2D; /* je: equal / zero */

loc_000FEF27: ;
    eax = eax | 2;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(edx + 0x14) = eax;

loc_000FEF2D: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    esp += 4; return; /* ret */

}

/**
 * sub_000FEF30
 * Original: 0x000FEF30 - 0x000FEF5E (46 bytes, 17 insns)
 * CC: cdecl, 0 params, returns int_zero
 * Frame: fpo_leaf
 */
void sub_000FEF30(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FEF30: ;
    eax = MEM32(edx + 0x10);
    edx = MEM32(edx + 0x14);
    _fa = (uint32_t)((LO8(edx)) & (4)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(edx), 4 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEF3F; /* je: equal / zero */

loc_000FEF3B: ;
    { uint32_t _d = MEM32(eax + 8), _r = _d & 0xFFFFFFFDu;
      MEM32(eax + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }

loc_000FEF3F: ;
    _fa = (uint32_t)((LO8(edx)) & (8)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(edx), 8 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEF48; /* je: equal / zero */

loc_000FEF44: ;
    { uint32_t _d = MEM32(eax + 8), _r = _d | 2;
      MEM32(eax + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */ }

loc_000FEF48: ;
    _fa = (uint32_t)((LO8(edx)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(edx), 1 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FEF5B; /* jne: not equal / not zero */

loc_000FEF4D: ;
    ecx = MEM32(eax + 8);
    _fa = (uint32_t)((LO8(ecx)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(ecx), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEF5B; /* je: equal / zero */

loc_000FEF55: ;
    ecx = ecx & 0xFFFFFFFEu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    MEM32(eax + 8) = ecx;

loc_000FEF5B: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    esp += 4; return; /* ret */

}

/**
 * sub_000FEF5E
 * Original: 0x000FEF5E - 0x000FEF97 (57 bytes, 22 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FEF5E(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FEF5E: ;
    eax = MEM32(ecx + 0x41C);
    PUSH32(esp, esi);
    esi = 0; /* xor self */
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, edx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEF78; /* je: equal / zero */

loc_000FEF6B: ;
    esi = eax;
    eax = MEM32(eax + 0x24);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, edx (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FEF72u); goto loc_000FEF6B; } /* jne: not equal / not zero */

loc_000FEF74: ;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FEF83; /* jne: not equal / not zero */

loc_000FEF78: ;
    eax = MEM32(eax + 0x24);
    MEM32(ecx + 0x41C) = eax;
    goto loc_000FEF89;

loc_000FEF83: ;
    eax = MEM32(eax + 0x24);
    MEM32(esi + 0x24) = eax;

loc_000FEF89: ;
    eax = ecx + 0x420;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(eax)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, MEM32(eax) (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FEF95; /* jne: not equal / not zero */

loc_000FEF93: ;
    MEM32(eax) = esi;

loc_000FEF95: ;
    POP32(esp, esi);
    esp += 4; return; /* ret */

}

/**
 * sub_000FEF97
 * Original: 0x000FEF97 - 0x000FEFD0 (57 bytes, 22 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FEF97(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FEF97: ;
    eax = MEM32(ecx + 0x424);
    PUSH32(esp, esi);
    esi = 0; /* xor self */
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, edx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEFB1; /* je: equal / zero */

loc_000FEFA4: ;
    esi = eax;
    eax = MEM32(eax + 0x24);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, edx (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FEFABu); goto loc_000FEFA4; } /* jne: not equal / not zero */

loc_000FEFAD: ;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FEFBC; /* jne: not equal / not zero */

loc_000FEFB1: ;
    eax = MEM32(eax + 0x24);
    MEM32(ecx + 0x424) = eax;
    goto loc_000FEFC2;

loc_000FEFBC: ;
    eax = MEM32(eax + 0x24);
    MEM32(esi + 0x24) = eax;

loc_000FEFC2: ;
    eax = ecx + 0x428;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(eax)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, MEM32(eax) (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FEFCE; /* jne: not equal / not zero */

loc_000FEFCC: ;
    MEM32(eax) = esi;

loc_000FEFCE: ;
    POP32(esp, esi);
    esp += 4; return; /* ret */

}

/**
 * sub_000FEFD0
 * Original: 0x000FEFD0 - 0x000FEFFF (47 bytes, 21 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FEFD0(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FEFD0: ;
    eax = MEM32(ecx + 0x28);
    PUSH32(esp, esi);
    esi = 0; /* xor self */
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, edx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FEFE7; /* je: equal / zero */

loc_000FEFDA: ;
    esi = eax;
    eax = MEM32(eax + 0x24);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, edx (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FEFE1u); goto loc_000FEFDA; } /* jne: not equal / not zero */

loc_000FEFE3: ;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FEFEF; /* jne: not equal / not zero */

loc_000FEFE7: ;
    eax = MEM32(eax + 0x24);
    MEM32(ecx + 0x28) = eax;
    goto loc_000FEFF5;

loc_000FEFEF: ;
    eax = MEM32(eax + 0x24);
    MEM32(esi + 0x24) = eax;

loc_000FEFF5: ;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(ecx + 0x2C)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, MEM32(ecx + 0x2C) (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FEFFD; /* jne: not equal / not zero */

loc_000FEFFA: ;
    MEM32(ecx + 0x2C) = esi;

loc_000FEFFD: ;
    POP32(esp, esi);
    esp += 4; return; /* ret */

}

/**
 * sub_000FEFFF
 * Original: 0x000FEFFF - 0x000FF075 (118 bytes, 46 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FEFFF(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FEFFF: ;
    PUSH32(esp, ecx);
    PUSH32(esp, edi);
    edi = edx;
    _fa = (uint32_t)(MEM8(edi + 0x26)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edi + 0x26), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF072; /* je: equal / zero */

loc_000FF009: ;
    eax = ZX8(MEM8(edi + 0x11));
    _fb = (uint32_t)(0) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 0;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    PUSH32(esp, ebx);
    PUSH32(esp, ebp);
    if ((_fa == 0)) goto loc_000FF031; /* je: equal / zero */

loc_000FF014: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa == 0)) goto loc_000FF023; /* je: equal / zero */

loc_000FF018: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa != 0)) goto loc_000FF070; /* jne: not equal / not zero */

loc_000FF01B: ;
    ebx = edi + 0x28;
    ebp = edi + 0x2C;
    goto loc_000FF03D;

loc_000FF023: ;
    ebx = ecx + 0x424;
    ebp = ecx + 0x428;
    goto loc_000FF03D;

loc_000FF031: ;
    ebx = ecx + 0x41C;
    ebp = ecx + 0x420;

loc_000FF03D: ;
    PUSH32(esp, esi);

loc_000FF03E: ;
    esi = MEM32(ebx);
    _fa = (uint32_t)(MEM32(esi + 0x10)) & 0xFFFFFFFFu; _fb = (uint32_t)(edi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x10), edi (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FF05C; /* jne: not equal / not zero */

loc_000FF045: ;
    eax = MEM32(esi + 0x24);
    MEM32(ebx) = eax;
    MEM32(esi + 4) = 0xC000000Fu;
    { uint32_t _r = MEM8(edi + 0x26) - 1;
      MEM8(edi + 0x26) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */ }
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF05Au); RECOMP_ABI_CALL(0x000FCD37u, sub_000FCD37); /* call 0x000FCD37 */

loc_000FF05A: ;
    goto loc_000FF063;

loc_000FF05C: ;
    MEM32(esp + 0x10) = esi;
    ebx = esi + 0x24;

loc_000FF063: ;
    _fa = (uint32_t)(MEM32(ebp)) & 0xFFFFFFFFu; _fb = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp), esi (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FF066u); goto loc_000FF03E; } /* jne: not equal / not zero */

loc_000FF068: ;
    eax = MEM32(esp + 0x10);
    MEM32(ebp) = eax;
    POP32(esp, esi);

loc_000FF070: ;
    POP32(esp, ebp);
    POP32(esp, ebx);

loc_000FF072: ;
    POP32(esp, edi);
    POP32(esp, ecx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FF075
 * Original: 0x000FF075 - 0x000FF0B2 (61 bytes, 24 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF075(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF075: ;
    PUSH32(esp, esi);
    esi = edx;
    { uint32_t _r = MEM8(esi + 0x20) + 1;
      MEM8(esi + 0x20) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    _fa = (uint32_t)((MEM8(esi + 0x10)) & (0x20)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0x10), 0x20 (8-bit) */
    PUSH32(esp, edi);
    edi = ecx;
    if (CMP_NE(_fa, _fb)) goto loc_000FF0AF; /* jne: not equal / not zero */

loc_000FF084: ;
    { uint32_t _d = MEM8(esi + 1), _r = _d | ((0x40) & 0xFFu);
      MEM8(esi + 1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF08Du); RECOMP_ABI_CALL(0x0010063Au, sub_0010063A); /* call 0x0010063A */

loc_000FF08D: ;
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    MEM32(esi + 0x1C) = eax;
    _fa = (uint32_t)(MEM32(edi + 0x438)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(edi + 0x438), 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF09E; /* je: equal / zero */

loc_000FF09A: ;
    { uint32_t _d = MEM8(esi + 0x10), _r = _d | ((0x40) & 0xFFu);
      MEM8(esi + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }

loc_000FF09E: ;
    ecx = MEM32(edi);
    PUSH32(esp, 4);
    POP32(esp, eax);
    MEM32(ecx + 0xC) = eax;
    ecx = MEM32(edi);
    MEM32(ecx + 0x10) = eax;
    { uint32_t _d = MEM8(esi + 0x10), _r = _d | ((0x20) & 0xFFu);
      MEM8(esi + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }

loc_000FF0AF: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FF0B2
 * Original: 0x000FF0B2 - 0x000FF0ED (59 bytes, 15 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF0B2(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF0B2: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 8);
    eax = MEM32(esi + -100);
    _fb = (uint32_t)(0xFFFFFB40u) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    esi = esi + 0xFFFFFB40u;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = ((int64_t)(int32_t)(eax) * (int64_t)(int32_t)(0x70) != (int64_t)(int32_t)((uint32_t)(eax) * (uint32_t)(0x70)));
    eax = (uint32_t)((int32_t)eax * (int32_t)0x70);
    SET_LO8(ecx, MEM8(eax + 0x1F38EC));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A10); PUSH32(esp, 0x000FF0CFu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FF0C9u); } /* indirect call */
    }

loc_000FF0CF: ;
    ecx = MEM32(esi);
    MEM32(ecx + 0x14) = 0x80000033u;
    ecx = MEM32(esi);
    MEM32(ecx + 4) = 2;
    SET_LO8(ecx, LO8(eax));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x000FF0E9u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FF0E3u); } /* indirect call */
    }

loc_000FF0E9: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FF0ED
 * Original: 0x000FF0ED - 0x000FF1A4 (183 bytes, 61 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF0ED(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF0ED: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    _fa = (uint32_t)((MEM8(esi + 0x22)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0x22), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF102; /* je: equal / zero */

loc_000FF0F8: ;
    eax = 0x40020000;
    goto loc_000FF1A0;

loc_000FF102: ;
    PUSH32(esp, ebx);
    PUSH32(esp, edi);
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x000FF10Au); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FF104u); } /* indirect call */
    }

loc_000FF10A: ;
    edi = MEM32(esi + 0x10);
    _fa = (uint32_t)((MEM8(edi + 0x10)) & (0x10)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edi + 0x10), 0x10 (8-bit) */
    SET_LO8(ebx, LO8(eax));
    if (CMP_NE(_fa, _fb)) goto loc_000FF18F; /* jne: not equal / not zero */

loc_000FF115: ;
    SET_LO16(eax, MEM16(esi + 0x22));
    _fa = (uint32_t)((LO8(eax)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF16F; /* je: equal / zero */

loc_000FF11D: ;
    eax = ZX8(MEM8(edi + 0x11));
    _fb = (uint32_t)(0) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 0;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_000FF14C; /* je: equal / zero */

loc_000FF126: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa == 0)) goto loc_000FF13F; /* je: equal / zero */

loc_000FF12A: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa == 0)) goto loc_000FF134; /* je: equal / zero */

loc_000FF12D: ;
    esi = 0x80000600u;
    goto loc_000FF194;

loc_000FF134: ;
    edx = esi;
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF13Du); RECOMP_ABI_CALL(0x000FEFD0u, sub_000FEFD0); /* call 0x000FEFD0 */

loc_000FF13D: ;
    goto loc_000FF157;

loc_000FF13F: ;
    ecx = MEM32(esp + 0x10);
    edx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF14Au); RECOMP_ABI_CALL(0x000FEF97u, sub_000FEF97); /* call 0x000FEF97 */

loc_000FF14A: ;
    goto loc_000FF157;

loc_000FF14C: ;
    ecx = MEM32(esp + 0x10);
    edx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF157u); RECOMP_ABI_CALL(0x000FEF5Eu, sub_000FEF5E); /* call 0x000FEF5E */

loc_000FF157: ;
    { uint32_t _r = MEM8(edi + 0x26) - 1;
      MEM8(edi + 0x26) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */ }
    { uint32_t _d = MEM8(esi + 0x22), _r = _d | ((1) & 0xFFu);
      MEM8(esi + 0x22) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    PUSH32(esp, esi);
    MEM32(esi + 4) = 0xC000000Fu;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF16Bu); RECOMP_ABI_CALL(0x000FCD37u, sub_000FCD37); /* call 0x000FCD37 */

loc_000FF16B: ;
    esi = 0; /* xor self */
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    goto loc_000FF194;

loc_000FF16F: ;
    ecx = MEM32(esp + 0x10);
    SET_LO16(eax, LO16(eax) | ((1) & 0xFFFFu));
    _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* or result */
    MEM16(esi + 0x22) = LO16(eax);
    eax = ecx + 0x42C;
    edx = MEM32(eax);
    MEM32(esi + 0x24) = edx;
    edx = edi;
    MEM32(eax) = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF18Fu); RECOMP_ABI_CALL(0x000FF075u, sub_000FF075); /* call 0x000FF075 */

loc_000FF18F: ;
    esi = 0x40020000;

loc_000FF194: ;
    SET_LO8(ecx, LO8(ebx));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x000FF19Cu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FF196u); } /* indirect call */
    }

loc_000FF19C: ;
    POP32(esp, edi);
    eax = esi;
    POP32(esp, ebx);

loc_000FF1A0: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FF1A4
 * Original: 0x000FF1A4 - 0x000FF20B (103 bytes, 40 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF1A4(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF1A4: ;
    PUSH32(esp, ebx);
    PUSH32(esp, ebp);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = edx;
    esi = MEM32(edi + 0x10);
    ebp = ecx;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x000FF1B5u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FF1AFu); } /* indirect call */
    }

loc_000FF1B5: ;
    { uint32_t _d = MEM8(esi + 0x10), _r = _d | ((0x10) & 0xFFu);
      MEM8(esi + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    edx = esi;
    ecx = ebp;
    SET_LO8(ebx, LO8(eax));
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF1C4u); RECOMP_ABI_CALL(0x000FEFFFu, sub_000FEFFF); /* call 0x000FEFFF */

loc_000FF1C4: ;
    SET_LO8(eax, MEM8(esi + 0x11));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF1DA; /* je: equal / zero */

loc_000FF1CB: ;
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(2) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF1DA; /* je: equal / zero */

loc_000FF1CF: ;
    edx = esi;
    ecx = ebp;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF1D8u); RECOMP_ABI_CALL(0x0010042Bu, sub_0010042B); /* call 0x0010042B */

loc_000FF1D8: ;
    goto loc_000FF1E3;

loc_000FF1DA: ;
    edx = esi;
    ecx = ebp;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF1E3u); RECOMP_ABI_CALL(0x00100172u, sub_00100172); /* call 0x00100172 */

loc_000FF1E3: ;
    edx = esi;
    ecx = ebp;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF1ECu); RECOMP_ABI_CALL(0x000FF075u, sub_000FF075); /* call 0x000FF075 */

loc_000FF1EC: ;
    eax = ebp + 0x434;
    ecx = MEM32(eax);
    MEM32(edi + 0x14) = ecx;
    SET_LO8(ecx, LO8(ebx));
    MEM32(eax) = edi;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x000FF201u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FF1FBu); } /* indirect call */
    }

loc_000FF201: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebp);
    eax = 0x40000000;
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FF20B
 * Original: 0x000FF20B - 0x000FF25E (83 bytes, 33 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF20B(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF20B: ;
    PUSH32(esp, ecx);
    PUSH32(esp, ebx);
    PUSH32(esp, ebp);
    PUSH32(esp, esi);
    esi = edx;
    PUSH32(esp, edi);
    edi = MEM32(esi + 0x10);
    ebp = ecx;
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x000FF21Fu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FF219u); } /* indirect call */
    }

loc_000FF21F: ;
    edx = edi;
    ecx = ebp;
    MEM8(esp + 0x13) = LO8(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF22Cu); RECOMP_ABI_CALL(0x000FEFFFu, sub_000FEFFF); /* call 0x000FEFFF */

loc_000FF22C: ;
    _fa = (uint32_t)(MEM8(edi + 0x27)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edi + 0x27), LO8(ebx) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF24C; /* je: equal / zero */

loc_000FF231: ;
    eax = ebp + 0x430;
    ecx = MEM32(eax);
    MEM32(esi + 0x14) = ecx;
    edx = edi;
    ecx = ebp;
    MEM32(eax) = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF247u); RECOMP_ABI_CALL(0x000FF075u, sub_000FF075); /* call 0x000FF075 */

loc_000FF247: ;
    ebx = 0x40000000;

loc_000FF24C: ;
    SET_LO8(ecx, MEM8(esp + 0x13));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x000FF256u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FF250u); } /* indirect call */
    }

loc_000FF256: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebp);
    eax = ebx;
    POP32(esp, ebx);
    POP32(esp, ecx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FF25E
 * Original: 0x000FF25E - 0x000FF376 (280 bytes, 98 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FF25E(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FF25E: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = MEM32(ebp + 0xC);
    eax = ZX8(MEM8(edi + 1));
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0xC) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0xC (32-bit) */
    if (CMP_G(_fas, _fbs)) goto loc_000FF2F6; /* jg: greater (signed >) */

loc_000FF273: ;
    if (CMP_EQ(_fa, _fb)) goto loc_000FF2EA; /* je: equal / zero */

loc_000FF275: ;
    PUSH32(esp, 2);
    POP32(esp, ecx);
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_000FF2DE; /* je: equal / zero */

loc_000FF27C: ;
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_000FF2D2; /* je: equal / zero */

loc_000FF280: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa == 0)) goto loc_000FF2C3; /* je: equal / zero */

loc_000FF283: ;
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_000FF2B1; /* je: equal / zero */

loc_000FF287: ;
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_000FF2A2; /* je: equal / zero */

loc_000FF28B: ;
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa != 0)) goto loc_000FF344; /* jne: not equal / not zero */

loc_000FF293: ;
    ecx = MEM32(ebp + 8);
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF29Du); RECOMP_ABI_CALL(0x00100EFFu, sub_00100EFF); /* call 0x00100EFF */

loc_000FF29D: ;
    goto loc_000FF355;

loc_000FF2A2: ;
    ecx = MEM32(ebp + 8);
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF2ACu); RECOMP_ABI_CALL(0x00100C85u, sub_00100C85); /* call 0x00100C85 */

loc_000FF2AC: ;
    goto loc_000FF355;

loc_000FF2B1: ;
    ecx = MEM32(ebp + 8);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF2B9u); RECOMP_ABI_CALL(0x0010063Au, sub_0010063A); /* call 0x0010063A */

loc_000FF2B9: ;
    MEM32(edi + 0x14) = eax;
    esi = 0; /* xor self */
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    goto loc_000FF357;

loc_000FF2C3: ;
    ecx = MEM32(ebp + 8);
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF2CDu); RECOMP_ABI_CALL(0x000FEF30u, sub_000FEF30); /* call 0x000FEF30 */

loc_000FF2CD: ;
    goto loc_000FF355;

loc_000FF2D2: ;
    ecx = MEM32(ebp + 8);
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF2DCu); RECOMP_ABI_CALL(0x000FEF0Fu, sub_000FEF0F); /* call 0x000FEF0F */

loc_000FF2DC: ;
    goto loc_000FF355;

loc_000FF2DE: ;
    ecx = MEM32(ebp + 8);
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF2E8u); RECOMP_ABI_CALL(0x000FED9Bu, sub_000FED9B); /* call 0x000FED9B */

loc_000FF2E8: ;
    goto loc_000FF355;

loc_000FF2EA: ;
    ecx = MEM32(ebp + 8);
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF2F4u); RECOMP_ABI_CALL(0x00101066u, sub_00101066); /* call 0x00101066 */

loc_000FF2F4: ;
    goto loc_000FF355;

loc_000FF2F6: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0xD) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0xD (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF34B; /* je: equal / zero */

loc_000FF2FB: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x3F) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x3F (32-bit) */
    if (CMP_LE(_fas, _fbs)) goto loc_000FF344; /* jle: less or equal (signed <=) */

loc_000FF300: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x41) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x41 (32-bit) */
    if (CMP_LE(_fas, _fbs)) goto loc_000FF338; /* jle: less or equal (signed <=) */

loc_000FF305: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x43) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x43 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF32C; /* je: equal / zero */

loc_000FF30A: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x46) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x46 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF320; /* je: equal / zero */

loc_000FF30F: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x4A) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x4A (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FF344; /* jne: not equal / not zero */

loc_000FF314: ;
    ecx = MEM32(ebp + 8);
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF31Eu); RECOMP_ABI_CALL(0x00100E32u, sub_00100E32); /* call 0x00100E32 */

loc_000FF31E: ;
    goto loc_000FF355;

loc_000FF320: ;
    ecx = MEM32(ebp + 8);
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF32Au); RECOMP_ABI_CALL(0x000FF20Bu, sub_000FF20B); /* call 0x000FF20B */

loc_000FF32A: ;
    goto loc_000FF355;

loc_000FF32C: ;
    ecx = MEM32(ebp + 8);
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF336u); RECOMP_ABI_CALL(0x000FF1A4u, sub_000FF1A4); /* call 0x000FF1A4 */

loc_000FF336: ;
    goto loc_000FF355;

loc_000FF338: ;
    ecx = MEM32(ebp + 8);
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF342u); RECOMP_ABI_CALL(0x00101830u, sub_00101830); /* call 0x00101830 */

loc_000FF342: ;
    goto loc_000FF355;

loc_000FF344: ;
    esi = 0x80000200u;
    goto loc_000FF357;

loc_000FF34B: ;
    ecx = MEM32(ebp + 8);
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF355u); RECOMP_ABI_CALL(0x00101185u, sub_00101185); /* call 0x00101185 */

loc_000FF355: ;
    esi = eax;

loc_000FF357: ;
    eax = esi;
    eax = eax & 0xC0000000u;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x40000000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x40000000 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF36E; /* je: equal / zero */

loc_000FF365: ;
    PUSH32(esp, edi);
    MEM32(edi + 4) = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF36Eu); RECOMP_ABI_CALL(0x000FCD37u, sub_000FCD37); /* call 0x000FCD37 */

loc_000FF36E: ;
    POP32(esp, edi);
    eax = esi;
    POP32(esp, esi);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FF376
 * Original: 0x000FF376 - 0x000FF3CA (84 bytes, 27 insns)
 * Category: game_input
 * CC: cdecl, 4 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF376(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF376: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF382u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FF382: ;
    ecx = MEM32(0x1E3344);
    _fb = (uint32_t)(0) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    ecx = ecx - 0;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_000FF3BB; /* je: equal / zero */

loc_000FF38D: ;
    ecx--;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa == 0)) goto loc_000FF3A7; /* je: equal / zero */

loc_000FF390: ;
    ecx--;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa != 0)) goto loc_000FF3C6; /* jne: not equal / not zero */

loc_000FF393: ;
    PUSH32(esp, MEM32(0x1E32F8));
    ecx = esi;
    PUSH32(esp, 0x80000600u);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF3A5u); RECOMP_ABI_CALL(0x000FDE9Au, sub_000FDE9A); /* call 0x000FDE9A */

loc_000FF3A5: ;
    goto loc_000FF3C6;

loc_000FF3A7: ;
    PUSH32(esp, MEM32(0x1E32F8));
    ecx = esi;
    PUSH32(esp, 0x80000600u);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF3B9u); RECOMP_ABI_CALL(0x000FDBDCu, sub_000FDBDC); /* call 0x000FDBDC */

loc_000FF3B9: ;
    goto loc_000FF3C6;

loc_000FF3BB: ;
    _fb = (uint32_t)(8) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 8;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF3C6u); RECOMP_ABI_CALL(0x000FC759u, sub_000FC759); /* call 0x000FC759 */

loc_000FF3C6: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 20; return; /* ret 16 */

}

/**
 * sub_000FF3CA
 * Original: 0x000FF3CA - 0x000FF3FA (48 bytes, 13 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF3CA(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF3CA: ;
    edx = MEM32(esp + 4);
    ecx = ecx | 0xFFFFFFFFu;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    eax = 0xFD050F80u;
    if (CMP_EQ(_fa, _fb)) goto loc_000FF3DF; /* je: equal / zero */

loc_000FF3DA: ;
    eax = 0xFFB3B4C0u;

loc_000FF3DF: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E3328);
    PUSH32(esp, ecx);
    PUSH32(esp, eax);
    PUSH32(esp, 0x1E3300);
    MEM32(0x1E3344) = edx;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019D8); PUSH32(esp, 0x000FF3F7u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FF3F1u); } /* indirect call */
    }

loc_000FF3F7: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FF3FA
 * Original: 0x000FF3FA - 0x000FF439 (63 bytes, 21 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF3FA(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF3FA: ;
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = MEM32(esp + 0x10);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF407u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FF407: ;
    PUSH32(esp, 0);
    ecx = edi;
    esi = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF412u); RECOMP_ABI_CALL(0x000FC770u, sub_000FC770); /* call 0x000FC770 */

loc_000FF412: ;
    { uint32_t _d = MEM8(esi), _r = _d & ((0xFE) & 0xFFu);
      MEM8(esi) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _r = MEM16(0x1E334A) - 1;
      MEM16(0x1E334A) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu;
      _fas = (int32_t)(int16_t)(_fa); _fb = (_fa == 0x7FFFu); /* dec result/SF/OF; CF unchanged */ }
    _fa = (uint32_t)((MEM8(esi)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi), 2 (8-bit) */
    ecx = edi;
    if (CMP_EQ(_fa, _fb)) goto loc_000FF42A; /* je: equal / zero */

loc_000FF423: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF428u); RECOMP_ABI_CALL(0x000FDBE1u, sub_000FDBE1); /* call 0x000FDBE1 */

loc_000FF428: ;
    goto loc_000FF434;

loc_000FF42A: ;
    PUSH32(esp, 0x80000100u);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF434u); RECOMP_ABI_CALL(0x000FDF9Fu, sub_000FDF9F); /* call 0x000FDF9F */

loc_000FF434: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FF439
 * Original: 0x000FF439 - 0x000FF465 (44 bytes, 12 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF439(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF439: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 8);
    _fa = (uint32_t)(MEM32(esi + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 4), 0 (32-bit) */
    if (CMP_GE(_fas, _fbs)) goto loc_000FF461; /* jge: greater or equal (signed >=) */

loc_000FF444: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E3300);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FF44Fu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FF449u); } /* indirect call */
    }

loc_000FF44F: ;
    PUSH32(esp, MEM32(0x1E32F8));
    ecx = MEM32(esp + 0x10);
    PUSH32(esp, MEM32(esi + 4));
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF461u); RECOMP_ABI_CALL(0x000FDBDCu, sub_000FDBDC); /* call 0x000FDBDC */

loc_000FF461: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FF465
 * Original: 0x000FF465 - 0x000FF489 (36 bytes, 8 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF465(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF465: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E3300);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FF470u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FF46Au); } /* indirect call */
    }

loc_000FF470: ;
    PUSH32(esp, MEM32(0x1E32F8));
    eax = MEM32(esp + 8);
    PUSH32(esp, MEM32(eax + 4));
    ecx = MEM32(esp + 0x10);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF486u); RECOMP_ABI_CALL(0x000FDE9Au, sub_000FDE9A); /* call 0x000FDE9A */

loc_000FF486: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FF489
 * Original: 0x000FF489 - 0x000FF4E6 (93 bytes, 29 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF489(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF489: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 8);
    PUSH32(esp, edi);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF496u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FF496: ;
    SET_LO16(edi, ZX8(MEM8(eax + 3)));
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ecx = eax + 8;
    MEM8(ecx) = 0x30;
    PUSH32(esp, ecx);
    ecx = esi;
    MEM8(eax + 9) = 0x40;
    MEM32(eax + 0x10) = 0xFFBD1;
    MEM32(eax + 0x14) = esi;
    MEM32(eax + 0x18) = edx;
    MEM32(eax + 0x20) = edx;
    MEM32(eax + 0x1C) = edx;
    MEM8(eax + 0x24) = LO8(edx);
    MEM8(eax + 0x25) = LO8(edx);
    MEM8(eax + 0x26) = LO8(edx);
    MEM8(eax + 0x30) = 0x23;
    MEM8(eax + 0x31) = 1;
    MEM16(eax + 0x32) = 1;
    MEM16(eax + 0x34) = LO16(edi);
    MEM16(eax + 0x36) = LO16(edx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF4E1u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FF4E1: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FF4E6
 * Original: 0x000FF4E6 - 0x000FF634 (334 bytes, 117 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FF4E6(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FF4E6: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = MEM32(ebp + 8);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF4F6u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FF4F6: ;
    esi = eax;
    SET_LO16(eax, MEM16(esi + 0x3A));
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)((LO8(eax)) & (0x10)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 0x10 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF55D; /* je: equal / zero */

loc_000FF502: ;
    _fa = (uint32_t)(MEM32(0x1E3344)) & 0xFFFFFFFFu; _fb = (uint32_t)(1) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(0x1E3344), 1 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FF555; /* jne: not equal / not zero */

loc_000FF50B: ;
    _fa = (uint32_t)(MEM32(0x1E32F8)) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(0x1E32F8), ebx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF555; /* je: equal / zero */

loc_000FF513: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E3300);
    edi = 0; /* xor self */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FF520u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FF51Au); } /* indirect call */
    }

loc_000FF520: ;
    SET_LO16(eax, MEM16(esi + 0x38));
    _fa = (uint32_t)((LO8(eax)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF538; /* je: equal / zero */

loc_000FF528: ;
    _fa = (uint32_t)((LO8(eax)) & (0x10)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 0x10 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FF538; /* jne: not equal / not zero */

loc_000FF52C: ;
    _fa = (uint32_t)((HI8(eax)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test HI8(eax), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF53D; /* je: equal / zero */

loc_000FF531: ;
    edi = 0x1000000;
    goto loc_000FF53D;

loc_000FF538: ;
    edi = 0x80000600u;

loc_000FF53D: ;
    eax = MEM32(0x1E32F8);
    ecx = MEM32(ebp + 8);
    PUSH32(esp, eax);
    PUSH32(esp, edi);
    MEM32(0x1E32F8) = ebx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF552u); RECOMP_ABI_CALL(0x000FDBDCu, sub_000FDBDC); /* call 0x000FDBDC */

loc_000FF552: ;
    edi = MEM32(ebp + 8);

loc_000FF555: ;
    { uint32_t _d = MEM8(esi + 0x3A), _r = _d & ((0xEF) & 0xFFu);
      MEM8(esi + 0x3A) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    PUSH32(esp, 0x14);
    goto loc_000FF5D4;

loc_000FF55D: ;
    _fa = (uint32_t)((LO8(eax)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF5AE; /* je: equal / zero */

loc_000FF561: ;
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(ecx, MEM8(esi + 3));
    MEM8(ebp + 8) = LO8(ecx);
    SET_LO8(eax, 1);
    ecx--;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    { uint32_t _c = ((LO8(ecx)) & 31u);
      SET_LO8(eax, (uint32_t)(LO8(eax)) << _c);
      if (_c) { _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */ } }
    _fa = (uint32_t)((MEM8(esi + 0x38)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0x38), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF58E; /* je: equal / zero */

loc_000FF574: ;
    _fa = (uint32_t)((MEM8(esi + 5)) & (LO8(eax))) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 5), LO8(eax) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF583; /* je: equal / zero */

loc_000FF579: ;
    PUSH32(esp, MEM32(ebp + 8));
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF583u); RECOMP_ABI_CALL(0x000FDD4Au, sub_000FDD4A); /* call 0x000FDD4A */

loc_000FF583: ;
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF589u); RECOMP_ABI_CALL(0x000FF489u, sub_000FF489); /* call 0x000FF489 */

loc_000FF589: ;
    goto loc_000FF62D;

loc_000FF58E: ;
    SET_LO8(ecx, MEM8(esi + 5));
    _fa = (uint32_t)((LO8(eax)) & (LO8(ecx))) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), LO8(ecx) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF5A6; /* je: equal / zero */

loc_000FF595: ;
    PUSH32(esp, MEM32(ebp + 8));
    SET_LO8(eax, ~LO8(eax));
    SET_LO8(eax, LO8(eax) & LO8(ecx));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    ecx = edi;
    MEM8(esi + 5) = LO8(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF5A6u); RECOMP_ABI_CALL(0x000FDD4Au, sub_000FDD4A); /* call 0x000FDD4A */

loc_000FF5A6: ;
    { uint32_t _d = MEM8(esi + 0x3A), _r = _d & ((0xFE) & 0xFFu);
      MEM8(esi + 0x3A) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    PUSH32(esp, 0x10);
    goto loc_000FF5D4;

loc_000FF5AE: ;
    _fa = (uint32_t)((LO8(eax)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF5BA; /* je: equal / zero */

loc_000FF5B2: ;
    SET_LO16(eax, LO16(eax) & ((0xFFFD) & 0xFFFFu));
    _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* and result */
    PUSH32(esp, 0x11);
    goto loc_000FF5D0;

loc_000FF5BA: ;
    _fa = (uint32_t)((LO8(eax)) & (4)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 4 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF5C6; /* je: equal / zero */

loc_000FF5BE: ;
    SET_LO16(eax, LO16(eax) & ((0xFFFB) & 0xFFFFu));
    _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* and result */
    PUSH32(esp, 0x12);
    goto loc_000FF5D0;

loc_000FF5C6: ;
    _fa = (uint32_t)((LO8(eax)) & (8)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 8 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF61E; /* je: equal / zero */

loc_000FF5CA: ;
    SET_LO16(eax, LO16(eax) & ((0xFFF7) & 0xFFFFu));
    _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* and result */
    PUSH32(esp, 0x13);

loc_000FF5D0: ;
    MEM16(esi + 0x3A) = LO16(eax);

loc_000FF5D4: ;
    POP32(esp, ecx);
    MEM16(esi + 0x32) = LO16(ecx);
    SET_LO16(ecx, ZX8(MEM8(esi + 3)));
    eax = esi + 8;
    MEM16(esi + 0x34) = LO16(ecx);
    PUSH32(esp, eax);
    ecx = edi;
    MEM8(eax) = 0x30;
    MEM8(esi + 9) = 0x40;
    MEM32(esi + 0x10) = 0xFFBA1;
    MEM32(esi + 0x14) = edi;
    MEM32(esi + 0x18) = ebx;
    MEM32(esi + 0x20) = ebx;
    MEM32(esi + 0x1C) = ebx;
    MEM8(esi + 0x24) = LO8(ebx);
    MEM8(esi + 0x25) = LO8(ebx);
    MEM8(esi + 0x26) = LO8(ebx);
    MEM8(esi + 0x30) = 0x23;
    MEM8(esi + 0x31) = 1;
    MEM16(esi + 0x36) = LO16(ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF61Cu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FF61C: ;
    goto loc_000FF62D;

loc_000FF61E: ;
    { uint32_t _d = MEM16(esi + 0x3A), _r = _d & ((0) & 0xFFFFu);
      MEM16(esi + 0x3A) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* and result */ }
    PUSH32(esp, edi);
    _fb = (uint32_t)(8) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    esi = esi + 8;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF62Du); RECOMP_ABI_CALL(0x000FFBA1u, sub_000FFBA1); /* call 0x000FFBA1 */

loc_000FF62D: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FF634
 * Original: 0x000FF634 - 0x000FF656 (34 bytes, 9 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF634(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF634: ;
    eax = MEM32(esp + 4);
    ecx = MEM32(esp + 8);
    PUSH32(esp, eax);
    MEM8(eax) = 0x1C;
    MEM8(eax + 1) = 0xC3;
    MEM32(eax + 8) = 0xFF3FA;
    MEM32(eax + 0xC) = ecx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF653u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FF653: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FF656
 * Original: 0x000FF656 - 0x000FF73D (231 bytes, 60 insns)
 * Category: game_input
 * CC: cdecl, 4 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FF656(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FF656: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    ecx = MEM32(ebp + 8);
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF665u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FF665: ;
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ecx (32-bit) */
    PUSH32(esp, 4);
    SET_LO8(edx, 3);
    POP32(esp, esi);
    MEM32(ebp + -4) = 1;
    edi = 0xFF439;
    if (CMP_EQ(_fa, _fb)) goto loc_000FF726; /* je: equal / zero */

loc_000FF680: ;
    SET_LO8(ebx, MEM8(ebp + 0xC));
    _fa = (uint32_t)(MEM8(eax + 2)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax + 2), LO8(ebx) (8-bit) */
    if (CMP_B(_fa, _fb)) goto loc_000FF726; /* jb: below (unsigned <) */

loc_000FF68C: ;
    _fa = (uint32_t)(MEM8(ebp + 0x14)) & 0xFFu; _fb = (uint32_t)(LO8(ecx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebp + 0x14), LO8(ecx) (8-bit) */
    eax = MEM32(ebp + 0x10);
    MEM32(0x1E32F8) = eax;
    if (CMP_EQ(_fa, _fb)) goto loc_000FF6AA; /* je: equal / zero */

loc_000FF699: ;
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    edx++;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    esi = edx;
    edi = 0xFF465;
    MEM32(ebp + -4) = 2;

loc_000FF6AA: ;
    PUSH32(esp, MEM32(ebp + -4));
    SET_LO16(eax, ZX8(LO8(ebx)));
    MEM32(0x1E32D0) = edi;
    edi = MEM32(ebp + 8);
    MEM8(0x1E32C8) = 0x30;
    MEM8(0x1E32C9) = 0x40;
    MEM32(0x1E32D4) = edi;
    MEM32(0x1E32D8) = ecx;
    MEM32(0x1E32E0) = ecx;
    MEM32(0x1E32DC) = ecx;
    MEM8(0x1E32E4) = LO8(ecx);
    MEM8(0x1E32E5) = LO8(ecx);
    MEM8(0x1E32E6) = LO8(ecx);
    MEM8(0x1E32F0) = 0x23;
    MEM8(0x1E32F1) = LO8(edx);
    MEM16(0x1E32F2) = LO16(esi);
    MEM16(0x1E32F4) = LO16(eax);
    MEM16(0x1E32F6) = LO16(ecx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF718u); RECOMP_ABI_CALL(0x000FF3CAu, sub_000FF3CA); /* call 0x000FF3CA */

loc_000FF718: ;
    PUSH32(esp, 0x1E32C8);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF724u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FF724: ;
    goto loc_000FF736;

loc_000FF726: ;
    PUSH32(esp, MEM32(ebp + 0x10));
    ecx = MEM32(ebp + 8);
    PUSH32(esp, 0x80000300u);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF736u); RECOMP_ABI_CALL(0x000FDBDCu, sub_000FDBDC); /* call 0x000FDBDC */

loc_000FF736: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 20; return; /* ret 16 */

}

/**
 * sub_000FF73D
 * Original: 0x000FF73D - 0x000FF76F (50 bytes, 16 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF73D(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF73D: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 8);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF749u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FF749: ;
    edx = MEM32(eax + 0x3C);
    ecx = eax + 8;
    MEM8(ecx) = 0x1C;
    PUSH32(esp, ecx);
    ecx = esi;
    MEM8(eax + 9) = 0x43;
    MEM32(eax + 0x10) = 0xFF634;
    MEM32(eax + 0x14) = esi;
    MEM32(eax + 0x18) = edx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF76Bu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FF76B: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FF76F
 * Original: 0x000FF76F - 0x000FF800 (145 bytes, 49 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF76F(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF76F: ;
    PUSH32(esp, ebx);
    ebx = MEM32(esp + 0xC);
    PUSH32(esp, edi);
    ecx = ebx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF77Cu); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FF77C: ;
    edi = eax;
    SET_LO8(eax, MEM8(edi));
    _fa = (uint32_t)((LO8(eax)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF78C; /* je: equal / zero */

loc_000FF784: ;
    PUSH32(esp, ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF78Au); RECOMP_ABI_CALL(0x000FF73Du, sub_000FF73D); /* call 0x000FF73D */

loc_000FF78A: ;
    goto loc_000FF7FB;

loc_000FF78C: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0x10);
    _fa = (uint32_t)(MEM32(esi + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 4), 0 (32-bit) */
    ecx = ebx;
    if (CMP_GE(_fas, _fbs)) goto loc_000FF7A4; /* jge: greater or equal (signed >=) */

loc_000FF799: ;
    SET_LO8(eax, LO8(eax) | ((8) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */
    MEM8(edi) = LO8(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF7A2u); RECOMP_ABI_CALL(0x000FDDC1u, sub_000FDDC1); /* call 0x000FDDC1 */

loc_000FF7A2: ;
    goto loc_000FF7FA;

loc_000FF7A4: ;
    { uint32_t _d = MEM32(esi + 8), _r = _d & 0;
      MEM32(esi + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM8(esi) = 0x18;
    MEM8(esi + 1) = 5;
    eax = MEM32(edi + 0x3C);
    PUSH32(esp, esi);
    MEM32(esi + 0x10) = eax;
    MEM32(esi + 0x14) = 4;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF7C2u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FF7C2: ;
    MEM8(esi) = 0x28;
    MEM8(esi + 1) = 0x41;
    MEM32(esi + 8) = 0xFF906;
    MEM32(esi + 0xC) = ebx;
    eax = MEM32(edi + 0x3C);
    MEM32(esi + 0x10) = eax;
    eax = edi + 0x38;
    MEM32(esi + 0x18) = eax;
    eax = ZX8(MEM8(edi + 7));
    { uint32_t _d = MEM8(esi + 0x1E), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x1E) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    PUSH32(esp, esi);
    ecx = ebx;
    MEM32(esi + 0x14) = eax;
    MEM8(esi + 0x1C) = 2;
    MEM8(esi + 0x1D) = 1;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF7FAu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FF7FA: ;
    POP32(esp, esi);

loc_000FF7FB: ;
    POP32(esp, edi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FF800
 * Original: 0x000FF800 - 0x000FF85B (91 bytes, 31 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF800(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF800: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF80Cu); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FF80C: ;
    SET_LO8(ecx, MEM8(eax));
    _fa = (uint32_t)((LO8(ecx)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(ecx), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF81B; /* je: equal / zero */

loc_000FF813: ;
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF819u); RECOMP_ABI_CALL(0x000FF73Du, sub_000FF73D); /* call 0x000FF73D */

loc_000FF819: ;
    goto loc_000FF857;

loc_000FF81B: ;
    edx = MEM32(esp + 8);
    _fa = (uint32_t)(MEM32(edx + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(edx + 4), 0 (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FF831; /* jl: less (signed <) */

loc_000FF825: ;
    { uint32_t _d = MEM8(eax + 6), _r = _d & ((0) & 0xFFu);
      MEM8(eax + 6) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF82Fu); RECOMP_ABI_CALL(0x000FF4E6u, sub_000FF4E6); /* call 0x000FF4E6 */

loc_000FF82F: ;
    goto loc_000FF857;

loc_000FF831: ;
    { uint32_t _r = MEM8(eax + 6) + 1;
      MEM8(eax + 6) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    _fa = (uint32_t)(MEM8(eax + 6)) & 0xFFu; _fb = (uint32_t)(3) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax + 6), 3 (8-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_000FF848; /* jbe: below or equal (unsigned <=) */

loc_000FF83A: ;
    SET_LO8(ecx, LO8(ecx) | ((8) & 0xFFu));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */
    MEM8(eax) = LO8(ecx);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF846u); RECOMP_ABI_CALL(0x000FDDC1u, sub_000FDDC1); /* call 0x000FDDC1 */

loc_000FF846: ;
    goto loc_000FF857;

loc_000FF848: ;
    PUSH32(esp, edx);
    ecx = esi;
    MEM32(edx + 0x14) = 4;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF857u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FF857: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FF85B
 * Original: 0x000FF85B - 0x000FF8B6 (91 bytes, 31 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF85B(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF85B: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF867u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FF867: ;
    SET_LO8(ecx, MEM8(eax));
    _fa = (uint32_t)((LO8(ecx)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(ecx), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF876; /* je: equal / zero */

loc_000FF86E: ;
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF874u); RECOMP_ABI_CALL(0x000FF73Du, sub_000FF73D); /* call 0x000FF73D */

loc_000FF874: ;
    goto loc_000FF8B2;

loc_000FF876: ;
    edx = MEM32(esp + 8);
    _fa = (uint32_t)(MEM32(edx + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(edx + 4), 0 (32-bit) */
    if (CMP_GE(_fas, _fbs)) goto loc_000FF8A8; /* jge: greater or equal (signed >=) */

loc_000FF880: ;
    { uint32_t _r = MEM8(eax + 6) + 1;
      MEM8(eax + 6) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    _fa = (uint32_t)(MEM8(eax + 6)) & 0xFFu; _fb = (uint32_t)(3) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax + 6), 3 (8-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_000FF897; /* jbe: below or equal (unsigned <=) */

loc_000FF889: ;
    SET_LO8(ecx, LO8(ecx) | ((8) & 0xFFu));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */
    MEM8(eax) = LO8(ecx);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF895u); RECOMP_ABI_CALL(0x000FDDC1u, sub_000FDDC1); /* call 0x000FDDC1 */

loc_000FF895: ;
    goto loc_000FF8B2;

loc_000FF897: ;
    PUSH32(esp, edx);
    ecx = esi;
    MEM32(edx + 0x14) = 4;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF8A6u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FF8A6: ;
    goto loc_000FF8B2;

loc_000FF8A8: ;
    { uint32_t _d = MEM8(eax + 6), _r = _d & ((0) & 0xFFu);
      MEM8(eax + 6) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF8B2u); RECOMP_ABI_CALL(0x000FFAD8u, sub_000FFAD8); /* call 0x000FFAD8 */

loc_000FF8B2: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FF8B6
 * Original: 0x000FF8B6 - 0x000FF906 (80 bytes, 33 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FF8B6(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FF8B6: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    ecx = MEM32(ebp + 8);
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF8C4u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FF8C4: ;
    esi = eax;
    { uint32_t _d = MEM8(esi), _r = _d | ((2) & 0xFFu);
      MEM8(esi) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ebx++;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    MEM8(ebp + -4) = LO8(ebx);

loc_000FF8CF: ;
    _fa = (uint32_t)((MEM8(esi + 5)) & (LO8(ebx))) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 5), LO8(ebx) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF8E6; /* je: equal / zero */

loc_000FF8D4: ;
    PUSH32(esp, MEM32(ebp + -4));
    ecx = MEM32(ebp + 8);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF8DFu); RECOMP_ABI_CALL(0x000FDD4Au, sub_000FDD4A); /* call 0x000FDD4A */

loc_000FF8DF: ;
    SET_LO8(eax, LO8(ebx));
    SET_LO8(eax, ~LO8(eax));
    { uint32_t _d = MEM8(esi + 5), _r = _d & LO8(eax);
      MEM8(esi + 5) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }

loc_000FF8E6: ;
    ebx = (uint32_t)(ebx) << ((1) & 31u);
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    { uint32_t _r = MEM8(ebp + -4) + 1;
      MEM8(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    SET_LO8(eax, MEM8(ebp + -4));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(MEM8(esi + 2)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), MEM8(esi + 2) (8-bit) */
    if (CMP_BE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FF8F1u); goto loc_000FF8CF; } /* jbe: below or equal (unsigned <=) */

loc_000FF8F3: ;
    _fa = (uint32_t)((MEM8(esi)) & (8)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi), 8 (8-bit) */
    POP32(esp, esi);
    POP32(esp, ebx);
    if (CMP_EQ(_fa, _fb)) goto loc_000FF902; /* je: equal / zero */

loc_000FF8FA: ;
    PUSH32(esp, MEM32(ebp + 8));
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF902u); RECOMP_ABI_CALL(0x000FF73Du, sub_000FF73D); /* call 0x000FF73D */

loc_000FF902: ;
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FF906
 * Original: 0x000FF906 - 0x000FF9AD (167 bytes, 57 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF906(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF906: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = MEM32(esp + 0x10);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF913u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FF913: ;
    SET_LO8(ebx, MEM8(eax));
    _fa = (uint32_t)((LO8(ebx)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(ebx), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF925; /* je: equal / zero */

loc_000FF91A: ;
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF920u); RECOMP_ABI_CALL(0x000FF73Du, sub_000FF73D); /* call 0x000FF73D */

loc_000FF920: ;
    goto loc_000FF9A8;

loc_000FF925: ;
    ecx = MEM32(esp + 0xC);
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(ecx + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ecx + 4), edx (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_000FF94D; /* jl: less (signed <) */

loc_000FF930: ;
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(ecx, MEM8(eax + 2));
    MEM8(eax + 6) = LO8(edx);
    SET_LO8(edx, 1);
    PUSH32(esp, esi);
    ecx++;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    { uint32_t _c = ((LO8(ecx)) & 31u);
      SET_LO8(edx, (uint32_t)(LO8(edx)) << _c);
      if (_c) { _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */ } }
    SET_LO8(edx, LO8(edx) - 1);
    _fa = (uint32_t)(LO8(edx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */
    { uint32_t _s = MEM8(eax + 0x38);
      SET_LO8(edx, LO8(edx) & _s);
      _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM8(eax + 4) = LO8(edx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF94Bu); RECOMP_ABI_CALL(0x000FFAD8u, sub_000FFAD8); /* call 0x000FFAD8 */

loc_000FF94B: ;
    goto loc_000FF9A8;

loc_000FF94D: ;
    { uint32_t _r = MEM8(eax + 6) + 1;
      MEM8(eax + 6) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    _fa = (uint32_t)(MEM8(eax + 6)) & 0xFFu; _fb = (uint32_t)(3) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax + 6), 3 (8-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_000FF964; /* jbe: below or equal (unsigned <=) */

loc_000FF956: ;
    SET_LO8(ebx, LO8(ebx) | ((8) & 0xFFu));
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */
    ecx = esi;
    MEM8(eax) = LO8(ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF962u); RECOMP_ABI_CALL(0x000FDDC1u, sub_000FDDC1); /* call 0x000FDDC1 */

loc_000FF962: ;
    goto loc_000FF9A8;

loc_000FF964: ;
    MEM8(ecx) = 0x30;
    MEM8(ecx + 1) = 0x40;
    MEM32(ecx + 8) = 0xFF76F;
    MEM32(ecx + 0xC) = esi;
    MEM32(ecx + 0x10) = edx;
    MEM32(ecx + 0x18) = edx;
    MEM32(ecx + 0x14) = edx;
    MEM8(ecx + 0x1C) = LO8(edx);
    MEM8(ecx + 0x1D) = LO8(edx);
    MEM8(ecx + 0x1E) = LO8(edx);
    MEM8(ecx + 0x28) = 2;
    MEM8(ecx + 0x29) = 1;
    MEM16(ecx + 0x2A) = LO16(edx);
    SET_LO16(eax, ZX8(MEM8(eax + 1)));
    MEM16(ecx + 0x2C) = LO16(eax);
    MEM16(ecx + 0x2E) = LO16(edx);
    PUSH32(esp, ecx);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF9A8u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FF9A8: ;
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FF9AD
 * Original: 0x000FF9AD - 0x000FFA6D (192 bytes, 64 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FF9AD(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FF9AD: ;
    PUSH32(esp, edi);
    edi = MEM32(esp + 0xC);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF9B9u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FF9B9: ;
    SET_LO8(ecx, MEM8(eax));
    _fa = (uint32_t)((LO8(ecx)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(ecx), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FF9CB; /* je: equal / zero */

loc_000FF9C0: ;
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF9C6u); RECOMP_ABI_CALL(0x000FF73Du, sub_000FF73D); /* call 0x000FF73D */

loc_000FF9C6: ;
    goto loc_000FFA69;

loc_000FF9CB: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(esi + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 4), edx (32-bit) */
    if (CMP_GE(_fas, _fbs)) goto loc_000FF9FF; /* jge: greater or equal (signed >=) */

loc_000FF9D7: ;
    { uint32_t _r = MEM8(eax + 6) + 1;
      MEM8(eax + 6) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    _fa = (uint32_t)(MEM8(eax + 6)) & 0xFFu; _fb = (uint32_t)(3) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax + 6), 3 (8-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_000FF9EE; /* jbe: below or equal (unsigned <=) */

loc_000FF9E0: ;
    SET_LO8(ecx, LO8(ecx) | ((8) & 0xFFu));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */
    MEM8(eax) = LO8(ecx);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF9ECu); RECOMP_ABI_CALL(0x000FDDC1u, sub_000FDDC1); /* call 0x000FDDC1 */

loc_000FF9EC: ;
    goto loc_000FFA68;

loc_000FF9EE: ;
    MEM32(esi + 0x14) = 4;
    PUSH32(esp, esi);

loc_000FF9F6: ;
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FF9FDu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FF9FD: ;
    goto loc_000FFA68;

loc_000FF9FF: ;
    SET_LO16(ecx, MEM16(eax + 0x3A));
    _fa = (uint32_t)((LO8(ecx)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(ecx), 1 (8-bit) */
    MEM8(eax + 6) = LO8(edx);
    if (CMP_EQ(_fa, _fb)) goto loc_000FFA14; /* je: equal / zero */

loc_000FFA0B: ;
    esi = 0; /* xor self */
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO16(ecx, LO16(ecx) & ((0xFFFE) & 0xFFFFu));
    _fa = (uint32_t)(LO16(ecx)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* and result */
    goto loc_000FFA21;

loc_000FFA14: ;
    _fa = (uint32_t)((LO8(ecx)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(ecx), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FFA62; /* je: equal / zero */

loc_000FFA19: ;
    esi = 0; /* xor self */
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    esi++;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    SET_LO16(ecx, LO16(ecx) & ((0xFFFD) & 0xFFFFu));
    _fa = (uint32_t)(LO16(ecx)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* and result */

loc_000FFA21: ;
    MEM16(eax + 0x3A) = LO16(ecx);
    ecx = eax + 8;
    MEM8(ecx) = 0x30;
    MEM8(eax + 9) = 0x40;
    MEM32(eax + 0x10) = 0xFF85B;
    MEM32(eax + 0x14) = edi;
    MEM32(eax + 0x18) = edx;
    MEM32(eax + 0x20) = edx;
    MEM32(eax + 0x1C) = edx;
    MEM8(eax + 0x24) = LO8(edx);
    MEM8(eax + 0x25) = LO8(edx);
    MEM8(eax + 0x26) = LO8(edx);
    MEM8(eax + 0x30) = 0x20;
    MEM8(eax + 0x31) = 1;
    MEM16(eax + 0x32) = LO16(esi);
    MEM16(eax + 0x34) = LO16(edx);
    MEM16(eax + 0x36) = LO16(edx);
    PUSH32(esp, ecx);
    { RECOMP_BACK_EDGE(0x000FFA60u); goto loc_000FF9F6; }

loc_000FFA62: ;
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFA68u); RECOMP_ABI_CALL(0x000FFAD8u, sub_000FFAD8); /* call 0x000FFAD8 */

loc_000FFA68: ;
    POP32(esp, esi);

loc_000FFA69: ;
    POP32(esp, edi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FFA6D
 * Original: 0x000FFA6D - 0x000FFAD8 (107 bytes, 33 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FFA6D(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FFA6D: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFA79u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FFA79: ;
    SET_LO8(ecx, MEM8(eax + 3));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fb = (uint32_t)(MEM8(eax + 2)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ecx), MEM8(eax + 2) (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FFAB8; /* jne: not equal / not zero */

loc_000FFA81: ;
    ecx = MEM32(eax + 0x3C);
    { uint32_t _d = MEM8(eax + 3), _r = _d & ((0) & 0xFFu);
      MEM8(eax + 3) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(eax + 0x26), _r = _d & ((0) & 0xFFu);
      MEM8(eax + 0x26) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM32(eax + 0x18) = ecx;
    ecx = eax + 0x38;
    MEM32(eax + 0x20) = ecx;
    ecx = ZX8(MEM8(eax + 7));
    MEM8(eax + 8) = 0x28;
    MEM8(eax + 9) = 0x41;
    MEM32(eax + 0x10) = 0xFF906;
    MEM32(eax + 0x14) = esi;
    MEM32(eax + 0x1C) = ecx;
    MEM8(eax + 0x24) = 2;
    MEM8(eax + 0x25) = 1;
    goto loc_000FFAC9;

loc_000FFAB8: ;
    edx = MEM32(esp + 8);
    SET_LO8(ecx, LO8(ecx) + 1);
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    MEM8(eax + 3) = LO8(ecx);
    SET_LO16(ecx, ZX8(LO8(ecx)));
    MEM16(edx + 0x2C) = LO16(ecx);

loc_000FFAC9: ;
    _fb = (uint32_t)(8) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 8;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFAD4u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FFAD4: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FFAD8
 * Original: 0x000FFAD8 - 0x000FFBA1 (201 bytes, 70 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FFAD8(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FFAD8: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = MEM32(ebp + 8);
    PUSH32(esp, edi);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFAE8u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FFAE8: ;
    SET_LO8(ebx, MEM8(eax + 4));
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(ecx, 1);
    MEM8(eax + 3) = LO8(edx);
    MEM8(ebp + 0xB) = LO8(ebx);

loc_000FFAF5: ;
    _fa = (uint32_t)((MEM8(ebp + 0xB)) & (LO8(ecx))) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ebp + 0xB), LO8(ecx) (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_000FFB09; /* jne: not equal / not zero */

loc_000FFAFA: ;
    { uint32_t _r = MEM8(eax + 3) + 1;
      MEM8(eax + 3) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    SET_LO8(ebx, MEM8(eax + 3));
    SET_LO8(ecx, (uint32_t)(LO8(ecx)) << ((1) & 31u));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(MEM8(eax + 2)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), MEM8(eax + 2) (8-bit) */
    if (CMP_BE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FFB05u); goto loc_000FFAF5; } /* jbe: below or equal (unsigned <=) */

loc_000FFB07: ;
    goto loc_000FFB11;

loc_000FFB09: ;
    SET_LO8(ecx, ~LO8(ecx));
    { uint32_t _s = MEM8(eax + 4);
      SET_LO8(ecx, LO8(ecx) & _s);
      _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM8(eax + 4) = LO8(ecx);

loc_000FFB11: ;
    SET_LO8(ebx, MEM8(eax + 3));
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(MEM8(eax + 2)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), MEM8(eax + 2) (8-bit) */
    MEM8(eax + 0x26) = LO8(edx);
    ecx = eax + 8;
    if (CMP_BE(_fa, _fb)) goto loc_000FFB43; /* jbe: below or equal (unsigned <=) */

loc_000FFB1F: ;
    edi = MEM32(eax + 0x3C);
    MEM32(eax + 0x18) = edi;
    edi = eax + 0x38;
    MEM32(eax + 0x20) = edi;
    edi = ZX8(MEM8(eax + 7));
    MEM8(ecx) = 0x28;
    MEM8(eax + 9) = 0x41;
    MEM32(eax + 0x10) = 0xFF906;
    MEM8(eax + 0x25) = 1;
    goto loc_000FFB88;

loc_000FFB43: ;
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(LO8(edx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), LO8(edx) (8-bit) */
    edi = eax + 0x38;
    PUSH32(esp, 4);
    MEM32(eax + 0x20) = edi;
    POP32(esp, edi);
    MEM16(eax + 0x32) = LO16(edx);
    MEM8(eax + 0x31) = LO8(edx);
    MEM8(eax + 0x25) = LO8(edx);
    MEM32(eax + 0x18) = edx;
    MEM8(eax + 9) = 0x40;
    MEM8(ecx) = 0x30;
    MEM16(eax + 0x36) = LO16(edi);
    if (CMP_NE(_fa, _fb)) goto loc_000FFB75; /* jne: not equal / not zero */

loc_000FFB68: ;
    MEM32(eax + 0x10) = 0xFF9AD;
    MEM8(eax + 0x30) = 0xA0;
    goto loc_000FFB84;

loc_000FFB75: ;
    MEM32(eax + 0x10) = 0xFF800;
    MEM8(eax + 0x30) = 0xA3;
    SET_LO16(edx, ZX8(LO8(ebx)));

loc_000FFB84: ;
    MEM16(eax + 0x34) = LO16(edx);

loc_000FFB88: ;
    PUSH32(esp, ecx);
    ecx = esi;
    MEM32(eax + 0x14) = esi;
    MEM32(eax + 0x1C) = edi;
    MEM8(eax + 0x24) = 2;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFB9Au); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FFB9A: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FFBA1
 * Original: 0x000FFBA1 - 0x000FFBD1 (48 bytes, 16 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FFBA1(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FFBA1: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFBADu); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FFBAD: ;
    _fa = (uint32_t)((MEM8(eax)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(eax), 2 (8-bit) */
    PUSH32(esp, esi);
    if (CMP_EQ(_fa, _fb)) goto loc_000FFBBA; /* je: equal / zero */

loc_000FFBB3: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFBB8u); RECOMP_ABI_CALL(0x000FF73Du, sub_000FF73D); /* call 0x000FF73D */

loc_000FFBB8: ;
    goto loc_000FFBCD;

loc_000FFBBA: ;
    _fa = (uint32_t)(MEM16(eax + 0x3A)) & 0xFFFFu; _fb = (uint32_t)(0) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp MEM16(eax + 0x3A), 0 (16-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FFBC8; /* je: equal / zero */

loc_000FFBC1: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFBC6u); RECOMP_ABI_CALL(0x000FF4E6u, sub_000FF4E6); /* call 0x000FF4E6 */

loc_000FFBC6: ;
    goto loc_000FFBCD;

loc_000FFBC8: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFBCDu); RECOMP_ABI_CALL(0x000FFAD8u, sub_000FFAD8); /* call 0x000FFAD8 */

loc_000FFBCD: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FFBD1
 * Original: 0x000FFBD1 - 0x000FFC51 (128 bytes, 45 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FFBD1(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FFBD1: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = MEM32(esp + 0x14);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFBDFu); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FFBDF: ;
    esi = eax;
    { uint32_t _d = MEM8(esi + 0x3A), _r = _d & ((0xFE) & 0xFFu);
      MEM8(esi + 0x3A) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(eax, MEM8(esi + 3));
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(ecx, LO8(eax));
    SET_LO8(ebx, 1);
    PUSH32(esp, 5);
    PUSH32(esp, eax);
    ecx--;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    { uint32_t _c = ((LO8(ecx)) & 31u);
      SET_LO8(ebx, (uint32_t)(LO8(ebx)) << _c);
      if (_c) { _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */ } }
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFBFDu); RECOMP_ABI_CALL(0x000FD99Bu, sub_000FD99B); /* call 0x000FD99B */

loc_000FFBFD: ;
    SET_LO16(edx, ZX8(MEM8(esi + 3)));
    { uint32_t _d = MEM8(esi + 5), _r = _d | LO8(ebx);
      MEM8(esi + 5) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax = esi + 8;
    MEM32(esi + 0x18) = ecx;
    MEM32(esi + 0x20) = ecx;
    MEM32(esi + 0x1C) = ecx;
    MEM8(esi + 0x24) = LO8(ecx);
    MEM8(esi + 0x25) = LO8(ecx);
    MEM8(esi + 0x26) = LO8(ecx);
    MEM16(esi + 0x36) = LO16(ecx);
    PUSH32(esp, eax);
    ecx = edi;
    MEM8(eax) = 0x30;
    MEM8(esi + 9) = 0x40;
    MEM32(esi + 0x10) = 0xFFBA1;
    MEM32(esi + 0x14) = edi;
    MEM8(esi + 0x30) = 0x23;
    MEM8(esi + 0x31) = 1;
    MEM16(esi + 0x32) = 0x10;
    MEM16(esi + 0x34) = LO16(edx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFC4Bu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FFC4B: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FFC51
 * Original: 0x000FFC51 - 0x000FFCE7 (150 bytes, 48 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FFC51(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FFC51: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = MEM32(esp + 0x14);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFC5Fu); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FFC5F: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E3300);
    esi = eax;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FFC6Cu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FFC66u); } /* indirect call */
    }

loc_000FFC6C: ;
    eax = MEM32(esp + 0x10);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(eax + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax + 4), ebx (32-bit) */
    if (CMP_GE(_fas, _fbs)) goto loc_000FFC7F; /* jge: greater or equal (signed >=) */

loc_000FFC77: ;
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFC7Du); RECOMP_ABI_CALL(0x000FF73Du, sub_000FF73D); /* call 0x000FF73D */

loc_000FFC7D: ;
    goto loc_000FFCE1;

loc_000FFC7F: ;
    SET_LO8(eax, MEM8(0x1E329A));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(7) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 7 (8-bit) */
    MEM8(esi + 2) = LO8(eax);
    if (CMP_BE(_fa, _fb)) goto loc_000FFC8F; /* jbe: below or equal (unsigned <=) */

loc_000FFC8B: ;
    MEM8(esi + 2) = 7;

loc_000FFC8F: ;
    PUSH32(esp, ebx);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFC97u); RECOMP_ABI_CALL(0x000FDF9Fu, sub_000FDF9F); /* call 0x000FDF9F */

loc_000FFC97: ;
    eax = esi + 8;
    PUSH32(esp, eax);
    ecx = edi;
    MEM8(esi + 3) = 1;
    MEM8(eax) = 0x30;
    MEM8(esi + 9) = 0x40;
    MEM32(esi + 0x10) = 0xFFA6D;
    MEM32(esi + 0x14) = edi;
    MEM32(esi + 0x18) = ebx;
    MEM32(esi + 0x20) = ebx;
    MEM32(esi + 0x1C) = ebx;
    MEM8(esi + 0x24) = LO8(ebx);
    MEM8(esi + 0x25) = LO8(ebx);
    MEM8(esi + 0x26) = LO8(ebx);
    MEM8(esi + 0x30) = 0x23;
    MEM8(esi + 0x31) = 3;
    MEM16(esi + 0x32) = 8;
    MEM16(esi + 0x34) = 1;
    MEM16(esi + 0x36) = LO16(ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFCE1u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FFCE1: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FFCE7
 * Original: 0x000FFCE7 - 0x000FFD63 (124 bytes, 37 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FFCE7(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FFCE7: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, esi);
    PUSH32(esp, 0x1E3300);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FFCF3u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FFCEDu); } /* indirect call */
    }

loc_000FFCF3: ;
    esi = MEM32(esp + 8);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(esi + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 4), eax (32-bit) */
    if (CMP_GE(_fas, _fbs)) goto loc_000FFD09; /* jge: greater or equal (signed >=) */

loc_000FFCFE: ;
    PUSH32(esp, MEM32(esp + 0xC));
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFD07u); RECOMP_ABI_CALL(0x000FF73Du, sub_000FF73D); /* call 0x000FF73D */

loc_000FFD07: ;
    goto loc_000FFD5F;

loc_000FFD09: ;
    PUSH32(esp, edi);
    edi = MEM32(esp + 0x10);
    PUSH32(esp, 8);
    POP32(esp, ecx);
    PUSH32(esp, eax);
    MEM8(esi) = 0x30;
    MEM8(esi + 1) = 0x40;
    MEM32(esi + 8) = 0xFFC51;
    MEM32(esi + 0xC) = edi;
    MEM32(esi + 0x10) = eax;
    MEM32(esi + 0x18) = 0x1E3298;
    MEM32(esi + 0x14) = ecx;
    MEM8(esi + 0x1C) = 2;
    MEM8(esi + 0x1D) = 1;
    MEM8(esi + 0x1E) = LO8(eax);
    MEM8(esi + 0x28) = 0xA0;
    MEM8(esi + 0x29) = 6;
    MEM16(esi + 0x2A) = 0x2900;
    MEM16(esi + 0x2C) = LO16(eax);
    MEM16(esi + 0x2E) = LO16(ecx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFD56u); RECOMP_ABI_CALL(0x000FF3CAu, sub_000FF3CA); /* call 0x000FF3CA */

loc_000FFD56: ;
    PUSH32(esp, esi);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFD5Eu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FFD5E: ;
    POP32(esp, edi);

loc_000FFD5F: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FFD63
 * Original: 0x000FFD63 - 0x000FFE4F (236 bytes, 77 insns)
 * Category: game_input
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FFD63(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FFD63: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    ecx = MEM32(ebp + 0xC);
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFD71u); RECOMP_ABI_CALL(0x000FC76Cu, sub_000FC76C); /* call 0x000FC76C */

loc_000FFD71: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x1E3300);
    edi = eax;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x000FFD7Eu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FFD78u); } /* indirect call */
    }

loc_000FFD7E: ;
    esi = MEM32(ebp + 8);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(esi + 4)) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 4), ebx (32-bit) */
    if (CMP_GE(_fas, _fbs)) goto loc_000FFD96; /* jge: greater or equal (signed >=) */

loc_000FFD88: ;
    PUSH32(esp, MEM32(ebp + 0xC));
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFD91u); RECOMP_ABI_CALL(0x000FF634u, sub_000FF634); /* call 0x000FF634 */

loc_000FFD91: ;
    goto loc_000FFE48;

loc_000FFD96: ;
    eax = 0x1E3298;
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */

loc_000FFD9D: ;
    eax = ZX8(MEM8(eax));
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    eax = ecx + 0x1E3298;
    _fa = (uint32_t)(MEM8(eax + 1)) & 0xFFu; _fb = (uint32_t)(5) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(eax + 1), 5 (8-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FFDACu); goto loc_000FFD9D; } /* jne: not equal / not zero */

loc_000FFDAE: ;
    _fa = (uint32_t)(MEM16(eax + 4)) & 0xFFFFu; _fb = (uint32_t)(4) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp MEM16(eax + 4), 4 (16-bit) */
    if (CMP_A(_fa, _fb)) goto loc_000FFDBD; /* ja: above (unsigned >) */

loc_000FFDB5: ;
    SET_LO8(ecx, MEM8(eax + 4));
    MEM8(edi + 7) = LO8(ecx);
    goto loc_000FFDC1;

loc_000FFDBD: ;
    MEM8(edi + 7) = 4;

loc_000FFDC1: ;
    SET_LO8(ecx, MEM8(eax + 2));
    MEM8(edi + 1) = LO8(ecx);
    MEM8(esi) = 0x20;
    MEM8(esi + 1) = 2;
    MEM32(esi + 8) = ebx;
    SET_LO8(ecx, MEM8(eax + 2));
    MEM8(esi + 0x15) = LO8(ecx);
    SET_LO8(eax, MEM8(eax + 3));
    ecx = MEM32(ebp + 0xC);
    SET_LO8(eax, LO8(eax) & ((3) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    MEM8(esi + 0x16) = LO8(eax);
    MEM8(esi + 0x17) = 0x10;
    SET_LO16(eax, ZX8(MEM8(edi + 7)));
    PUSH32(esp, esi);
    MEM16(esi + 0x1C) = LO16(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFDF5u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FFDF5: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_L(_fas, _fbs)) { RECOMP_BACK_EDGE(0x000FFDF7u); goto loc_000FFD88; } /* jl: less (signed <) */

loc_000FFDF9: ;
    eax = MEM32(esi + 0x10);
    MEM32(edi + 0x3C) = eax;
    edi = MEM32(ebp + 0xC);
    PUSH32(esp, ebx);
    MEM8(esi) = 0x30;
    MEM8(esi + 1) = 0x40;
    MEM32(esi + 8) = 0xFFCE7;
    MEM32(esi + 0xC) = edi;
    MEM32(esi + 0x10) = ebx;
    MEM32(esi + 0x18) = ebx;
    MEM32(esi + 0x14) = ebx;
    MEM8(esi + 0x1C) = LO8(ebx);
    MEM8(esi + 0x1D) = LO8(ebx);
    MEM8(esi + 0x1E) = LO8(ebx);
    MEM8(esi + 0x28) = LO8(ebx);
    MEM8(esi + 0x29) = 9;
    MEM16(esi + 0x2A) = 1;
    MEM16(esi + 0x2C) = LO16(ebx);
    MEM16(esi + 0x2E) = LO16(ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFE40u); RECOMP_ABI_CALL(0x000FF3CAu, sub_000FF3CA); /* call 0x000FF3CA */

loc_000FFE40: ;
    PUSH32(esp, esi);
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFE48u); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FFE48: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_000FFE4F
 * Original: 0x000FFE4F - 0x000FFF35 (230 bytes, 72 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FFE4F(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FFE4F: ;
    SET_LO16(eax, MEM16(0x1E334A));
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    esi = 0; /* xor self */
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fb = (uint32_t)(MEM16(0x1E3348)) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp LO16(eax), MEM16(0x1E3348) (16-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_000FFF22; /* jae: above or equal (unsigned >=) */

loc_000FFE68: ;
    _fa = (uint32_t)((MEM8(0x1E334C)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(0x1E334C), 1 (8-bit) */
    eax = 0x1E334C;
    if (CMP_EQ(_fa, _fb)) goto loc_000FFE81; /* je: equal / zero */

loc_000FFE76: ;
    ecx = eax;

loc_000FFE78: ;
    _fb = (uint32_t)(0x40) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + 0x40;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    esi++;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    _fa = (uint32_t)((MEM8(ecx)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ecx), 1 (8-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FFE7Fu); goto loc_000FFE78; } /* jne: not equal / not zero */

loc_000FFE81: ;
    { uint32_t _r = MEM16(0x1E334A) + 1;
      MEM16(0x1E334A) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu;
      _fas = (int32_t)(int16_t)(_fa); _fb = (_fa == 0x8000u); /* inc result/SF/OF; CF unchanged */ }
    PUSH32(esp, ebp);
    ebp = MEM32(esp + 0x10);
    esi = (uint32_t)(esi) << ((6) & 31u);
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    PUSH32(esp, edi);
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    esi = esi + eax;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, esi);
    ecx = ebp;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFE9Bu); RECOMP_ABI_CALL(0x000FC770u, sub_000FC770); /* call 0x000FC770 */

loc_000FFE9B: ;
    SET_LO8(eax, MEM8(esi));
    SET_LO8(eax, LO8(eax) & ((0xF5) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    edi = esi + 8;
    SET_LO8(eax, LO8(eax) | ((1) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */
    PUSH32(esp, edi);
    ecx = ebp;
    MEM8(esi) = LO8(eax);
    MEM8(esi + 5) = LO8(ebx);
    MEM8(esi + 6) = LO8(ebx);
    MEM8(edi) = 0x20;
    MEM8(esi + 9) = 0x82;
    MEM32(esi + 0x10) = ebx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFEBEu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FFEBE: ;
    PUSH32(esp, 0x30);
    POP32(esp, eax);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, ebp);
    PUSH32(esp, 0xFF376);
    PUSH32(esp, 0x1E3328);
    MEM8(edi) = LO8(eax);
    MEM8(esi + 9) = 0x40;
    MEM32(esi + 0x10) = 0xFFD63;
    MEM32(esi + 0x14) = ebp;
    MEM32(esi + 0x18) = ebx;
    MEM32(esi + 0x20) = 0x1E3298;
    MEM32(esi + 0x1C) = eax;
    MEM8(esi + 0x24) = 2;
    MEM8(esi + 0x25) = 1;
    MEM8(esi + 0x26) = LO8(ebx);
    MEM8(esi + 0x30) = 0x80;
    MEM8(esi + 0x31) = 6;
    MEM16(esi + 0x32) = 0x200;
    MEM16(esi + 0x34) = LO16(ebx);
    MEM16(esi + 0x36) = LO16(eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019F0); PUSH32(esp, 0x000FFF10u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x000FFF0Au); } /* indirect call */
    }

loc_000FFF10: ;
    PUSH32(esp, ebx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFF16u); RECOMP_ABI_CALL(0x000FF3CAu, sub_000FF3CA); /* call 0x000FF3CA */

loc_000FFF16: ;
    PUSH32(esp, edi);
    ecx = ebp;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFF1Eu); RECOMP_ABI_CALL(0x000FCB13u, sub_000FCB13); /* call 0x000FCB13 */

loc_000FFF1E: ;
    POP32(esp, edi);
    POP32(esp, ebp);
    goto loc_000FFF30;

loc_000FFF22: ;
    ecx = MEM32(esp + 0xC);
    PUSH32(esp, 0x80000100u);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFF30u); RECOMP_ABI_CALL(0x000FDF9Fu, sub_000FDF9F); /* call 0x000FDF9F */

loc_000FFF30: ;
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_000FFF35
 * Original: 0x000FFF35 - 0x000FFFC4 (143 bytes, 56 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_000FFF35(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_000FFF35: ;
    PUSH32(esp, ecx);
    PUSH32(esp, ebx);
    PUSH32(esp, ebp);
    PUSH32(esp, esi);
    esi = ecx;
    _fa = (uint32_t)(MEM8(esi + 0x460)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(esi + 0x460), 0 (8-bit) */
    ebp = edx;
    SET_LO8(ebx, 1);
    if (CMP_BE(_fa, _fb)) goto loc_000FFFBF; /* jbe: below or equal (unsigned <=) */

loc_000FFF48: ;
    MEM8(esp + 0xC) = LO8(ebx);
    PUSH32(esp, edi);

loc_000FFF4D: ;
    SET_LO16(eax, ZX8(LO8(ebx)));
    _fa = (uint32_t)((MEM16(ebp)) & (LO16(eax))) & 0xFFFFu; _fb = (uint32_t)(0) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* test MEM16(ebp), LO16(eax) (16-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FFFAA; /* je: equal / zero */

loc_000FFF57: ;
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO16(ecx, MEM16(ebp + 2));
    ecx = ecx & eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(LO16(ecx)) & 0xFFFFu; _fb = (uint32_t)(0) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp LO16(ecx), 0 (16-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FFF8C; /* je: equal / zero */

loc_000FFF64: ;
    ecx = esi + 0x461;
    SET_LO8(eax, MEM8(ecx));
    _fa = (uint32_t)((LO8(ebx)) & (LO8(eax))) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(ebx), LO8(eax) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FFF7C; /* je: equal / zero */

loc_000FFF70: ;
    PUSH32(esp, MEM32(esp + 0x10));
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFF7Au); RECOMP_ABI_CALL(0x000FDE87u, sub_000FDE87); /* call 0x000FDE87 */

loc_000FFF7A: ;
    goto loc_000FFF80;

loc_000FFF7C: ;
    SET_LO8(eax, LO8(eax) | LO8(ebx));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */
    MEM8(ecx) = LO8(eax);

loc_000FFF80: ;
    PUSH32(esp, MEM32(esp + 0x10));
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFF8Au); RECOMP_ABI_CALL(0x000FDB65u, sub_000FDB65); /* call 0x000FDB65 */

loc_000FFF8A: ;
    goto loc_000FFFAA;

loc_000FFF8C: ;
    edi = esi + 0x461;
    SET_LO8(eax, MEM8(edi));
    _fa = (uint32_t)((LO8(ebx)) & (LO8(eax))) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(ebx), LO8(eax) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_000FFFAA; /* je: equal / zero */

loc_000FFF98: ;
    PUSH32(esp, MEM32(esp + 0x10));
    SET_LO8(ecx, LO8(ebx));
    SET_LO8(ecx, ~LO8(ecx));
    SET_LO8(ecx, LO8(ecx) & LO8(eax));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    PUSH32(esp, esi);
    MEM8(edi) = LO8(ecx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x000FFFAAu); RECOMP_ABI_CALL(0x000FDE87u, sub_000FDE87); /* call 0x000FDE87 */

loc_000FFFAA: ;
    { uint32_t _r = MEM8(esp + 0x10) + 1;
      MEM8(esp + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    SET_LO8(eax, MEM8(esp + 0x10));
    SET_LO8(ebx, (uint32_t)(LO8(ebx)) << ((1) & 31u));
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    SET_LO8(eax, LO8(eax) - 1);
    _fa = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(MEM8(esi + 0x460)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), MEM8(esi + 0x460) (8-bit) */
    if (CMP_B(_fa, _fb)) { RECOMP_BACK_EDGE(0x000FFFBCu); goto loc_000FFF4D; } /* jb: below (unsigned <) */

loc_000FFFBE: ;
    POP32(esp, edi);

loc_000FFFBF: ;
    POP32(esp, esi);
    POP32(esp, ebp);
    POP32(esp, ebx);
    POP32(esp, ecx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_000FFFC4
 * Original: 0x000FFFC4 - 0x00100011 (77 bytes, 25 insns)
 * CC: cdecl, 4 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_000FFFC4(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_000FFFC4: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    eax = MEM32(ebp + 8);
    ecx = MEM32(ebp + 0x10);
    edx = MEM32(ebp + 0xC);
    MEM32(eax + 0x470) = ecx;
    ecx = MEM32(ebp + 0x14);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, esi);
    MEM32(eax + 0x474) = ecx;
    ecx = MEM32(eax);
    MEM16(ebp + 8) = 0x10;
    esi = MEM32(ebp + 8);
    MEM32(ecx + edx * 4 + 0x50) = esi;
    esi = eax + 0x4A0;
    PUSH32(esp, esi);
    edx = edx | 0xFFFFFFFFu;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    PUSH32(esp, edx);
    ecx = 0xFFF0BDC0u;
    PUSH32(esp, ecx);
    _fb = (uint32_t)(0x478) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x478;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019D8); PUSH32(esp, 0x0010000Cu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100006u); } /* indirect call */
    }

loc_0010000C: ;
    POP32(esp, esi);
    POP32(esp, ebp);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 20; return; /* ret 16 */

}

/**
 * sub_00100011
 * Original: 0x00100011 - 0x0010002E (29 bytes, 11 insns)
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_00100011(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */

loc_00100011: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    eax = MEM32(ebp + 8);
    eax = MEM32(eax);
    ecx = MEM32(ebp + 0xC);
    MEM16(ebp + -4) = 1;
    edx = MEM32(ebp + -4);
    MEM32(eax + ecx * 4 + 0x50) = edx;
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_0010002E
 * Original: 0x0010002E - 0x00100059 (43 bytes, 15 insns)
 * CC: cdecl, 4 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_0010002E(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_0010002E: ;
    ecx = MEM32(esp + 8);
    eax = ecx + 0x470;
    edx = MEM32(eax);
    _fb = (uint32_t)(0x474) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + 0x474;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    PUSH32(esp, esi);
    esi = MEM32(ecx);
    if (CMP_EQ(_fa, _fb)) goto loc_00100055; /* je: equal / zero */

loc_00100047: ;
    { uint32_t _d = MEM32(eax), _r = _d & 0;
      MEM32(eax) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _d = MEM32(ecx), _r = _d & 0;
      MEM32(ecx) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, esi);
    PUSH32(esp, 0x80000600u);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = edx; PUSH32(esp, 0x00100055u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100053u); } /* indirect call */
    }

loc_00100055: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 20; return; /* ret 16 */

}

/**
 * sub_00100042
 * Original: 0x00100042 - 0x00100059 (23 bytes, 10 insns)
 * CC: cdecl, 4 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00100042(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_00100042: ;
    PUSH32(esp, esi);
    esi = MEM32(ecx);
    if ((g_eflags & 0x40u) /* eflags */) goto loc_00100055; /* je: equal / zero */

loc_00100047: ;
    { uint32_t _d = MEM32(eax), _r = _d & 0;
      MEM32(eax) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _d = MEM32(ecx), _r = _d & 0;
      MEM32(ecx) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, esi);
    PUSH32(esp, 0x80000600u);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = edx; PUSH32(esp, 0x00100055u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100053u); } /* indirect call */
    }

loc_00100055: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 20; return; /* ret 16 */

}

/**
 * sub_00100047
 * Original: 0x00100047 - 0x00100059 (18 bytes, 7 insns)
 * CC: cdecl, 4 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00100047(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_00100047: ;
    { uint32_t _d = MEM32(eax), _r = _d & 0;
      MEM32(eax) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _d = MEM32(ecx), _r = _d & 0;
      MEM32(ecx) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, esi);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x80000600u);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = edx; PUSH32(esp, 0x00100055u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100053u); } /* indirect call */
    }

loc_00100055: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 20; return; /* ret 16 */

}

/**
 * sub_0010004A
 * Original: 0x0010004A - 0x00100059 (15 bytes, 6 insns)
 * CC: cdecl, 4 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_0010004A(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_0010004A: ;
    { uint32_t _d = MEM32(ecx), _r = _d & 0;
      MEM32(ecx) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, esi);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x80000600u);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = edx; PUSH32(esp, 0x00100055u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100053u); } /* indirect call */
    }

loc_00100055: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 20; return; /* ret 16 */

}

/**
 * sub_0010004D
 * Original: 0x0010004D - 0x00100059 (12 bytes, 5 insns)
 * CC: cdecl, 4 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_0010004D(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_0010004D: ;
    PUSH32(esp, esi);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0x80000600u);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = edx; PUSH32(esp, 0x00100055u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100053u); } /* indirect call */
    }

loc_00100055: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 20; return; /* ret 16 */

}

/**
 * sub_00100056
 * Original: 0x00100056 - 0x00100059 (3 bytes, 1 insns)
 * CC: cdecl, 4 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00100056(void)
{

loc_00100056: ;
    esp += 20; return; /* ret 16 */

}

/**
 * sub_00100059
 * Original: 0x00100059 - 0x00100118 (191 bytes, 64 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_00100059(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_00100059: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x1C) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x1C;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    PUSH32(esp, esi);
    esi = ecx;
    eax = MEM32(esi);
    edx = ZX8(MEM8(esi + 0x460));
    ecx = eax + 0x54;
    eax = MEM32(ecx);
    PUSH32(esp, edi);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    edi = ebp + -8;
    MEM32(edi) = eax; edi += RECOMP_DF_STEP(4); /* stosd */
    MEM32(ebp + -12) = 1;
    if (CMP_BE(_fa, _fb)) goto loc_0010010A; /* jbe: below or equal (unsigned <=) */

loc_00100086: ;
    MEM32(ebp + -16) = ecx;
    MEM32(ebp + -20) = edx;
    PUSH32(esp, ebx);

loc_0010008D: ;
    edi = MEM32(ecx);
    MEM32(ebp + -4) = edi;
    _fa = (uint32_t)((MEM8(ebp + -2)) & (0x10)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ebp + -2), 0x10 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001000D7; /* je: equal / zero */

loc_00100098: ;
    ecx = MEM32(esi + 0x474);
    ebx = esi + 0x470;
    eax = MEM32(ebx);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    MEM32(ebp + -28) = eax;
    MEM32(ebp + -24) = ecx;
    if (CMP_EQ(_fa, _fb)) goto loc_001000D7; /* je: equal / zero */

loc_001000B0: ;
    eax = esi + 0x478;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A20); PUSH32(esp, 0x001000BDu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x001000B7u); } /* indirect call */
    }

loc_001000BD: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, MEM32(ebp + -24));
    { uint32_t _d = MEM32(ebx), _r = _d & 0;
      MEM32(ebx) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _d = MEM32(esi + 0x474), _r = _d & 0;
      MEM32(esi + 0x474) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    edi = edi & 0x200;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    edi = (uint32_t)(edi) << ((0xF) & 31u);
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    PUSH32(esp, edi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(ebp + -28); PUSH32(esp, 0x001000D7u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x001000D4u); } /* indirect call */
    }

loc_001000D7: ;
    _fa = (uint32_t)((MEM8(ebp + -2)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ebp + -2), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001000EE; /* je: equal / zero */

loc_001000DD: ;
    eax = MEM32(ebp + -12);
    { uint32_t _d = MEM16(ebp + -8), _r = _d | LO16(eax);
      MEM16(ebp + -8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* or result */ }
    _fa = (uint32_t)((MEM8(ebp + -4)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ebp + -4), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001000EE; /* je: equal / zero */

loc_001000EA: ;
    { uint32_t _d = MEM16(ebp + -6), _r = _d | LO16(eax);
      MEM16(ebp + -6) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* or result */ }

loc_001000EE: ;
    { uint32_t _d = MEM16(ebp + -4), _r = _d & ((0) & 0xFFFFu);
      MEM16(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* and result */ }
    ecx = MEM32(ebp + -16);
    eax = MEM32(ebp + -4);
    { uint32_t _d = MEM32(ebp + -12), _r = (uint32_t)(_d) << ((1) & 31u);
      MEM32(ebp + -12) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */ }
    MEM32(ecx) = eax;
    _fb = (uint32_t)(4) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + 4;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    { uint32_t _r = MEM32(ebp + -20) - 1;
      MEM32(ebp + -20) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu;
      _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */ }
    MEM32(ebp + -16) = ecx;
    if ((_fa != 0)) { RECOMP_BACK_EDGE(0x00100107u); goto loc_0010008D; } /* jne: not equal / not zero */

loc_00100109: ;
    POP32(esp, ebx);

loc_0010010A: ;
    edx = ebp + -8;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100114u); RECOMP_ABI_CALL(0x000FFF35u, sub_000FFF35); /* call 0x000FFF35 */

loc_00100114: ;
    POP32(esp, edi);
    POP32(esp, esi);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_00100118
 * Original: 0x00100118 - 0x00100135 (29 bytes, 7 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00100118(void)
{
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_00100118: ;
    eax = MEM32(esp + 4);
    { uint32_t _d = MEM32(eax + 8), _r = _d | 0xFFFFFFFFu;
      MEM32(eax + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */ }
    { uint32_t _d = MEM8(eax + 0x1F), _r = _d | ((0xFF) & 0xFFu);
      MEM8(eax + 0x1F) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    ecx = MEM32(0x1F38AC);
    MEM32(eax + 0x14) = ecx;
    MEM32(0x1F38AC) = eax;
    esp += 8; return; /* ret 4 */

}

/**
 * sub_00100135
 * Original: 0x00100135 - 0x00100172 (61 bytes, 23 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00100135(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_00100135: ;
    _fa = (uint32_t)(MEM8(edx + 0x11)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edx + 0x11), 0 (8-bit) */
    eax = MEM32(ecx);
    PUSH32(esp, esi);
    if (CMP_NE(_fa, _fb)) goto loc_00100149; /* jne: not equal / not zero */

loc_0010013E: ;
    esi = ecx + 0x40C;
    _fb = (uint32_t)(0x20) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x20;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    goto loc_00100152;

loc_00100149: ;
    esi = ecx + 0x410;
    _fb = (uint32_t)(0x28) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x28;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */

loc_00100152: ;
    ecx = MEM32(esi);
    MEM32(edx + 0x18) = ecx;
    MEM32(esi) = edx;
    ecx = MEM32(edx + 0x18);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0 (32-bit) */
    POP32(esp, esi);
    if (CMP_NE(_fa, _fb)) goto loc_00100166; /* jne: not equal / not zero */

loc_00100161: ;
    { uint32_t _d = MEM32(edx + 0xC), _r = _d & ecx;
      MEM32(edx + 0xC) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    goto loc_0010016C;

loc_00100166: ;
    ecx = MEM32(ecx + 0x14);
    MEM32(edx + 0xC) = ecx;

loc_0010016C: ;
    ecx = MEM32(edx + 0x14);
    MEM32(eax) = ecx;
    esp += 4; return; /* ret */

}

/**
 * sub_00100172
 * Original: 0x00100172 - 0x001001C2 (80 bytes, 33 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00100172(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_00100172: ;
    _fa = (uint32_t)(MEM8(edx + 0x11)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edx + 0x11), 0 (8-bit) */
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    if (CMP_NE(_fa, _fb)) goto loc_00100187; /* jne: not equal / not zero */

loc_0010017A: ;
    esi = ecx + 0x40C;
    ecx = MEM32(ecx);
    _fb = (uint32_t)(0x20) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + 0x20;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    goto loc_00100192;

loc_00100187: ;
    esi = ecx + 0x410;
    ecx = MEM32(ecx);
    _fb = (uint32_t)(0x28) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + 0x28;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */

loc_00100192: ;
    eax = MEM32(esi);
    edi = 0; /* xor self */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */

loc_00100196: ;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, eax (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001001A3; /* je: equal / zero */

loc_0010019A: ;
    edi = eax;
    eax = MEM32(eax + 0x18);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x001001A1u); goto loc_00100196; } /* jne: not equal / not zero */

loc_001001A3: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001001B5; /* je: equal / zero */

loc_001001A7: ;
    ecx = MEM32(eax + 0x18);
    MEM32(edi + 0x18) = ecx;
    eax = MEM32(eax + 0xC);
    MEM32(edi + 0xC) = eax;
    goto loc_001001BF;

loc_001001B5: ;
    edx = MEM32(eax + 0x18);
    MEM32(esi) = edx;
    eax = MEM32(eax + 0xC);
    MEM32(ecx) = eax;

loc_001001BF: ;
    POP32(esp, edi);
    POP32(esp, esi);
    esp += 4; return; /* ret */

}

/**
 * sub_001001C2
 * Original: 0x001001C2 - 0x001001D8 (22 bytes, 12 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_001001C2(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_001001C2: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0 (32-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_001001D7; /* jbe: below or equal (unsigned <=) */

loc_001001C8: ;
    PUSH32(esp, esi);

loc_001001C9: ;
    esi = edx;
    esi = esi & 1;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    edx = (uint32_t)(edx) >> ((1) & 31u);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    ecx--;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    eax = esi + eax * 2;
    if ((_fa != 0)) { RECOMP_BACK_EDGE(0x001001D4u); goto loc_001001C9; } /* jne: not equal / not zero */

loc_001001D6: ;
    POP32(esp, esi);

loc_001001D7: ;
    esp += 4; return; /* ret */

}

/**
 * sub_001001D8
 * Original: 0x001001D8 - 0x0010024F (119 bytes, 50 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_001001D8(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_001001D8: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    PUSH32(esp, esi);
    esi = ecx;
    SET_LO8(ecx, MEM8(ebp + 8));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fb = (uint32_t)(0x20) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ecx), 0x20 (8-bit) */
    PUSH32(esp, edi);
    edi = edx;
    if (CMP_B(_fa, _fb)) goto loc_00100200; /* jb: below (unsigned <) */

loc_001001EA: ;
    edx = ZX8(LO8(ecx));
    PUSH32(esp, 5);
    _fb = (uint32_t)(0x20) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    edx = edx - 0x20;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    POP32(esp, ecx);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001001F8u); RECOMP_ABI_CALL(0x001001C2u, sub_001001C2); /* call 0x001001C2 */

loc_001001F8: ;
    ecx = MEM32(esi + 8);
    MEM32(ecx + eax * 4) = edi;
    goto loc_00100249;

loc_00100200: ;
    { uint32_t _d = MEM8(ebp + 0xB), _r = _d & ((0) & 0xFFu);
      MEM8(ebp + 0xB) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    SET_LO8(eax, LO8(ecx));
    SET_LO8(eax, (uint32_t)(LO8(eax)) << ((1) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    PUSH32(esp, ebx);
    SET_LO8(eax, LO8(eax) + 1);
    _fa = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    SET_LO8(ebx, LO8(ecx));
    MEM8(ebp + -4) = LO8(eax);
    SET_LO8(ebx, (uint32_t)(LO8(ebx)) << ((1) & 31u));
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */

loc_00100212: ;
    eax = ZX8(LO8(eax));
    eax = (uint32_t)(eax) << ((4) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    eax = eax + esi + 0xC;
    _fa = (uint32_t)(MEM32(eax + 8)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax + 8), 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_00100230; /* jne: not equal / not zero */

loc_00100222: ;
    PUSH32(esp, MEM32(ebp + -4));
    edx = edi;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x0010022Eu); RECOMP_ABI_CALL(0x001001D8u, sub_001001D8); /* call 0x001001D8 */

loc_0010022E: ;
    goto loc_00100236;

loc_00100230: ;
    eax = MEM32(eax + 0xC);
    MEM32(eax + 0xC) = edi;

loc_00100236: ;
    SET_LO8(eax, LO8(ebx));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    MEM8(ebp + -4) = LO8(eax);
    if (CMP_EQ(_fa, _fb)) goto loc_00100248; /* je: equal / zero */

loc_0010023F: ;
    { uint32_t _r = MEM8(ebp + 0xB) + 1;
      MEM8(ebp + 0xB) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    _fa = (uint32_t)(MEM8(ebp + 0xB)) & 0xFFu; _fb = (uint32_t)(2) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebp + 0xB), 2 (8-bit) */
    if (CMP_B(_fa, _fb)) { RECOMP_BACK_EDGE(0x00100246u); goto loc_00100212; } /* jb: below (unsigned <) */

loc_00100248: ;
    POP32(esp, ebx);

loc_00100249: ;
    POP32(esp, edi);
    POP32(esp, esi);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_0010024F
 * Original: 0x0010024F - 0x0010042B (476 bytes, 172 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_0010024F(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_0010024F: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x10) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x10;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = edx;
    _fa = (uint32_t)(MEM8(esi + 0x11)) & 0xFFu; _fb = (uint32_t)(3) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(esi + 0x11), 3 (8-bit) */
    PUSH32(esp, edi);
    if (CMP_NE(_fa, _fb)) goto loc_001002B3; /* jne: not equal / not zero */

loc_00100260: ;
    SET_LO8(eax, 0x20);
    _fa = (uint32_t)(MEM8(esi + 0x13)) & 0xFFu; _fb = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(esi + 0x13), LO8(eax) (8-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_00100270; /* jae: above or equal (unsigned >=) */

loc_00100267: ;
    SET_LO8(edx, MEM8(esi + 0x13));

loc_0010026A: ;
    SET_LO8(eax, (uint32_t)(LO8(eax)) >> ((1) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(LO8(edx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), LO8(edx) (8-bit) */
    if (CMP_A(_fa, _fb)) { RECOMP_BACK_EDGE(0x0010026Eu); goto loc_0010026A; } /* ja: above (unsigned >) */

loc_00100270: ;
    SET_LO8(ebx, LO8(eax));
    SET_LO8(ebx, (uint32_t)(LO8(ebx)) << ((1) & 31u));
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    SET_LO8(ebx, LO8(ebx) - 1);
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), LO8(ebx) (8-bit) */
    edi = 0x2EE0;
    MEM8(ebp + -1) = LO8(eax);
    if (CMP_A(_fa, _fb)) goto loc_001002BF; /* ja: above (unsigned >) */

loc_00100282: ;
    eax = ZX8(LO8(eax));
    eax = (uint32_t)(eax) << ((4) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    edx = eax + ecx + 0x10;

loc_0010028C: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO16(eax, MEM16(edx + -2));
    { uint32_t _s = MEM16(edx + 2);
      _fb = (uint32_t)(_s) & 0xFFFFu; _fbs = (int32_t)(int16_t)(_fb); /* add source, before the write */
      SET_LO16(eax, LO16(eax) + _s);
      _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* add result */ }
    { uint32_t _s = MEM16(edx);
      _fb = (uint32_t)(_s) & 0xFFFFu; _fbs = (int32_t)(int16_t)(_fb); /* add source, before the write */
      SET_LO16(eax, LO16(eax) + _s);
      _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* add result */ }
    _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fb = (uint32_t)(LO16(edi)) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp LO16(eax), LO16(edi) (16-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_001002A6; /* jae: above or equal (unsigned >=) */

loc_0010029E: ;
    edi = eax;
    SET_LO8(eax, MEM8(ebp + -1));
    MEM8(ebp + -5) = LO8(eax);

loc_001002A6: ;
    { uint32_t _r = MEM8(ebp + -1) + 1;
      MEM8(ebp + -1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    _fb = (uint32_t)(0x10) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edx = edx + 0x10;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(MEM8(ebp + -1)) & 0xFFu; _fb = (uint32_t)(LO8(ebx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebp + -1), LO8(ebx) (8-bit) */
    if (CMP_BE(_fa, _fb)) { RECOMP_BACK_EDGE(0x001002AFu); goto loc_0010028C; } /* jbe: below or equal (unsigned <=) */

loc_001002B1: ;
    goto loc_001002BF;

loc_001002B3: ;
    SET_LO16(edi, MEM16(ecx + 0x10));
    { uint32_t _s = MEM16(ecx + 0xE);
      _fb = (uint32_t)(_s) & 0xFFFFu; _fbs = (int32_t)(int16_t)(_fb); /* add source, before the write */
      SET_LO16(edi, LO16(edi) + _s);
      _fa = (uint32_t)(LO16(edi)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* add result */ }
    { uint32_t _d = MEM8(ebp + -5), _r = _d & ((0) & 0xFFu);
      MEM8(ebp + -5) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }

loc_001002BF: ;
    SET_LO16(eax, MEM16(esi + 0x22));
    edi = ZX16(LO16(edi));
    edx = ZX16(LO16(eax));
    _fb = (uint32_t)(edi) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edx = edx + edi;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    edi = ZX16(MEM16(ecx + 0x414));
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(edi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, edi (32-bit) */
    if (CMP_LE(_fas, _fbs)) goto loc_001002E0; /* jle: less or equal (signed <=) */

loc_001002D6: ;
    eax = 0x80000800u;
    goto loc_00100426;

loc_001002E0: ;
    SET_LO8(edx, MEM8(ebp + -5));
    edi = ZX8(LO8(edx));
    edi = (uint32_t)(edi) << ((4) & 31u);
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    edi = edi + ecx + 0xC;
    MEM8(esi + 0x12) = LO8(edx);
    { uint32_t _d = MEM16(edi + 2), _r = _d + LO16(eax);
      _fb = (uint32_t)(LO16(eax)) & 0xFFFFu; _fbs = (int32_t)(int16_t)(_fb); /* add source, before the write */
      MEM16(edi + 2) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* add result */ }
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(edx), 0 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_001002FF; /* jne: not equal / not zero */

loc_001002F8: ;
    SET_LO8(eax, 1);
    MEM8(ebp + -1) = LO8(eax);
    goto loc_00100310;

loc_001002FF: ;
    SET_LO8(eax, LO8(edx));
    SET_LO8(eax, (uint32_t)(LO8(eax)) << ((1) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    MEM8(ebp + -1) = LO8(eax);
    SET_LO8(eax, LO8(edx));
    SET_LO8(eax, (uint32_t)(LO8(eax)) << ((1) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    SET_LO8(eax, LO8(eax) + 1);
    _fa = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0x40) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0x40 (8-bit) */
    if (CMP_A(_fa, _fb)) goto loc_00100350; /* ja: above (unsigned >) */

loc_00100310: ;
    _fa = (uint32_t)(MEM8(ebp + -1)) & 0xFFu; _fb = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebp + -1), LO8(eax) (8-bit) */
    if (CMP_A(_fa, _fb)) goto loc_00100342; /* ja: above (unsigned >) */

loc_00100315: ;
    edx = ZX8(MEM8(ebp + -1));
    edx = (uint32_t)(edx) << ((4) & 31u);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    edx = edx + ecx + 0x12;
    MEM32(ebp + -16) = edx;
    SET_LO8(edx, LO8(eax));
    { uint32_t _s = MEM8(ebp + -1);
      _fb = (uint32_t)(_s) & 0xFFu; _fbs = (int32_t)(int8_t)(_fb); /* sub source, before the write */
      SET_LO8(edx, LO8(edx) - _s);
      _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* sub result */ }
    SET_LO8(edx, LO8(edx) + 1);
    _fa = (uint32_t)(LO8(edx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    edx = ZX8(LO8(edx));
    MEM32(ebp + -12) = edx;
    edx = MEM32(ebp + -16);

loc_00100333: ;
    SET_LO16(ebx, MEM16(esi + 0x22));
    { uint32_t _d = MEM16(edx), _r = _d + LO16(ebx);
      _fb = (uint32_t)(LO16(ebx)) & 0xFFFFu; _fbs = (int32_t)(int16_t)(_fb); /* add source, before the write */
      MEM16(edx) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* add result */ }
    _fb = (uint32_t)(0x10) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edx = edx + 0x10;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    { uint32_t _r = MEM32(ebp + -12) - 1;
      MEM32(ebp + -12) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu;
      _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */ }
    if ((_fa != 0)) { RECOMP_BACK_EDGE(0x00100340u); goto loc_00100333; } /* jne: not equal / not zero */

loc_00100342: ;
    { uint32_t _d = MEM8(ebp + -1), _r = (uint32_t)(_d) << ((1) & 31u);
      MEM8(ebp + -1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */ }
    SET_LO8(eax, (uint32_t)(LO8(eax)) << ((1) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    SET_LO8(eax, LO8(eax) + 1);
    _fa = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0x40) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0x40 (8-bit) */
    if (CMP_BE(_fa, _fb)) { RECOMP_BACK_EDGE(0x0010034Bu); goto loc_00100310; } /* jbe: below or equal (unsigned <=) */

loc_0010034D: ;
    SET_LO8(edx, MEM8(ebp + -5));

loc_00100350: ;
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(edx), 1 (8-bit) */
    MEM8(ebp + -1) = LO8(edx);
    if (CMP_BE(_fa, _fb)) goto loc_001003B9; /* jbe: below or equal (unsigned <=) */

loc_00100358: ;
    SET_LO8(eax, MEM8(ebp + -1));
    edx = ZX8(MEM8(ebp + -1));
    SET_LO8(eax, LO8(eax) ^ ((1) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    eax = ZX8(LO8(eax));
    edx = (uint32_t)(edx) << ((4) & 31u);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    edx = edx + ecx + 0xC;
    eax = (uint32_t)(eax) << ((4) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    ebx = 0; /* xor self */
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO16(ebx, MEM16(edx + 4));
    SET_LO16(edx, MEM16(edx + 2));
    eax = eax + ecx + 0xC;
    MEM16(ebp + -12) = LO16(edx);
    edx = ZX16(MEM16(eax + 4));
    eax = ZX16(MEM16(eax + 2));
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edx = edx + eax;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    eax = ZX16(MEM16(ebp + -12));
    MEM32(ebp + -16) = ebx;
    ebx = ZX16(LO16(ebx));
    _fb = (uint32_t)(ebx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + ebx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, edx (32-bit) */
    if (CMP_LE(_fas, _fbs)) goto loc_001003B9; /* jle: less or equal (signed <=) */

loc_0010039A: ;
    SET_LO8(eax, MEM8(ebp + -1));
    ebx = MEM32(ebp + -16);
    edx = MEM32(ebp + -12);
    SET_LO8(eax, (uint32_t)(LO8(eax)) >> ((1) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    _fb = (uint32_t)(ebx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edx = edx + ebx;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    ebx = ZX8(LO8(eax));
    ebx = (uint32_t)(ebx) << ((4) & 31u);
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 1 (8-bit) */
    MEM16(ebx + ecx + 0x10) = LO16(edx);
    MEM8(ebp + -1) = LO8(eax);
    if (CMP_A(_fa, _fb)) { RECOMP_BACK_EDGE(0x001003B7u); goto loc_00100358; } /* ja: above (unsigned >) */

loc_001003B9: ;
    _fa = (uint32_t)(MEM8(ebp + -1)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebp + -1), 1 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_001003CB; /* jne: not equal / not zero */

loc_001003BF: ;
    SET_LO16(eax, MEM16(ecx + 0x20));
    { uint32_t _s = MEM16(ecx + 0x1E);
      _fb = (uint32_t)(_s) & 0xFFFFu; _fbs = (int32_t)(int16_t)(_fb); /* add source, before the write */
      SET_LO16(eax, LO16(eax) + _s);
      _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* add result */ }
    MEM16(ecx + 0x10) = LO16(eax);

loc_001003CB: ;
    eax = MEM32(edi + 8);
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, edx (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_0010040A; /* jne: not equal / not zero */

loc_001003D4: ;
    SET_LO8(eax, MEM8(ebp + -5));
    goto loc_001003DD;

loc_001003D9: ;
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001003EB; /* je: equal / zero */

loc_001003DD: ;
    SET_LO8(eax, (uint32_t)(LO8(eax)) >> ((1) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    ebx = ZX8(LO8(eax));
    ebx = (uint32_t)(ebx) << ((4) & 31u);
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    _fa = (uint32_t)(MEM32(ebx + ecx + 0x14)) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebx + ecx + 0x14), edx (32-bit) */
    if (CMP_EQ(_fa, _fb)) { RECOMP_BACK_EDGE(0x001003E9u); goto loc_001003D9; } /* je: equal / zero */

loc_001003EB: ;
    eax = ZX8(LO8(eax));
    eax = (uint32_t)(eax) << ((4) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    eax = MEM32(eax + ecx + 0x14);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, edx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001003FF; /* je: equal / zero */

loc_001003F9: ;
    eax = MEM32(eax + 0x14);
    MEM32(esi + 0xC) = eax;

loc_001003FF: ;
    MEM32(edi + 8) = esi;
    MEM32(edi + 0xC) = esi;
    MEM32(esi + 0x18) = edx;
    goto loc_00100419;

loc_0010040A: ;
    MEM32(esi + 0x18) = eax;
    MEM32(edi + 8) = esi;
    eax = MEM32(esi + 0x18);
    eax = MEM32(eax + 0x14);
    MEM32(esi + 0xC) = eax;

loc_00100419: ;
    PUSH32(esp, MEM32(ebp + -5));
    edx = MEM32(esi + 0x14);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100424u); RECOMP_ABI_CALL(0x001001D8u, sub_001001D8); /* call 0x001001D8 */

loc_00100424: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */

loc_00100426: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_0010042B
 * Original: 0x0010042B - 0x001005A4 (377 bytes, 138 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_0010042B(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_0010042B: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x14) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x14;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    SET_LO16(eax, MEM16(edx + 0x22));
    { uint32_t _d = MEM32(ebp + -4), _r = _d & 0;
      MEM32(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, ebx);
    SET_LO8(ebx, MEM8(edx + 0x12));
    MEM16(ebp + -16) = LO16(eax);
    eax = ZX8(LO8(ebx));
    PUSH32(esp, esi);
    eax = (uint32_t)(eax) << ((4) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    esi = ecx;
    PUSH32(esp, edi);
    edi = eax + esi + 0xC;
    eax = MEM32(edi + 8);
    MEM32(ebp + -20) = edx;
    MEM8(ebp + -12) = LO8(ebx);

loc_00100458: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, edx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100466; /* je: equal / zero */

loc_0010045C: ;
    MEM32(ebp + -4) = eax;
    eax = MEM32(eax + 0x18);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x00100464u); goto loc_00100458; } /* jne: not equal / not zero */

loc_00100466: ;
    ecx = MEM32(eax + 0x18);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_001004A1; /* jne: not equal / not zero */

loc_0010046D: ;
    ecx = MEM32(ebp + -4);
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), 0 (8-bit) */
    MEM32(edi + 0xC) = ecx;
    MEM32(ebp + -8) = edx;
    if (CMP_EQ(_fa, _fb)) goto loc_001004A9; /* je: equal / zero */

loc_0010047C: ;
    SET_LO8(edx, LO8(ebx));
    goto loc_00100484;

loc_00100480: ;
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(edx), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100493; /* je: equal / zero */

loc_00100484: ;
    SET_LO8(edx, (uint32_t)(LO8(edx)) >> ((1) & 31u));
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    ecx = ZX8(LO8(edx));
    ecx = (uint32_t)(ecx) << ((4) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    _fa = (uint32_t)(MEM32(ecx + esi + 0x14)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ecx + esi + 0x14), 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) { RECOMP_BACK_EDGE(0x00100491u); goto loc_00100480; } /* je: equal / zero */

loc_00100493: ;
    ecx = ZX8(LO8(edx));
    ecx = (uint32_t)(ecx) << ((4) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    ecx = MEM32(ecx + esi + 0x14);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001004A6; /* je: equal / zero */

loc_001004A1: ;
    edx = MEM32(ecx + 0x14);
    goto loc_001004A9;

loc_001004A6: ;
    edx = MEM32(ebp + -8);

loc_001004A9: ;
    ecx = MEM32(ebp + -4);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0 (32-bit) */
    eax = MEM32(eax + 0x18);
    if (CMP_NE(_fa, _fb)) goto loc_001004C2; /* jne: not equal / not zero */

loc_001004B3: ;
    PUSH32(esp, MEM32(ebp + -12));
    ecx = esi;
    MEM32(edi + 8) = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001004C0u); RECOMP_ABI_CALL(0x001001D8u, sub_001001D8); /* call 0x001001D8 */

loc_001004C0: ;
    goto loc_001004C8;

loc_001004C2: ;
    MEM32(ecx + 0x18) = eax;
    MEM32(ecx + 0xC) = edx;

loc_001004C8: ;
    SET_LO16(eax, MEM16(ebp + -16));
    { uint32_t _d = MEM16(edi + 2), _r = _d - LO16(eax);
      _fb = (uint32_t)(LO16(eax)) & 0xFFFFu; _fbs = (int32_t)(int16_t)(_fb); /* sub source, before the write */
      MEM16(edi + 2) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* sub result */ }
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), 0 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_0010059B; /* jne: not equal / not zero */

loc_001004D8: ;
    SET_LO8(eax, 1);
    SET_LO8(ecx, LO8(eax));

loc_001004DC: ;
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fb = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ecx), LO8(eax) (8-bit) */
    if (CMP_A(_fa, _fb)) goto loc_00100508; /* ja: above (unsigned >) */

loc_001004E0: ;
    edx = ZX8(LO8(ecx));
    edx = (uint32_t)(edx) << ((4) & 31u);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    edi = edx + esi + 0x12;
    SET_LO8(edx, LO8(eax));
    _fb = (uint32_t)(LO8(ecx)) & 0xFFu; _fbs = (int32_t)(int8_t)(_fb); /* sub source, before the write */
    SET_LO8(edx, LO8(edx) - LO8(ecx));
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* sub result */
    SET_LO8(edx, LO8(edx) + 1);
    _fa = (uint32_t)(LO8(edx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    edx = ZX8(LO8(edx));
    MEM32(ebp + -4) = edx;

loc_001004F6: ;
    edx = MEM32(ebp + -20);
    SET_LO16(edx, MEM16(edx + 0x22));
    { uint32_t _d = MEM16(edi), _r = _d - LO16(edx);
      _fb = (uint32_t)(LO16(edx)) & 0xFFFFu; _fbs = (int32_t)(int16_t)(_fb); /* sub source, before the write */
      MEM16(edi) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* sub result */ }
    _fb = (uint32_t)(0x10) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edi = edi + 0x10;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    { uint32_t _r = MEM32(ebp + -4) - 1;
      MEM32(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu;
      _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */ }
    if ((_fa != 0)) { RECOMP_BACK_EDGE(0x00100506u); goto loc_001004F6; } /* jne: not equal / not zero */

loc_00100508: ;
    SET_LO8(eax, (uint32_t)(LO8(eax)) << ((1) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    SET_LO8(ecx, (uint32_t)(LO8(ecx)) << ((1) & 31u));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    SET_LO8(eax, LO8(eax) + 1);
    _fa = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0x40) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0x40 (8-bit) */
    if (CMP_BE(_fa, _fb)) { RECOMP_BACK_EDGE(0x00100510u); goto loc_001004DC; } /* jbe: below or equal (unsigned <=) */

loc_00100512: ;
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), 1 (8-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_00100588; /* jbe: below or equal (unsigned <=) */

loc_00100517: ;
    SET_LO8(edx, LO8(ebx));
    SET_LO8(edx, LO8(edx) ^ ((1) & 0xFFu));
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    ecx = ZX8(LO8(edx));
    ecx = (uint32_t)(ecx) << ((4) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    ecx = ecx + esi + 0xC;
    edi = ZX16(MEM16(ecx + 4));
    ecx = ZX16(MEM16(ecx + 2));
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edi = edi + ecx;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    ecx = ZX8(LO8(ebx));
    ecx = (uint32_t)(ecx) << ((4) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    MEM32(ebp + -4) = edi;
    ecx = ecx + esi + 0xC;
    edi = ZX16(MEM16(ecx + 4));
    ecx = ZX16(MEM16(ecx + 2));
    SET_LO8(eax, LO8(ebx));
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edi = edi + ecx;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    SET_LO8(eax, (uint32_t)(LO8(eax)) >> ((1) & 31u));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* shift result */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(ebp + -4)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, MEM32(ebp + -4) (32-bit) */
    if (CMP_G(_fas, _fbs)) goto loc_00100562; /* jg: greater (signed >) */

loc_00100550: ;
    ecx = ZX8(LO8(eax));
    ecx = (uint32_t)(ecx) << ((4) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    ecx = ZX16(MEM16(ecx + esi + 0x10));
    _fa = (uint32_t)(MEM32(ebp + -4)) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + -4), ecx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100585; /* je: equal / zero */

loc_00100560: ;
    SET_LO8(ebx, LO8(edx));

loc_00100562: ;
    ecx = ZX8(LO8(ebx));
    ecx = (uint32_t)(ecx) << ((4) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    ecx = ecx + esi + 0xC;
    SET_LO16(edx, MEM16(ecx + 4));
    { uint32_t _s = MEM16(ecx + 2);
      _fb = (uint32_t)(_s) & 0xFFFFu; _fbs = (int32_t)(int16_t)(_fb); /* add source, before the write */
      SET_LO16(edx, LO16(edx) + _s);
      _fa = (uint32_t)(LO16(edx)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* add result */ }
    ecx = ZX8(LO8(eax));
    ecx = (uint32_t)(ecx) << ((4) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 1 (8-bit) */
    MEM16(ecx + esi + 0x10) = LO16(edx);
    SET_LO8(ebx, LO8(eax));
    if (CMP_A(_fa, _fb)) { RECOMP_BACK_EDGE(0x00100583u); goto loc_00100517; } /* ja: above (unsigned >) */

loc_00100585: ;
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), 1 (8-bit) */

loc_00100588: ;
    if (CMP_NE(_fa, _fb)) goto loc_00100596; /* jne: not equal / not zero */

loc_0010058A: ;
    SET_LO16(eax, MEM16(esi + 0x20));
    { uint32_t _s = MEM16(esi + 0x1E);
      _fb = (uint32_t)(_s) & 0xFFFFu; _fbs = (int32_t)(int16_t)(_fb); /* add source, before the write */
      SET_LO16(eax, LO16(eax) + _s);
      _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* add result */ }
    MEM16(esi + 0x10) = LO16(eax);

loc_00100596: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

loc_0010059B: ;
    SET_LO8(ecx, LO8(ebx));
    SET_LO8(eax, LO8(ebx));
    { RECOMP_BACK_EDGE(0x0010059Fu); goto loc_00100508; }

}

/**
 * sub_001005A4
 * Original: 0x001005A4 - 0x0010063A (150 bytes, 51 insns)
 * CC: cdecl, 2 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_001005A4(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_001005A4: ;
    PUSH32(esp, esi);
    esi = MEM32(esp + 0xC);
    ecx = MEM32(esi);
    { uint32_t _r = MEM32(0x1E34D0) + 1;
      MEM32(0x1E34D0) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu;
      _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */ }
    eax = MEM32(ecx + 0x10);
    edx = MEM32(ecx + 0xC);
    edx = edx & eax;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    PUSH32(esp, edi);
    if ((_fa == 0)) goto loc_00100633; /* je: equal / zero */

loc_001005BC: ;
    edi = 0x80000000u;
    _fa = (uint32_t)((edi) & (eax)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test edi, eax (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100633; /* je: equal / zero */

loc_001005C5: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    _fa = (uint32_t)((LO8(eax)) & (LO8(edx))) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), LO8(edx) (8-bit) */
    MEM32(ecx + 0x14) = edi;
    if (CMP_EQ(_fa, _fb)) goto loc_001005D5; /* je: equal / zero */

loc_001005CF: ;
    MEM32(ecx + 0xC) = eax;
    edx = edx & 0xFFFFFFFEu;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */

loc_001005D5: ;
    _fa = (uint32_t)((LO8(edx)) & (0x20)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(edx), 0x20 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100609; /* je: equal / zero */

loc_001005DA: ;
    PUSH32(esp, ebx);
    ebx = MEM32(esi + 8);
    ebx = ZX16(MEM16(ebx + 0x80));
    edi = esi + 0x418;
    eax = MEM32(edi);
    ebx = ebx ^ eax;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ebx = ebx & 0x8000;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fb = (uint32_t)(ebx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - ebx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    _fb = (uint32_t)(0x10000) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 0x10000;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    MEM32(edi) = eax;
    MEM32(ecx + 0xC) = 0x20;
    edx = edx & 0xFFFFFFDFu;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    POP32(esp, ebx);

loc_00100609: ;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100626; /* je: equal / zero */

loc_0010060D: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0);
    MEM32(esi + 0x438) = edx;
    PUSH32(esp, 0);
    _fb = (uint32_t)(0x440) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    esi = esi + 0x440;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    PUSH32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A14); PUSH32(esp, 0x00100624u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x0010061Eu); } /* indirect call */
    }

loc_00100624: ;
    goto loc_0010062F;

loc_00100626: ;
    eax = MEM32(esi);
    MEM32(eax + 0x10) = 0x80000000u;

loc_0010062F: ;
    SET_LO8(eax, 1);
    goto loc_00100635;

loc_00100633: ;
    SET_LO8(eax, 0); /* xor self */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */

loc_00100635: ;
    POP32(esp, edi);
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 12; return; /* ret 8 */

}

/**
 * sub_0010063A
 * Original: 0x0010063A - 0x0010065E (36 bytes, 10 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_0010063A(void)
{
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_0010063A: ;
    eax = MEM32(ecx + 8);
    edx = MEM32(ecx + 0x418);
    ecx = ZX16(MEM16(eax + 0x80));
    eax = ecx;
    eax = eax ^ edx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ecx = ecx & 0x7FFF;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax & 0x8000;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx = ecx | edx;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    esp += 4; return; /* ret */

}

/**
 * sub_0010065E
 * Original: 0x0010065E - 0x001006DA (124 bytes, 48 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_0010065E(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_0010065E: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = MEM32(esp + 0x10);
    esi = edx;
    { uint32_t _r = MEM8(esi + 0x27) - 1;
      MEM8(esi + 0x27) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */ }
    eax = MEM32(edi + 0x18);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    ebx = ecx;
    if (CMP_EQ(_fa, _fb)) goto loc_00100681; /* je: equal / zero */

loc_00100673: ;
    ecx = ZX16(MEM16(edi + 0x20));
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 1);
    PUSH32(esp, ecx);
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A3C); PUSH32(esp, 0x00100681u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x0010067Bu); } /* indirect call */
    }

loc_00100681: ;
    _fa = (uint32_t)((MEM8(edi + 0x22)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edi + 0x22), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001006CA; /* je: equal / zero */

loc_00100687: ;
    eax = MEM32(ebx + 0x42C);
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001006CA; /* je: equal / zero */

loc_00100693: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, eax (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001006A0; /* je: equal / zero */

loc_00100697: ;
    ecx = eax;
    eax = MEM32(eax + 0x24);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x0010069Eu); goto loc_00100693; } /* jne: not equal / not zero */

loc_001006A0: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001006CA; /* je: equal / zero */

loc_001006A4: ;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_001006B3; /* jne: not equal / not zero */

loc_001006A8: ;
    ecx = MEM32(eax + 0x24);
    MEM32(ebx + 0x42C) = ecx;
    goto loc_001006B9;

loc_001006B3: ;
    edx = MEM32(eax + 0x24);
    MEM32(ecx + 0x24) = edx;

loc_001006B9: ;
    { uint32_t _d = MEM32(eax + 0x24), _r = _d & 0;
      MEM32(eax + 0x24) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _r = MEM8(esi + 0x20) - 1;
      MEM8(esi + 0x20) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */ }
    if ((_fa != 0)) goto loc_001006CA; /* jne: not equal / not zero */

loc_001006C2: ;
    { uint32_t _d = MEM8(esi + 0x10), _r = _d & ((0xDF) & 0xFFu);
      MEM8(esi + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 1), _r = _d & ((0xBF) & 0xFFu);
      MEM8(esi + 1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }

loc_001006CA: ;
    { uint32_t _d = MEM8(edi + 0x22), _r = _d | ((8) & 0xFFu);
      MEM8(edi + 0x22) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001006D4u); RECOMP_ABI_CALL(0x000FCD37u, sub_000FCD37); /* call 0x000FCD37 */

loc_001006D4: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_001006DA
 * Original: 0x001006DA - 0x0010070C (50 bytes, 15 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_001006DA(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_001006DA: ;
    eax = ZX8(MEM8(edx + 0x11));
    _fb = (uint32_t)(0) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 0;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_001006FF; /* je: equal / zero */

loc_001006E3: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa == 0)) goto loc_001006F3; /* je: equal / zero */

loc_001006E7: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa != 0)) goto loc_0010070B; /* jne: not equal / not zero */

loc_001006EA: ;
    { uint32_t _r = MEM16(edx + 0x24) - 1;
      MEM16(edx + 0x24) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu;
      _fas = (int32_t)(int16_t)(_fa); _fb = (_fa == 0x7FFFu); /* dec result/SF/OF; CF unchanged */ }
    g_seh_ebp = ebp; sub_00101698(); return; /* tail jmp 0x00101698 */

loc_001006F3: ;
    { uint32_t _r = MEM16(0x1F38C6) + 1;
      MEM16(0x1F38C6) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu;
      _fas = (int32_t)(int16_t)(_fa); _fb = (_fa == 0x8000u); /* inc result/SF/OF; CF unchanged */ }
    g_seh_ebp = ebp; sub_001016EB(); return; /* tail jmp 0x001016EB */

loc_001006FF: ;
    { uint32_t _r = MEM16(0x1F38C2) + 1;
      MEM16(0x1F38C2) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu;
      _fas = (int32_t)(int16_t)(_fa); _fb = (_fa == 0x8000u); /* inc result/SF/OF; CF unchanged */ }
    g_seh_ebp = ebp; sub_00101738(); return; /* tail jmp 0x00101738 */

loc_0010070B: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_0010070C
 * Original: 0x0010070C - 0x00100800 (244 bytes, 87 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_0010070C(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_0010070C: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x10) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x10;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    eax = MEM32(edx);
    PUSH32(esp, ebx);
    ebx = MEM32(edx + 0x18);
    PUSH32(esp, esi);
    eax = (uint32_t)(eax) >> ((0x1C) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(9) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 9 (32-bit) */
    PUSH32(esp, edi);
    edi = MEM32(edx + 0x14);
    MEM32(ebp + -8) = ecx;
    MEM32(ebp + -16) = ebx;
    MEM8(ebp + -1) = 1;
    if (CMP_NE(_fa, _fb)) goto loc_0010077B; /* jne: not equal / not zero */

loc_0010072F: ;
    _fa = (uint32_t)(MEM8(ebx + 0x1D)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebx + 0x1D), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_0010077B; /* je: equal / zero */

loc_00100735: ;
    eax = MEM32(edx + 4);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_0010076A; /* je: equal / zero */

loc_0010073C: ;
    ecx = MEM32(edx + 0xC);
    esi = 0xFFF;
    eax = eax & esi;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx = ecx & esi;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, eax (32-bit) */
    MEM32(ebp + -12) = eax;
    if (CMP_L(_fas, _fbs)) goto loc_0010075A; /* jl: less (signed <) */

loc_0010074F: ;
    eax = ZX8(MEM8(edx + 0x1D));
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    { uint32_t _s = MEM32(ebp + -12);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      eax = eax + _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    goto loc_00100767;

loc_0010075A: ;
    esi = ZX8(MEM8(edx + 0x1D));
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esi = esi - ecx;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    eax = esi + eax + -4096;

loc_00100767: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    goto loc_0010076E;

loc_0010076A: ;
    eax = ZX8(MEM8(edx + 0x1D));

loc_0010076E: ;
    { uint32_t _d = MEM32(ebx + 0x14), _r = _d + eax;
      _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      MEM32(ebx + 0x14) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    { uint32_t _d = MEM32(ebx + 4), _r = _d & 0;
      MEM32(ebx + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(ebp + -1), _r = _d & ((0) & 0xFFu);
      MEM8(ebp + -1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    goto loc_00100794;

loc_0010077B: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0xF) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0xF (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_00100787; /* jne: not equal / not zero */

loc_00100780: ;
    MEM32(ebx + 4) = 0xC000000Fu;

loc_00100787: ;
    eax = MEM32(edx);
    eax = (uint32_t)(eax) >> ((0x1C) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    eax = eax | 0xC0000000u;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(ebx + 4) = eax;

loc_00100794: ;
    esi = MEM32(edi + 8);
    esi = esi & 0xFFFFFFF0u;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */

loc_0010079A: ;
    SET_LO8(ebx, MEM8(edx + 0x1C));
    PUSH32(esp, edx);
    SET_LO8(ebx, LO8(ebx) & ((2) & 0xFFu));
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001007A6u); RECOMP_ABI_CALL(0x00100118u, sub_00100118); /* call 0x00100118 */

loc_001007A6: ;
    ecx = MEM32(ebp + -8);
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001007B0u); RECOMP_ABI_CALL(0x001006DAu, sub_001006DA); /* call 0x001006DA */

loc_001007B0: ;
    eax = MEM32(0x1F38A0);
    edx = eax + esi;
    _fa = (uint32_t)(MEM8(edx + 0x1E)) & 0xFFu; _fb = (uint32_t)(2) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edx + 0x1E), 2 (8-bit) */
    esi = MEM32(edx + 8);
    if (CMP_NE(_fa, _fb)) goto loc_001007C7; /* jne: not equal / not zero */

loc_001007C1: ;
    _fa = (uint32_t)(MEM8(ebp + -1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebp + -1), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001007CB; /* je: equal / zero */

loc_001007C7: ;
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) { RECOMP_BACK_EDGE(0x001007C9u); goto loc_0010079A; } /* je: equal / zero */

loc_001007CB: ;
    eax = MEM32(edx + 0x10);
    { uint32_t _s = MEM32(edi + 8);
      eax = eax ^ _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    eax = eax & 0xF;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint32_t _s = MEM32(edx + 0x10);
      eax = eax ^ _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), 0 (8-bit) */
    MEM32(edi + 8) = eax;
    if (CMP_EQ(_fa, _fb)) goto loc_001007EB; /* je: equal / zero */

loc_001007DE: ;
    PUSH32(esp, MEM32(ebp + -16));
    ecx = MEM32(ebp + -8);
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001007EBu); RECOMP_ABI_CALL(0x0010065Eu, sub_0010065E); /* call 0x0010065E */

loc_001007EB: ;
    _fa = (uint32_t)(MEM8(edi + 0x11)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edi + 0x11), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001007F7; /* je: equal / zero */

loc_001007F1: ;
    _fa = (uint32_t)(MEM8(ebp + -1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebp + -1), 0 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_001007FB; /* jne: not equal / not zero */

loc_001007F7: ;
    { uint32_t _d = MEM32(edi + 8), _r = _d & 0xFFFFFFFEu;
      MEM32(edi + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }

loc_001007FB: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_00100800
 * Original: 0x00100800 - 0x001008AC (172 bytes, 64 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_00100800(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_00100800: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    PUSH32(esp, ecx);
    PUSH32(esp, esi);
    esi = edx;
    _fa = (uint32_t)(MEM8(esi + 0x1E)) & 0xFFu; _fb = (uint32_t)(1) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(esi + 0x1E), 1 (8-bit) */
    eax = MEM32(esi + 0x14);
    PUSH32(esp, edi);
    edi = MEM32(esi + 0x18);
    MEM32(ebp + -4) = ecx;
    MEM32(ebp + -8) = eax;
    if (CMP_NE(_fa, _fb)) goto loc_00100835; /* jne: not equal / not zero */

loc_0010081B: ;
    eax = MEM32(esi + 0xC);
    ecx = MEM32(0x1F38A0);
    eax = eax + ecx + -7;
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x0010082Eu); RECOMP_ABI_CALL(0x00100118u, sub_00100118); /* call 0x00100118 */

loc_0010082E: ;
    { uint32_t _r = MEM16(0x1F38C2) + 1;
      MEM16(0x1F38C2) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu;
      _fas = (int32_t)(int16_t)(_fa); _fb = (_fa == 0x8000u); /* inc result/SF/OF; CF unchanged */ }

loc_00100835: ;
    _fa = (uint32_t)((MEM8(esi + 3)) & (0xF0)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 3), 0xF0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100847; /* je: equal / zero */

loc_0010083B: ;
    ecx = MEM32(ebp + -4);
    edx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100845u); RECOMP_ABI_CALL(0x0010070Cu, sub_0010070C); /* call 0x0010070C */

loc_00100845: ;
    goto loc_001008A8;

loc_00100847: ;
    eax = MEM32(esi + 4);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    PUSH32(esp, ebx);
    if (CMP_EQ(_fa, _fb)) goto loc_00100875; /* je: equal / zero */

loc_0010084F: ;
    ecx = MEM32(esi + 0xC);
    edx = 0xFFF;
    eax = eax & edx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ebx = eax;
    eax = ZX8(MEM8(esi + 0x1D));
    ecx = ecx & edx;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, ebx (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_0010086B; /* jl: less (signed <) */

loc_00100867: ;
    _fb = (uint32_t)(ebx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + ebx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    goto loc_00100872;

loc_0010086B: ;
    eax = eax + ebx + -4096;

loc_00100872: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    goto loc_00100879;

loc_00100875: ;
    eax = ZX8(MEM8(esi + 0x1D));

loc_00100879: ;
    { uint32_t _d = MEM32(edi + 0x14), _r = _d + eax;
      _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      MEM32(edi + 0x14) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    SET_LO8(ebx, MEM8(esi + 0x1C));
    PUSH32(esp, esi);
    SET_LO8(ebx, LO8(ebx) & ((2) & 0xFFu));
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100888u); RECOMP_ABI_CALL(0x00100118u, sub_00100118); /* call 0x00100118 */

loc_00100888: ;
    edx = MEM32(ebp + -8);
    ecx = MEM32(ebp + -4);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100893u); RECOMP_ABI_CALL(0x001006DAu, sub_001006DA); /* call 0x001006DA */

loc_00100893: ;
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), 0 (8-bit) */
    POP32(esp, ebx);
    if (CMP_EQ(_fa, _fb)) goto loc_001008A8; /* je: equal / zero */

loc_00100898: ;
    edx = MEM32(ebp + -8);
    ecx = MEM32(ebp + -4);
    { uint32_t _d = MEM32(edi + 4), _r = _d & 0;
      MEM32(edi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001008A8u); RECOMP_ABI_CALL(0x0010065Eu, sub_0010065E); /* call 0x0010065E */

loc_001008A8: ;
    POP32(esp, edi);
    POP32(esp, esi);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_001008AC
 * Original: 0x001008AC - 0x001009AE (258 bytes, 87 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_001008AC(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_001008AC: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x18;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    PUSH32(esp, ebx);
    PUSH32(esp, edi);
    edi = edx;
    ebx = ecx;
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(ebx + 0x42C)) & 0xFFFFFFFFu; _fb = (uint32_t)(edx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebx + 0x42C), edx (32-bit) */
    MEM32(ebp + -20) = edi;
    MEM32(ebp + -8) = ebx;
    MEM32(ebp + -4) = edx;
    if (CMP_EQ(_fa, _fb)) goto loc_0010099D; /* je: equal / zero */

loc_001008CF: ;
    PUSH32(esp, esi);
    goto loc_001008D5;

loc_001008D2: ;
    edi = MEM32(ebp + -20);

loc_001008D5: ;
    ecx = MEM32(ebx + 0x42C);
    eax = MEM32(ecx + 0x24);
    MEM32(ebx + 0x42C) = eax;
    esi = MEM32(ecx + 0x10);
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(esi + 0x1C)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, MEM32(esi + 0x1C) (32-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_001008F7; /* jae: above or equal (unsigned >=) */

loc_001008EC: ;
    MEM32(ecx + 0x24) = edx;
    MEM32(ebp + -4) = ecx;
    goto loc_0010098C;

loc_001008F7: ;
    SET_LO8(eax, MEM8(esi + 0x10));
    _fa = (uint32_t)((LO8(eax)) & (0x40)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 0x40 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100909; /* je: equal / zero */

loc_001008FE: ;
    edi++;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    SET_LO8(eax, LO8(eax) & ((0xBF) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    MEM32(esi + 0x1C) = edi;
    MEM8(esi + 0x10) = LO8(eax);
    { RECOMP_BACK_EDGE(0x00100907u); goto loc_001008EC; }

loc_00100909: ;
    eax = MEM32(esi + 8);
    edi = MEM32(0x1F38A0);
    { uint32_t _d = MEM32(ebp + -12), _r = _d & 0;
      MEM32(ebp + -12) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM32(ebp + -24) = eax;
    eax = eax & 0xFFFFFFF0u;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    edx = edi + eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(edx + 0x18)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, MEM32(edx + 0x18) (32-bit) */
    MEM32(ebp + -16) = eax;
    if (CMP_EQ(_fa, _fb)) goto loc_0010093F; /* je: equal / zero */

loc_00100927: ;
    ebx = MEM32(esi + 4);

loc_0010092A: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ebx (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_0010093C; /* je: equal / zero */

loc_0010092E: ;
    MEM32(ebp + -12) = eax;
    eax = MEM32(edx + 8);
    edx = edi + eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(edx + 0x18)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, MEM32(edx + 0x18) (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x0010093Au); goto loc_0010092A; } /* jne: not equal / not zero */

loc_0010093C: ;
    ebx = MEM32(ebp + -8);

loc_0010093F: ;
    eax = MEM32(edx + 8);
    { uint32_t _s = MEM32(ebp + -24);
      eax = eax ^ _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    ecx = ebx;
    eax = eax & 0xF;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint32_t _s = MEM32(edx + 8);
      eax = eax ^ _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    MEM32(esi + 8) = eax;
    { uint32_t _d = MEM8(edx + 3), _r = _d | ((0xF0) & 0xFFu);
      MEM8(edx + 3) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100959u); RECOMP_ABI_CALL(0x00100800u, sub_00100800); /* call 0x00100800 */

loc_00100959: ;
    eax = MEM32(ebp + -12);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_0010097F; /* je: equal / zero */

loc_00100960: ;
    ecx = MEM32(esi + 8);
    edx = MEM32(0x1F38A0);
    ecx = ecx & 0xFFFFFFF0u;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    MEM32(edx + eax + 8) = ecx;
    eax = MEM32(esi + 8);
    { uint32_t _s = MEM32(ebp + -16);
      eax = eax ^ _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    eax = eax & 0xF;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint32_t _s = MEM32(ebp + -16);
      eax = eax ^ _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    MEM32(esi + 8) = eax;

loc_0010097F: ;
    { uint32_t _r = MEM8(esi + 0x20) - 1;
      MEM8(esi + 0x20) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */ }
    if ((_fa != 0)) goto loc_0010098C; /* jne: not equal / not zero */

loc_00100984: ;
    { uint32_t _d = MEM8(esi + 0x10), _r = _d & ((0xDF) & 0xFFu);
      MEM8(esi + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 1), _r = _d & ((0xBF) & 0xFFu);
      MEM8(esi + 1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }

loc_0010098C: ;
    _fa = (uint32_t)(MEM32(ebx + 0x42C)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebx + 0x42C), 0 (32-bit) */
    edx = MEM32(ebp + -4);
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x00100996u); goto loc_001008D2; } /* jne: not equal / not zero */

loc_0010099C: ;
    POP32(esp, esi);

loc_0010099D: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    POP32(esp, edi);
    MEM32(ebx + 0x42C) = edx;
    SET_LO8(eax, (CMP_NE(_fa, _fb)) ? 1 : 0); /* setne */
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_001009AE
 * Original: 0x001009AE - 0x00100A04 (86 bytes, 35 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_001009AE(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_001009AE: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    esi = edx;
    edi = ecx;
    SET_LO8(ebx, 0); /* xor self */
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */

loc_001009B7: ;
    eax = MEM32(esi + 8);
    ecx = eax;
    ecx = ecx & 0xFFFFFFF0u;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    if ((_fa == 0)) goto loc_00100A00; /* je: equal / zero */

loc_001009C1: ;
    edx = MEM32(0x1F38A0);
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edx = edx + ecx;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(esi + 4)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, MEM32(esi + 4) (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001009EA; /* je: equal / zero */

loc_001009CE: ;
    eax = MEM32(edx + 8);
    { uint32_t _d = MEM8(edx + 3), _r = _d | ((0xF0) & 0xFFu);
      MEM8(edx + 3) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    { uint32_t _s = MEM32(esi + 8);
      eax = eax ^ _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    ecx = edi;
    eax = eax & 0xF;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint32_t _s = MEM32(edx + 8);
      eax = eax ^ _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    MEM32(esi + 8) = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001009E8u); RECOMP_ABI_CALL(0x00100800u, sub_00100800); /* call 0x00100800 */

loc_001009E8: ;
    goto loc_001009FC;

loc_001009EA: ;
    { uint32_t _d = MEM32(esi + 4), _r = _d & 0;
      MEM32(esi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    eax = eax & 0xF;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    PUSH32(esp, edx);
    MEM32(esi + 8) = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001009FAu); RECOMP_ABI_CALL(0x00100118u, sub_00100118); /* call 0x00100118 */

loc_001009FA: ;
    SET_LO8(ebx, 1);

loc_001009FC: ;
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) { RECOMP_BACK_EDGE(0x001009FEu); goto loc_001009B7; } /* je: equal / zero */

loc_00100A00: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_00100A04
 * Original: 0x00100A04 - 0x00100A8B (135 bytes, 50 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00100A04(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_00100A04: ;
    PUSH32(esp, ecx);
    PUSH32(esp, ebx);
    PUSH32(esp, ebp);
    ebx = ecx;
    ebp = 0; /* xor self */
    _fa = (uint32_t)(ebp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(ebx + 0x430)) & 0xFFFFFFFFu; _fb = (uint32_t)(ebp) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebx + 0x430), ebp (32-bit) */
    MEM32(esp + 8) = edx;
    if (CMP_EQ(_fa, _fb)) goto loc_00100A7A; /* je: equal / zero */

loc_00100A17: ;
    PUSH32(esp, esi);
    PUSH32(esp, edi);

loc_00100A19: ;
    edi = MEM32(ebx + 0x430);
    eax = MEM32(edi + 0x24);
    MEM32(ebx + 0x430) = eax;
    esi = MEM32(edi + 0x10);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(esi + 0x1C)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, MEM32(esi + 0x1C) (32-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_00100A37; /* jae: above or equal (unsigned >=) */

loc_00100A30: ;
    MEM32(edi + 0x14) = ebp;
    ebp = edi;
    goto loc_00100A6F;

loc_00100A37: ;
    SET_LO8(eax, MEM8(esi + 0x10));
    _fa = (uint32_t)((LO8(eax)) & (0x40)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 0x40 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100A4B; /* je: equal / zero */

loc_00100A3E: ;
    ecx = edx + 1;
    SET_LO8(eax, LO8(eax) & ((0xBF) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    MEM32(esi + 0x1C) = ecx;
    MEM8(esi + 0x10) = LO8(eax);
    { RECOMP_BACK_EDGE(0x00100A49u); goto loc_00100A30; }

loc_00100A4B: ;
    edx = esi;
    ecx = ebx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100A54u); RECOMP_ABI_CALL(0x001009AEu, sub_001009AE); /* call 0x001009AE */

loc_00100A54: ;
    { uint32_t _r = MEM8(esi + 0x20) - 1;
      MEM8(esi + 0x20) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */ }
    if ((_fa != 0)) goto loc_00100A61; /* jne: not equal / not zero */

loc_00100A59: ;
    { uint32_t _d = MEM8(esi + 0x10), _r = _d & ((0xDF) & 0xFFu);
      MEM8(esi + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 1), _r = _d & ((0xBF) & 0xFFu);
      MEM8(esi + 1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }

loc_00100A61: ;
    { uint32_t _d = MEM32(edi + 4), _r = _d & 0;
      MEM32(edi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, edi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100A6Bu); RECOMP_ABI_CALL(0x000FCD37u, sub_000FCD37); /* call 0x000FCD37 */

loc_00100A6B: ;
    edx = MEM32(esp + 0x10);

loc_00100A6F: ;
    _fa = (uint32_t)(MEM32(ebx + 0x430)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebx + 0x430), 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x00100A76u); goto loc_00100A19; } /* jne: not equal / not zero */

loc_00100A78: ;
    POP32(esp, edi);
    POP32(esp, esi);

loc_00100A7A: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM32(ebx + 0x430) = ebp;
    _fa = (uint32_t)(ebp) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebp, 0 (32-bit) */
    POP32(esp, ebp);
    SET_LO8(eax, (CMP_NE(_fa, _fb)) ? 1 : 0); /* setne */
    POP32(esp, ebx);
    POP32(esp, ecx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_00100A8B
 * Original: 0x00100A8B - 0x00100B65 (218 bytes, 75 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_00100A8B(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_00100A8B: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0xC) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0xC;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    PUSH32(esp, ebx);
    ebx = ecx;
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM32(ebx + 0x434)) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebx + 0x434), ecx (32-bit) */
    MEM32(ebp + -8) = edx;
    MEM32(ebp + -4) = ecx;
    if (CMP_EQ(_fa, _fb)) goto loc_00100B55; /* je: equal / zero */

loc_00100AA8: ;
    PUSH32(esp, esi);
    PUSH32(esp, edi);

loc_00100AAA: ;
    esi = MEM32(ebx + 0x434);
    eax = MEM32(esi + 0x14);
    MEM32(ebx + 0x434) = eax;
    edi = MEM32(esi + 0x10);
    eax = MEM32(ebp + -8);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(edi + 0x1C)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, MEM32(edi + 0x1C) (32-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_00100ACC; /* jae: above or equal (unsigned >=) */

loc_00100AC4: ;
    MEM32(esi + 0x14) = ecx;
    MEM32(ebp + -4) = esi;
    goto loc_00100B43;

loc_00100ACC: ;
    SET_LO8(eax, MEM8(edi + 0x10));
    _fa = (uint32_t)((LO8(eax)) & (0x40)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(eax), 0x40 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100ADA; /* je: equal / zero */

loc_00100AD3: ;
    SET_LO8(eax, LO8(eax) & ((0xBF) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    MEM8(edi + 0x10) = LO8(eax);
    { RECOMP_BACK_EDGE(0x00100AD8u); goto loc_00100AC4; }

loc_00100ADA: ;
    _fa = (uint32_t)(MEM8(esi + 1)) & 0xFFu; _fb = (uint32_t)(0x4A) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(esi + 1), 0x4A (8-bit) */
    ecx = ebx;
    if (CMP_NE(_fa, _fb)) goto loc_00100AEB; /* jne: not equal / not zero */

loc_00100AE2: ;
    edx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100AE9u); RECOMP_ABI_CALL(0x00100E76u, sub_00100E76); /* call 0x00100E76 */

loc_00100AE9: ;
    goto loc_00100B43;

loc_00100AEB: ;
    edx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100AF2u); RECOMP_ABI_CALL(0x001009AEu, sub_001009AE); /* call 0x001009AE */

loc_00100AF2: ;
    edx = MEM32(esi + 0x18);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100B2B; /* je: equal / zero */

loc_00100AF9: ;
    ecx = MEM32(edi);
    MEM32(ebp + -12) = ecx;
    ecx = (uint32_t)(ecx) >> ((7) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ecx = ecx & 0xF;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    { uint32_t _c = ((LO8(ecx)) & 31u);
      eax = (uint32_t)(eax) << _c;
      if (_c) { _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */ } }
    ecx = MEM32(ebp + -12);
    ecx = ecx & 0x1800;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0x1000) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0x1000 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_00100B1D; /* jne: not equal / not zero */

loc_00100B1A: ;
    eax = (uint32_t)(eax) << ((0x10) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */

loc_00100B1D: ;
    _fa = (uint32_t)((MEM8(edi + 8)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edi + 8), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100B27; /* je: equal / zero */

loc_00100B23: ;
    { uint32_t _d = MEM32(edx), _r = _d | eax;
      MEM32(edx) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */ }
    goto loc_00100B2B;

loc_00100B27: ;
    eax = ~eax;
    { uint32_t _d = MEM32(edx), _r = _d & eax;
      MEM32(edx) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }

loc_00100B2B: ;
    eax = MEM32(0x1F38A8);
    MEM32(edi + 0x18) = eax;
    MEM32(0x1F38A8) = edi;
    { uint32_t _d = MEM32(esi + 4), _r = _d & 0;
      MEM32(esi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, esi);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100B43u); RECOMP_ABI_CALL(0x000FCD37u, sub_000FCD37); /* call 0x000FCD37 */

loc_00100B43: ;
    _fa = (uint32_t)(MEM32(ebx + 0x434)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebx + 0x434), 0 (32-bit) */
    ecx = MEM32(ebp + -4);
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x00100B4Du); goto loc_00100AAA; } /* jne: not equal / not zero */

loc_00100B53: ;
    POP32(esp, edi);
    POP32(esp, esi);

loc_00100B55: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0 (32-bit) */
    MEM32(ebx + 0x434) = ecx;
    SET_LO8(eax, (CMP_NE(_fa, _fb)) ? 1 : 0); /* setne */
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_00100B65
 * Original: 0x00100B65 - 0x00100C73 (270 bytes, 94 insns)
 * Category: game_input
 * CC: cdecl, 4 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_00100B65(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_00100B65: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    PUSH32(esp, ecx);
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = MEM32(ebp + 0xC);
    { uint32_t _d = MEM8(ebp + 0xF), _r = _d & ((0) & 0xFFu);
      MEM8(ebp + 0xF) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    ebx = MEM32(esi);
    eax = esi + 0x438;
    ecx = MEM32(eax);
    PUSH32(esp, edi);
    edi = 0; /* xor self */
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    { uint32_t _d = MEM32(eax), _r = _d & edi;
      MEM32(eax) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    _fa = (uint32_t)((LO8(ecx)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(ecx), 2 (8-bit) */
    MEM32(ebp + -4) = ecx;
    if (CMP_EQ(_fa, _fb)) goto loc_00100BE1; /* je: equal / zero */

loc_00100B8A: ;
    ecx = MEM32(esi + 8);
    _fb = (uint32_t)(0x84) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + 0x84;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    eax = MEM32(ecx);
    eax = eax & 0xFFFFFFF0u;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    MEM32(ecx) = edi;
    if ((_fa == 0)) goto loc_00100BCD; /* je: equal / zero */

loc_00100B9C: ;
    ecx = MEM32(0x1F38A0);
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    eax = MEM32(ecx + 8);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    MEM32(ecx + 8) = edi;
    edi = ecx;
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x00100BAEu); goto loc_00100B9C; } /* jne: not equal / not zero */

loc_00100BB0: ;
    edx = edi;
    _fa = (uint32_t)((MEM8(edx + 2)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edx + 2), 1 (8-bit) */
    edi = MEM32(edi + 8);
    ecx = esi;
    if (CMP_EQ(_fa, _fb)) goto loc_00100BC4; /* je: equal / zero */

loc_00100BBD: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100BC2u); RECOMP_ABI_CALL(0x001011DFu, sub_001011DF); /* call 0x001011DF */

loc_00100BC2: ;
    goto loc_00100BC9;

loc_00100BC4: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100BC9u); RECOMP_ABI_CALL(0x00100800u, sub_00100800); /* call 0x00100800 */

loc_00100BC9: ;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x00100BCBu); goto loc_00100BB0; } /* jne: not equal / not zero */

loc_00100BCD: ;
    { uint32_t _d = MEM32(ebp + -4), _r = _d & 0xFFFFFFFDu;
      MEM32(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM32(ebx + 0xC) = 2;
    eax = MEM32(esi);
    MEM32(eax + 8) = 6;

loc_00100BE1: ;
    _fa = (uint32_t)((MEM8(ebp + -4)) & (4)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ebp + -4), 4 (8-bit) */
    PUSH32(esp, 4);
    POP32(esp, edi);
    if (CMP_EQ(_fa, _fb)) goto loc_00100BF4; /* je: equal / zero */

loc_00100BEA: ;
    { uint32_t _d = MEM32(ebp + -4), _r = _d & 0xFFFFFFFBu;
      MEM32(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM32(ebx + 0xC) = edi;
    MEM32(ebx + 0x14) = edi;

loc_00100BF4: ;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100BFBu); RECOMP_ABI_CALL(0x0010063Au, sub_0010063A); /* call 0x0010063A */

loc_00100BFB: ;
    edx = eax;
    ecx = esi;
    MEM32(ebp + -8) = edx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100C07u); RECOMP_ABI_CALL(0x001008ACu, sub_001008AC); /* call 0x001008AC */

loc_00100C07: ;
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100C0F; /* je: equal / zero */

loc_00100C0B: ;
    MEM8(ebp + 0xF) = 1;

loc_00100C0F: ;
    edx = MEM32(ebp + -8);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100C19u); RECOMP_ABI_CALL(0x00100A04u, sub_00100A04); /* call 0x00100A04 */

loc_00100C19: ;
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100C21; /* je: equal / zero */

loc_00100C1D: ;
    MEM8(ebp + 0xF) = 1;

loc_00100C21: ;
    edx = MEM32(ebp + -8);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100C2Bu); RECOMP_ABI_CALL(0x00100A8Bu, sub_00100A8B); /* call 0x00100A8B */

loc_00100C2B: ;
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100C33; /* je: equal / zero */

loc_00100C2F: ;
    MEM8(ebp + 0xF) = 1;

loc_00100C33: ;
    _fa = (uint32_t)(MEM8(ebp + 0xF)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebp + 0xF), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100C43; /* je: equal / zero */

loc_00100C39: ;
    eax = MEM32(esi);
    MEM32(eax + 0xC) = edi;
    eax = MEM32(esi);
    MEM32(eax + 0x10) = edi;

loc_00100C43: ;
    _fa = (uint32_t)((MEM8(ebp + -4)) & (0x40)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ebp + -4), 0x40 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100C5B; /* je: equal / zero */

loc_00100C49: ;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100C50u); RECOMP_ABI_CALL(0x00100059u, sub_00100059); /* call 0x00100059 */

loc_00100C50: ;
    { uint32_t _d = MEM32(ebp + -4), _r = _d & 0xFFFFFFBFu;
      MEM32(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM32(ebx + 0xC) = 0x40;

loc_00100C5B: ;
    eax = MEM32(ebp + -4);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100C65; /* je: equal / zero */

loc_00100C62: ;
    MEM32(ebx + 0xC) = eax;

loc_00100C65: ;
    POP32(esp, edi);
    POP32(esp, esi);
    MEM32(ebx + 0x10) = 0x80000000u;
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 20; return; /* ret 16 */

}

/**
 * sub_00100C73
 * Original: 0x00100C73 - 0x00100C85 (18 bytes, 6 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00100C73(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_00100C73: ;
    eax = MEM32(0x1F38C8);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100C84; /* je: equal / zero */

loc_00100C7C: ;
    ecx = MEM32(eax);
    MEM32(0x1F38C8) = ecx;

loc_00100C84: ;
    esp += 4; return; /* ret */

}

/**
 * sub_00100C85
 * Original: 0x00100C85 - 0x00100E32 (429 bytes, 148 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_00100C85(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_00100C85: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x14) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x14;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    eax = MEM32(0x1F38CC);
    PUSH32(esp, ebx);
    PUSH32(esp, edi);
    ebx = edx;
    MEM32(ebp + -20) = ecx;
    MEM32(ebp + -8) = eax;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x00100CA0u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100C9Au); } /* indirect call */
    }

loc_00100CA0: ;
    MEM8(ebp + -2) = LO8(eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100CA8u); RECOMP_ABI_CALL(0x00100C73u, sub_00100C73); /* call 0x00100C73 */

loc_00100CA8: ;
    edi = eax;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0 (32-bit) */
    MEM32(ebp + -12) = edi;
    if (CMP_NE(_fa, _fb)) goto loc_00100CBB; /* jne: not equal / not zero */

loc_00100CB1: ;
    edi = 0x80000100u;
    goto loc_00100E20;

loc_00100CBB: ;
    PUSH32(esp, esi);
    esi = MEM32(ebp + -8);
    esi = (uint32_t)(esi) << ((6) & 31u);
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ecx = esi + 0x30;
    edx = ecx;
    ecx = (uint32_t)(ecx) >> ((2) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    { uint32_t _c = ecx, _e = edi; uint32_t _v = eax;
    if (!g_df && (uint64_t)_e + (uint64_t)_c * 4u <= 0xFD000000u) {
      { uint32_t *_p = (uint32_t*)XBOX_PTR(_e); uint32_t _i; for (_i = 0; _i < _c; _i++) _p[_i] = _v; }
      edi = _e + _c * 4u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(4);
      for (_i = 0; _i < _c; _i++) MEM32(_e + _i*_st) = _v;
      edi = _e + _c * _st; }
    ecx = 0; } /* rep stosd */
    ecx = edx;
    ecx = ecx & 3;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint32_t _c = ecx, _e = edi; uint8_t _v = LO8(eax);
    if (!g_df && (uint64_t)_e + (uint64_t)_c * 1u <= 0xFD000000u) {
      memset((void*)XBOX_PTR(_e), _v, _c);
      edi = _e + _c * 1u; }
    else { uint32_t _i; int32_t _st = RECOMP_DF_STEP(1);
      for (_i = 0; _i < _c; _i++) MEM8(_e + _i*_st) = _v;
      edi = _e + _c * _st; }
    ecx = 0; } /* rep stosb */
    eax = MEM32(ebp + -12);
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    esi = esi + eax;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    MEM32(esi + 0x2C) = eax;
    eax = esi;
    { uint32_t _s = MEM32(0x1F38A0);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      eax = eax - _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    MEM8(esi + 0x11) = 1;
    MEM32(esi + 0x14) = eax;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM8(esi + 0x13) = 1;
    SET_LO16(eax, MEM16(ebx + 0x16));
    PUSH32(esp, 0);
    PUSH32(esp, 1);
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100D00u); RECOMP_ABI_CALL(0x000FCD4Bu, sub_000FCD4B); /* call 0x000FCD4B */

loc_00100D00: ;
    edx = MEM32(ebp + -8);
    MEM16(esi + 0x22) = LO16(eax);
    MEM8(esi + 0x24) = LO8(edx);
    SET_LO8(eax, MEM8(ebx + 0x18));
    SET_LO8(eax, LO8(eax) & ((1) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    MEM8(esi + 0x10) = LO8(eax);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(eax, MEM8(ebx + 0x14));
    PUSH32(esp, 0);
    { uint32_t _s = MEM32(esi);
      eax = eax ^ _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    eax = eax & 0x7F;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint32_t _d = MEM32(esi), _r = _d ^ eax;
      MEM32(esi) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    eax = ZX8(MEM8(ebx + 0x15));
    ecx = MEM32(esi);
    eax = (uint32_t)(eax) << ((7) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    eax = eax ^ ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax = eax & 0x780;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax ^ ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM32(esi) = eax;
    _fa = (uint32_t)((MEM8(ebx + 0x15)) & (0x80)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(ebx + 0x15), 0x80 (8-bit) */
    POP32(esp, ecx);
    SET_LO8(ecx, (CMP_NE(_fa, _fb)) ? 1 : 0); /* setne */
    eax = eax & 0xFFFFC7FFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx++;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    ecx = ecx & 3;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx = ecx | 0x18;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    ecx = (uint32_t)(ecx) << ((0xB) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    ecx = ecx | eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(esi) = ecx;
    eax = ZX16(MEM16(ebx + 0x16));
    eax = (uint32_t)(eax) << ((0x10) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    eax = eax ^ ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax = eax & 0x7FF0000;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax ^ ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ecx = MEM32(esi + 8);
    MEM32(esi) = eax;
    eax = MEM32(esi + 0x2C);
    { uint32_t _s = MEM32(0x1F38A0);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      eax = eax - _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    ecx = ecx ^ eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ecx = ecx & 0xF;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx = ecx ^ eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM32(esi + 8) = ecx;
    SET_LO8(ecx, 0); /* xor self */
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    MEM32(esi + 4) = eax;
    MEM8(ebp + -1) = LO8(ecx);
    if (CMP_BE(_fa, _fb)) goto loc_00100DE0; /* jbe: below or equal (unsigned <=) */

loc_00100D83: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */

loc_00100D85: ;
    edx = MEM32(esi + 0x2C);
    eax = (uint32_t)(eax) << ((6) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    edi = eax + edx;
    MEM32(ebp + -16) = edi;
    { uint32_t _s = MEM32(0x1F38A0);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      edi = edi - _s;
      _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    edx = MEM32(ebp + -16);
    _fb = (uint32_t)(0x40) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edi = edi + 0x40;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    SET_LO8(ecx, LO8(ecx) - 1);
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */
    MEM8(edx + 0x2D) = LO8(ecx);
    edx = MEM32(esi + 0x2C);
    SET_LO8(ecx, MEM8(ebp + -1));
    MEM8(eax + edx + 0x2C) = LO8(ecx);
    edx = MEM32(esi + 0x2C);
    MEM32(eax + edx + 0x20) = esi;
    edx = MEM32(esi + 0x2C);
    { uint32_t _d = MEM32(eax + edx + 0x28), _r = _d & 0;
      MEM32(eax + edx + 0x28) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    edx = MEM32(esi + 0x2C);
    { uint32_t _d = MEM32(eax + edx + 0x24), _r = _d & 0;
      MEM32(eax + edx + 0x24) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    edx = MEM32(esi + 0x2C);
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    edx = edx + eax;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    { uint32_t _d = MEM8(edx + 2), _r = _d | ((1) & 0xFFu);
      MEM8(edx + 2) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    edx = MEM32(esi + 0x2C);
    SET_LO8(ecx, LO8(ecx) + 1);
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */
    MEM32(eax + edx + 8) = edi;
    eax = ZX8(LO8(ecx));
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(ebp + -8)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, MEM32(ebp + -8) (32-bit) */
    MEM8(ebp + -1) = LO8(ecx);
    if (CMP_B(_fa, _fb)) { RECOMP_BACK_EDGE(0x00100DDEu); goto loc_00100D85; } /* jb: below (unsigned <) */

loc_00100DE0: ;
    edx = MEM32(esi + 0x2C);
    eax = ZX8(LO8(ecx));
    eax = (uint32_t)(eax) << ((6) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    { uint32_t _d = MEM32(eax + edx + -56), _r = _d & 0;
      MEM32(eax + edx + -56) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    eax = MEM32(esi + 0x2C);
    SET_LO8(ecx, LO8(ecx) - 1);
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */
    MEM8(eax + 0x2D) = LO8(ecx);
    ecx = MEM32(ebp + -20);
    edx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100E00u); RECOMP_ABI_CALL(0x0010024Fu, sub_0010024F); /* call 0x0010024F */

loc_00100E00: ;
    edi = eax;
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edi, 0 (32-bit) */
    if (CMP_L(_fas, _fbs)) goto loc_00100E0B; /* jl: less (signed <) */

loc_00100E06: ;
    MEM32(ebx + 0x10) = esi;
    goto loc_00100E1F;

loc_00100E0B: ;
    { uint32_t _d = MEM32(ebx + 0x10), _r = _d & 0;
      MEM32(ebx + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    ecx = MEM32(0x1F38C8);
    eax = MEM32(ebp + -12);
    MEM32(eax) = ecx;
    MEM32(0x1F38C8) = eax;

loc_00100E1F: ;
    POP32(esp, esi);

loc_00100E20: ;
    SET_LO8(ecx, MEM8(ebp + -2));
    MEM32(ebx + 4) = edi;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x00100E2Cu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100E26u); } /* indirect call */
    }

loc_00100E2C: ;
    eax = edi;
    POP32(esp, edi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_00100E32
 * Original: 0x00100E32 - 0x00100E76 (68 bytes, 27 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00100E32(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_00100E32: ;
    PUSH32(esp, ebx);
    PUSH32(esp, ebp);
    PUSH32(esp, esi);
    esi = edx;
    ebp = MEM32(esi + 0x10);
    PUSH32(esp, edi);
    edi = ecx;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x00100E43u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100E3Du); } /* indirect call */
    }

loc_00100E43: ;
    edx = ebp;
    ecx = edi;
    SET_LO8(ebx, LO8(eax));
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100E4Eu); RECOMP_ABI_CALL(0x0010042Bu, sub_0010042B); /* call 0x0010042B */

loc_00100E4E: ;
    edx = ebp;
    ecx = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100E57u); RECOMP_ABI_CALL(0x000FF075u, sub_000FF075); /* call 0x000FF075 */

loc_00100E57: ;
    eax = edi + 0x434;
    ecx = MEM32(eax);
    MEM32(esi + 0x14) = ecx;
    SET_LO8(ecx, LO8(ebx));
    MEM32(eax) = esi;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x00100E6Cu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100E66u); } /* indirect call */
    }

loc_00100E6C: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebp);
    eax = 0x40000000;
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_00100E76
 * Original: 0x00100E76 - 0x00100EFF (137 bytes, 52 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00100E76(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_00100E76: ;
    PUSH32(esp, ebx);
    PUSH32(esp, ebp);
    ebp = edx;
    PUSH32(esp, esi);
    esi = MEM32(ebp + 0x10);
    SET_LO8(eax, MEM8(esi + 0x25));
    ebx = ZX8(MEM8(esi + 0x26));
    ecx = ZX8(LO8(eax));
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    ebx = ebx - ecx;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    ecx = ZX8(MEM8(esi + 0x24));
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ebx = ebx + ecx;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100ED8; /* je: equal / zero */

loc_00100E94: ;
    PUSH32(esp, edi);

loc_00100E95: ;
    ecx = ZX8(MEM8(esi + 0x24));
    eax = ebx;
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    { uint64_t _dividend = ((uint64_t)edx << 32) | eax; uint32_t _dv = (uint32_t)(ecx);
      eax = (uint32_t)(_dividend / _dv);
      edx = (uint32_t)(_dividend % _dv); }
    { uint32_t _r = MEM8(esi + 0x25) - 1;
      MEM8(esi + 0x25) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */ }
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 1);
    ebx = edx;
    edi = ebx;
    edi = (uint32_t)(edi) << ((6) & 31u);
    _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    { uint32_t _s = MEM32(esi + 0x2C);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      edi = edi + _s;
      _fa = (uint32_t)(edi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    ebx++;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    PUSH32(esp, MEM32(edi + 4));
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101ABC); PUSH32(esp, 0x00100EB8u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100EB2u); } /* indirect call */
    }

loc_00100EB8: ;
    eax = MEM32(edi + 0xC);
    ecx = MEM32(edi + 4);
    ecx = ecx ^ eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)((ecx) & (0xFFFFF000u)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test ecx, 0xFFFFF000u (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00100ED1; /* je: equal / zero */

loc_00100EC8: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 1);
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101ABC); PUSH32(esp, 0x00100ED1u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100ECBu); } /* indirect call */
    }

loc_00100ED1: ;
    _fa = (uint32_t)(MEM8(esi + 0x25)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(esi + 0x25), 0 (8-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x00100ED5u); goto loc_00100E95; } /* jne: not equal / not zero */

loc_00100ED7: ;
    POP32(esp, edi);

loc_00100ED8: ;
    eax = ZX8(MEM8(esi + 0x24));
    { uint32_t _r = MEM8(esi + 0x25) - 1;
      MEM8(esi + 0x25) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */ }
    eax = (uint32_t)(eax) << ((6) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esi = esi - eax;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    eax = MEM32(0x1F38C8);
    MEM32(esi) = eax;
    MEM32(0x1F38C8) = esi;
    { uint32_t _d = MEM32(ebp + 4), _r = _d & 0;
      MEM32(ebp + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, ebp);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00100EFBu); RECOMP_ABI_CALL(0x000FCD37u, sub_000FCD37); /* call 0x000FCD37 */

loc_00100EFB: ;
    POP32(esp, esi);
    POP32(esp, ebp);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_00100EFF
 * Original: 0x00100EFF - 0x00101066 (359 bytes, 130 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_00100EFF(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_00100EFF: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x24) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x24;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    { uint32_t _d = MEM32(ebp + -20), _r = _d & 0;
      MEM32(ebp + -20) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, esi);
    esi = edx;
    PUSH32(esp, edi);
    edi = MEM32(esi + 0x10);
    MEM32(ebp + -16) = esi;
    MEM32(ebp + -36) = ecx;
    MEM32(ebp + -32) = edi;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x00100F1Fu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100F19u); } /* indirect call */
    }

loc_00100F1F: ;
    SET_LO8(ecx, MEM8(edi + 0x24));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fb = (uint32_t)(MEM8(edi + 0x25)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ecx), MEM8(edi + 0x25) (8-bit) */
    MEM8(ebp + -1) = LO8(eax);
    if (CMP_NE(_fa, _fb)) goto loc_00100F36; /* jne: not equal / not zero */

loc_00100F2A: ;
    MEM32(ebp + -20) = 0xC0000D00u;
    goto loc_0010104B;

loc_00100F36: ;
    eax = ZX8(MEM8(edi + 0x26));
    PUSH32(esp, ebx);
    ebx = eax;
    ebx = (uint32_t)(ebx) << ((6) & 31u);
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    { uint32_t _s = MEM32(edi + 0x2C);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      ebx = ebx + _s;
      _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    edx = ((int32_t)eax < 0) ? 0xFFFFFFFF : 0; /* cdq */
    ecx = ZX8(LO8(ecx));
    { int64_t _dividend = ((int64_t)(int32_t)edx << 32) | eax; int32_t _dv = (int32_t)(ecx);
      eax = (uint32_t)((int32_t)(_dividend / _dv));
      edx = (uint32_t)((int32_t)(_dividend % _dv)); }
    esi = MEM32(esi + 0x18);
    { uint32_t _d = MEM32(ebp + -12), _r = _d & 0;
      MEM32(ebp + -12) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM32(ebp + -28) = esi;
    MEM8(edi + 0x26) = LO8(edx);
    eax = MEM32(esi + 0x18);
    MEM32(ebx + 0x24) = eax;
    eax = MEM32(esi + 0x1C);
    MEM32(ebx + 0x28) = eax;
    eax = MEM32(ebp + -16);
    MEM32(ebx + 0x20) = edi;
    eax = ZX8(MEM8(eax + 0x14));
    eax = (uint32_t)(eax) << ((0x15) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    { uint32_t _s = MEM32(ebx);
      eax = eax ^ _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    eax = eax & 0xE00000;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint32_t _d = MEM32(ebx), _r = _d ^ eax;
      MEM32(ebx) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    ecx = MEM32(esi);
    eax = MEM32(ebx);
    ecx--;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    ecx = (uint32_t)(ecx) << ((0x18) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    ecx = ecx ^ eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ecx = ecx & 0x7000000;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx = ecx ^ eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM32(ebx) = ecx;
    eax = MEM32(esi + 4);
    eax = eax & 0xFFF;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(MEM32(esi)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi), 0 (32-bit) */
    MEM32(ebp + -24) = eax;
    if (CMP_BE(_fa, _fb)) goto loc_00100FC8; /* jbe: below or equal (unsigned <=) */

loc_00100F9D: ;
    ecx = esi + 8;
    MEM32(ebp + -8) = ecx;
    ecx = ebx + 0x10;

loc_00100FA6: ;
    edx = eax;
    SET_LO16(edx, LO16(edx) | ((0xE000) & 0xFFFFu));
    _fa = (uint32_t)(LO16(edx)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* or result */
    MEM16(ecx) = LO16(edx);
    edx = MEM32(ebp + -8);
    edx = ZX16(MEM16(edx));
    { uint32_t _d = MEM32(ebp + -8), _r = _d + 2;
      _fb = (uint32_t)(2) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      MEM32(ebp + -8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    _fb = (uint32_t)(edx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + edx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    { uint32_t _r = MEM32(ebp + -12) + 1;
      MEM32(ebp + -12) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu;
      _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */ }
    edx = MEM32(ebp + -12);
    ecx++;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    ecx++;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(MEM32(esi)) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, MEM32(esi) (32-bit) */
    if (CMP_B(_fa, _fb)) { RECOMP_BACK_EDGE(0x00100FC6u); goto loc_00100FA6; } /* jb: below (unsigned <) */

loc_00100FC8: ;
    { uint32_t _s = MEM32(ebp + -24);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      eax = eax - _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0);
    PUSH32(esp, eax);
    PUSH32(esp, MEM32(esi + 4));
    MEM32(ebp + -24) = eax;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A3C); PUSH32(esp, 0x00100FDAu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100FD4u); } /* indirect call */
    }

loc_00100FDA: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, MEM32(esi + 4));
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A40); PUSH32(esp, 0x00100FE3u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100FDDu); } /* indirect call */
    }

loc_00100FE3: ;
    ecx = MEM32(ebp + -24);
    MEM32(ebx + 4) = eax;
    eax = MEM32(esi + 4);
    eax = eax + ecx + -1;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A40); PUSH32(esp, 0x00100FF7u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00100FF1u); } /* indirect call */
    }

loc_00100FF7: ;
    MEM32(ebx + 0xC) = eax;
    _fa = (uint32_t)((MEM8(edi + 0x10)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edi + 0x10), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00101010; /* je: equal / zero */

loc_00101000: ;
    esi = ebx + 0x10;
    edi = ebx + 0x30;
    MEM32(edi) = MEM32(esi); esi += RECOMP_DF_STEP(4); edi += RECOMP_DF_STEP(4); /* movsd */
    MEM32(edi) = MEM32(esi); esi += RECOMP_DF_STEP(4); edi += RECOMP_DF_STEP(4); /* movsd */
    MEM32(edi) = MEM32(esi); esi += RECOMP_DF_STEP(4); edi += RECOMP_DF_STEP(4); /* movsd */
    MEM32(edi) = MEM32(esi); esi += RECOMP_DF_STEP(4); edi += RECOMP_DF_STEP(4); /* movsd */
    esi = MEM32(ebp + -28);
    edi = MEM32(ebp + -32);

loc_00101010: ;
    _fa = (uint32_t)((MEM8(edi + 0x10)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edi + 0x10), 2 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00101036; /* je: equal / zero */

loc_00101016: ;
    ecx = MEM32(ebp + -36);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x0010101Eu); RECOMP_ABI_CALL(0x0010063Au, sub_0010063A); /* call 0x0010063A */

loc_0010101E: ;
    ecx = MEM32(edi + 0x28);
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    edx = ecx;
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    edx = edx - eax;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    if (CMP_LE(_fas, _fbs)) goto loc_0010102C; /* jle: less or equal (signed <=) */

loc_0010102A: ;
    eax = ecx;

loc_0010102C: ;
    MEM16(ebx) = LO16(eax);
    ecx = MEM32(esi);
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    MEM32(edi + 0x28) = ecx;

loc_00101036: ;
    { uint32_t _r = MEM8(edi + 0x25) + 1;
      MEM8(edi + 0x25) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    SET_LO8(eax, MEM8(edi + 0x25));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(MEM8(edi + 0x24)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), MEM8(edi + 0x24) (8-bit) */
    esi = MEM32(ebp + -16);
    if (CMP_EQ(_fa, _fb)) goto loc_0010104A; /* je: equal / zero */

loc_00101044: ;
    eax = MEM32(ebx + 8);
    MEM32(edi + 4) = eax;

loc_0010104A: ;
    POP32(esp, ebx);

loc_0010104B: ;
    SET_LO8(ecx, MEM8(ebp + -1));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x00101054u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x0010104Eu); } /* indirect call */
    }

loc_00101054: ;
    edi = MEM32(ebp + -20);
    PUSH32(esp, esi);
    MEM32(esi + 4) = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00101060u); RECOMP_ABI_CALL(0x000FCD37u, sub_000FCD37); /* call 0x000FCD37 */

loc_00101060: ;
    eax = edi;
    POP32(esp, edi);
    POP32(esp, esi);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_00101066
 * Original: 0x00101066 - 0x00101185 (287 bytes, 98 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_00101066(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_00101066: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x18) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x18;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    { uint32_t _d = MEM32(ebp + -16), _r = _d & 0;
      MEM32(ebp + -16) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    PUSH32(esp, ebx);
    ebx = MEM32(0x1019E4);
    PUSH32(esp, esi);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, edi);
    edi = edx;
    esi = MEM32(edi + 0x10);
    MEM32(ebp + -12) = edi;
    MEM32(ebp + -8) = ecx;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = ebx; PUSH32(esp, 0x00101086u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00101084u); } /* indirect call */
    }

loc_00101086: ;
    _fa = (uint32_t)((MEM8(esi + 0x10)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0x10), 2 (8-bit) */
    MEM8(ebp + -1) = LO8(eax);
    if (CMP_EQ(_fa, _fb)) goto loc_00101099; /* je: equal / zero */

loc_0010108F: ;
    esi = 0xC0000E00u;
    goto loc_00101165;

loc_00101099: ;
    ecx = MEM32(ebp + -8);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001010A1u); RECOMP_ABI_CALL(0x0010063Au, sub_0010063A); /* call 0x0010063A */

loc_001010A1: ;
    SET_LO8(edx, MEM8(esi + 0x10));
    _fa = (uint32_t)((LO8(edx)) & (4)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test LO8(edx), 4 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001010E3; /* je: equal / zero */

loc_001010A9: ;
    SET_LO8(edx, LO8(edx) & ((0xFB) & 0xFFu));
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    _fa = (uint32_t)(MEM32(esi + 0x1C)) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x1C), eax (32-bit) */
    MEM8(esi + 0x10) = LO8(edx);
    if (CMP_NE(_fa, _fb)) goto loc_001010DB; /* jne: not equal / not zero */

loc_001010B4: ;
    SET_LO8(ecx, MEM8(ebp + -1));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x001010BDu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x001010B7u); } /* indirect call */
    }

loc_001010BD: ;
    { uint32_t _d = MEM32(ebp + -20), _r = _d | 0xFFFFFFFFu;
      MEM32(ebp + -20) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */ }
    eax = ebp + -24;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, eax);
    PUSH32(esp, 0);
    PUSH32(esp, 0);
    MEM32(ebp + -24) = 0xFFFFD8F0u;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101990); PUSH32(esp, 0x001010D6u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x001010D0u); } /* indirect call */
    }

loc_001010D6: ;
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = ebx; PUSH32(esp, 0x001010D8u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x001010D6u); } /* indirect call */
    }

loc_001010D8: ;
    MEM8(ebp + -1) = LO8(eax);

loc_001010DB: ;
    ecx = MEM32(ebp + -8);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001010E3u); RECOMP_ABI_CALL(0x0010063Au, sub_0010063A); /* call 0x0010063A */

loc_001010E3: ;
    _fa = (uint32_t)((MEM8(esi + 0x10)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0x10), 1 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001010F8; /* je: equal / zero */

loc_001010E9: ;
    SET_LO8(ecx, MEM8(esi + 0x24));
    _fa = (uint32_t)(LO8(ecx)) & 0xFFu; _fb = (uint32_t)(MEM8(esi + 0x25)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ecx), MEM8(esi + 0x25) (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001010F8; /* je: equal / zero */

loc_001010F1: ;
    esi = 0xC0001000u;
    goto loc_00101165;

loc_001010F8: ;
    _fa = (uint32_t)((MEM8(edi + 0x18)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edi + 0x18), 1 (8-bit) */
    ecx = eax + 1;
    if (CMP_NE(_fa, _fb)) goto loc_00101113; /* jne: not equal / not zero */

loc_00101101: ;
    edx = MEM32(edi + 0x14);
    eax = edx;
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fas < 0)) goto loc_0010117E; /* js: sign (negative) */

loc_0010110A: ;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0x400) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0x400 (32-bit) */
    if (CMP_G(_fas, _fbs)) goto loc_0010117E; /* jg: greater (signed >) */

loc_00101111: ;
    ecx = edx;

loc_00101113: ;
    SET_LO8(edx, MEM8(esi + 0x24));
    SET_LO8(eax, LO8(edx));
    { uint32_t _s = MEM8(esi + 0x25);
      _fb = (uint32_t)(_s) & 0xFFu; _fbs = (int32_t)(int8_t)(_fb); /* sub source, before the write */
      SET_LO8(eax, LO8(eax) - _s);
      _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* sub result */ }
    edi = ZX8(LO8(edx));
    { uint32_t _s = MEM8(esi + 0x26);
      _fb = (uint32_t)(_s) & 0xFFu; _fbs = (int32_t)(int8_t)(_fb); /* add source, before the write */
      SET_LO8(eax, LO8(eax) + _s);
      _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* add result */ }
    eax = ZX8(LO8(eax));
    edx = ((int32_t)eax < 0) ? 0xFFFFFFFF : 0; /* cdq */
    { int64_t _dividend = ((int64_t)(int32_t)edx << 32) | eax; int32_t _dv = (int32_t)(edi);
      eax = (uint32_t)((int32_t)(_dividend / _dv));
      edx = (uint32_t)((int32_t)(_dividend % _dv)); }
    edi = MEM32(esi + 0x2C);

loc_0010112A: ;
    edx = ZX8(LO8(edx));
    eax = edx;
    eax = (uint32_t)(eax) << ((6) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    MEM16(edi + eax) = LO16(ecx);
    edi = MEM32(esi + 0x2C);
    eax = ZX8(MEM8(edi + eax + 3));
    ebx = ZX8(MEM8(esi + 0x24));
    eax = eax & 7;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx = ecx + eax + 1;
    eax = edx + 1;
    edx = ((int32_t)eax < 0) ? 0xFFFFFFFF : 0; /* cdq */
    { int64_t _dividend = ((int64_t)(int32_t)edx << 32) | eax; int32_t _dv = (int32_t)(ebx);
      eax = (uint32_t)((int32_t)(_dividend / _dv));
      edx = (uint32_t)((int32_t)(_dividend % _dv)); }
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fb = (uint32_t)(MEM8(esi + 0x26)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(edx), MEM8(esi + 0x26) (8-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x00101152u); goto loc_0010112A; } /* jne: not equal / not zero */

loc_00101154: ;
    { uint32_t _d = MEM8(esi + 1), _r = _d & ((0xBF) & 0xFFu);
      MEM8(esi + 1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0x10), _r = _d | ((2) & 0xFFu);
      MEM8(esi + 0x10) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    edi = MEM32(ebp + -12);
    MEM32(esi + 0x28) = ecx;
    esi = MEM32(ebp + -16);

loc_00101165: ;
    SET_LO8(ecx, MEM8(ebp + -1));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x0010116Eu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00101168u); } /* indirect call */
    }

loc_0010116E: ;
    PUSH32(esp, edi);
    MEM32(edi + 4) = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00101177u); RECOMP_ABI_CALL(0x000FCD37u, sub_000FCD37); /* call 0x000FCD37 */

loc_00101177: ;
    POP32(esp, edi);
    eax = esi;
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

loc_0010117E: ;
    esi = 0xC0000B00u;
    { RECOMP_BACK_EDGE(0x00101183u); goto loc_00101165; }

}

/**
 * sub_00101185
 * Original: 0x00101185 - 0x001011DF (90 bytes, 37 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00101185(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_00101185: ;
    PUSH32(esp, ecx);
    PUSH32(esp, ebx);
    PUSH32(esp, ebp);
    PUSH32(esp, esi);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, edi);
    edi = edx;
    esi = MEM32(edi + 0x10);
    ebx = ecx;
    ebp = 0; /* xor self */
    _fa = (uint32_t)(ebp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x00101199u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00101193u); } /* indirect call */
    }

loc_00101199: ;
    _fa = (uint32_t)((MEM8(esi + 0x10)) & (2)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(esi + 0x10), 2 (8-bit) */
    MEM8(esp + 0x13) = LO8(eax);
    if (CMP_EQ(_fa, _fb)) goto loc_001011BF; /* je: equal / zero */

loc_001011A3: ;
    { uint32_t _d = MEM8(esi + 1), _r = _d | ((0x40) & 0xFFu);
      MEM8(esi + 1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }
    ecx = ebx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001011AEu); RECOMP_ABI_CALL(0x0010063Au, sub_0010063A); /* call 0x0010063A */

loc_001011AE: ;
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    MEM32(esi + 0x1C) = eax;
    SET_LO8(eax, MEM8(esi + 0x10));
    SET_LO8(eax, LO8(eax) & ((0xFD) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */
    SET_LO8(eax, LO8(eax) | ((4) & 0xFFu));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */
    MEM8(esi + 0x10) = LO8(eax);
    goto loc_001011C4;

loc_001011BF: ;
    ebp = 0xC0000F00u;

loc_001011C4: ;
    SET_LO8(ecx, MEM8(esp + 0x13));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x001011CEu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x001011C8u); } /* indirect call */
    }

loc_001011CE: ;
    PUSH32(esp, edi);
    MEM32(edi + 4) = ebp;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001011D7u); RECOMP_ABI_CALL(0x000FCD37u, sub_000FCD37); /* call 0x000FCD37 */

loc_001011D7: ;
    POP32(esp, edi);
    POP32(esp, esi);
    eax = ebp;
    POP32(esp, ebp);
    POP32(esp, ebx);
    POP32(esp, ecx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_001011DF
 * Original: 0x001011DF - 0x001012CF (240 bytes, 97 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_001011DF(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_001011DF: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x2C) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x2C;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    PUSH32(esp, ebx);
    ebx = edx;
    eax = MEM32(ebx);
    PUSH32(esp, esi);
    edx = MEM32(ebx + 0x20);
    { uint32_t _d = MEM32(ebx + 8), _r = _d & 0;
      MEM32(ebx + 8) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    esi = eax;
    esi = (uint32_t)(esi) >> ((0x1C) & 31u);
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    MEM32(ebp + -44) = esi;
    eax = (uint32_t)(eax) >> ((0x18) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    eax = eax & 7;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    PUSH32(esp, edi);
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    MEM32(ebp + -40) = eax;
    eax = MEM32(ebx + 0x28);
    esi = ebx + 0x10;
    MEM32(ebp + -8) = esi;
    edi = ebp + -36;
    MEM32(edi) = MEM32(esi); esi += RECOMP_DF_STEP(4); edi += RECOMP_DF_STEP(4); /* movsd */
    MEM32(edi) = MEM32(esi); esi += RECOMP_DF_STEP(4); edi += RECOMP_DF_STEP(4); /* movsd */
    MEM32(edi) = MEM32(esi); esi += RECOMP_DF_STEP(4); edi += RECOMP_DF_STEP(4); /* movsd */
    MEM32(ebp + -16) = eax;
    eax = MEM32(ebx + 0x24);
    MEM32(edi) = MEM32(esi); esi += RECOMP_DF_STEP(4); edi += RECOMP_DF_STEP(4); /* movsd */
    edi = MEM32(edx + 0x2C);
    MEM32(ebp + -20) = eax;
    eax = ZX8(MEM8(ebx + 0x2D));
    esi = ebx;
    { uint32_t _s = MEM32(0x1F38A0);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      esi = esi - _s;
      _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    eax = (uint32_t)(eax) << ((6) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    MEM32(eax + edi + 8) = esi;
    _fa = (uint32_t)((MEM8(edx + 0x10)) & (1)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* test MEM8(edx + 0x10), 1 (8-bit) */
    MEM32(ebp + -4) = edx;
    MEM32(ebp + -12) = esi;
    if (CMP_EQ(_fa, _fb)) goto loc_00101286; /* je: equal / zero */

loc_00101240: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00101245u); RECOMP_ABI_CALL(0x0010063Au, sub_0010063A); /* call 0x0010063A */

loc_00101245: ;
    ecx = MEM32(ebp + -4);
    esi = eax;
    eax = MEM32(ecx + 0x28);
    esi++;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    edx = eax;
    _fb = (uint32_t)(esi) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    edx = edx - esi;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fas < 0)) goto loc_00101256; /* js: sign (negative) */

loc_00101254: ;
    esi = eax;

loc_00101256: ;
    edi = MEM32(ebp + -8);
    MEM16(ebx) = LO16(esi);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(eax, MEM8(ebx + 3));
    eax = eax & 7;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax + esi + 1;
    MEM32(ecx + 0x28) = eax;
    esi = ebx + 0x30;
    MEM32(edi) = MEM32(esi); esi += RECOMP_DF_STEP(4); edi += RECOMP_DF_STEP(4); /* movsd */
    MEM32(edi) = MEM32(esi); esi += RECOMP_DF_STEP(4); edi += RECOMP_DF_STEP(4); /* movsd */
    MEM32(edi) = MEM32(esi); esi += RECOMP_DF_STEP(4); edi += RECOMP_DF_STEP(4); /* movsd */
    MEM32(edi) = MEM32(esi); esi += RECOMP_DF_STEP(4); edi += RECOMP_DF_STEP(4); /* movsd */
    eax = ZX8(MEM8(ecx + 0x26));
    esi = ZX8(MEM8(ecx + 0x24));
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    edx = ((int32_t)eax < 0) ? 0xFFFFFFFF : 0; /* cdq */
    { int64_t _dividend = ((int64_t)(int32_t)edx << 32) | eax; int32_t _dv = (int32_t)(esi);
      eax = (uint32_t)((int32_t)(_dividend / _dv));
      edx = (uint32_t)((int32_t)(_dividend % _dv)); }
    esi = MEM32(ebp + -12);
    MEM8(ecx + 0x26) = LO8(edx);
    goto loc_001012BD;

loc_00101286: ;
    edi = MEM32(0x101ABC);
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 1);
    PUSH32(esp, MEM32(ebx + 4));
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = edi; PUSH32(esp, 0x00101293u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00101291u); } /* indirect call */
    }

loc_00101293: ;
    eax = MEM32(ebx + 0xC);
    ecx = MEM32(ebx + 4);
    ecx = ecx ^ eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)((ecx) & (0xFFFFF000u)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* test ecx, 0xFFFFF000u (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001012A8; /* je: equal / zero */

loc_001012A3: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 1);
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = edi; PUSH32(esp, 0x001012A8u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x001012A6u); } /* indirect call */
    }

loc_001012A8: ;
    ecx = MEM32(ebp + -4);
    SET_LO8(eax, MEM8(ecx + 0x25));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(MEM8(ecx + 0x24)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), MEM8(ecx + 0x24) (8-bit) */
    SET_LO8(edx, (CMP_EQ(_fa, _fb)) ? 1 : 0); /* sete */
    SET_LO8(eax, LO8(eax) - 1);
    _fa = (uint32_t)(LO8(eax)) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */
    _fa = (uint32_t)(LO8(edx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(edx), 0 (8-bit) */
    MEM8(ecx + 0x25) = LO8(eax);
    if (CMP_EQ(_fa, _fb)) goto loc_001012C0; /* je: equal / zero */

loc_001012BD: ;
    MEM32(ecx + 4) = esi;

loc_001012C0: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, MEM32(ebp + -16));
    eax = ebp + -44;
    PUSH32(esp, eax);
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(ebp + -20); PUSH32(esp, 0x001012CAu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x001012C7u); } /* indirect call */
    }

loc_001012CA: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_001012CF
 * Original: 0x001012CF - 0x001012EF (32 bytes, 9 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_001012CF(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_001012CF: ;
    eax = MEM32(0x1F38AC);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001012E1; /* je: equal / zero */

loc_001012D8: ;
    ecx = MEM32(eax + 0x14);
    MEM32(0x1F38AC) = ecx;

loc_001012E1: ;
    SET_LO8(ecx, MEM8(esp + 4));
    { uint32_t _d = MEM8(eax + 2), _r = _d & ((0xFE) & 0xFFu);
      MEM8(eax + 2) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM8(eax + 0x1F) = LO8(ecx);
    esp += 8; return; /* ret 4 */

}

/**
 * sub_001012EF
 * Original: 0x001012EF - 0x0010130E (31 bytes, 9 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_001012EF(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_001012EF: ;
    SET_LO16(eax, MEM16(esp + 4));
    _fa = (uint32_t)(MEM16(0x1F38C2)) & 0xFFFFu; _fb = (uint32_t)(LO16(eax)) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp MEM16(0x1F38C2), LO16(eax) (16-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_00101301; /* jae: above or equal (unsigned >=) */

loc_001012FD: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    goto loc_0010130B;

loc_00101301: ;
    { uint32_t _d = MEM16(0x1F38C2), _r = _d - LO16(eax);
      _fb = (uint32_t)(LO16(eax)) & 0xFFFFu; _fbs = (int32_t)(int16_t)(_fb); /* sub source, before the write */
      MEM16(0x1F38C2) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* sub result */ }
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */

loc_0010130B: ;
    esp += 8; return; /* ret 4 */

}

/**
 * sub_0010130E
 * Original: 0x0010130E - 0x0010132D (31 bytes, 9 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_0010130E(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_0010130E: ;
    SET_LO16(eax, MEM16(esp + 4));
    _fa = (uint32_t)(MEM16(0x1F38C6)) & 0xFFFFu; _fb = (uint32_t)(LO16(eax)) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp MEM16(0x1F38C6), LO16(eax) (16-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_00101320; /* jae: above or equal (unsigned >=) */

loc_0010131C: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    goto loc_0010132A;

loc_00101320: ;
    { uint32_t _d = MEM16(0x1F38C6), _r = _d - LO16(eax);
      _fb = (uint32_t)(LO16(eax)) & 0xFFFFu; _fbs = (int32_t)(int16_t)(_fb); /* sub source, before the write */
      MEM16(0x1F38C6) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* sub result */ }
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */

loc_0010132A: ;
    esp += 8; return; /* ret 4 */

}

/**
 * sub_0010132D
 * Original: 0x0010132D - 0x00101360 (51 bytes, 23 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_0010132D(void)
{
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_0010132D: ;
    ecx = MEM32(ecx + 0x14);
    PUSH32(esp, esi);
    esi = edx;
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO16(edx, MEM16(esi + 2));
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    edx = edx & 0x7FF;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00101355; /* je: equal / zero */

loc_00101345: ;
    PUSH32(esp, edi);
    edi = ZX16(LO16(edx));
    edx = 0; /* xor self */
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax = ecx;
    { uint64_t _dividend = ((uint64_t)edx << 32) | eax; uint32_t _dv = (uint32_t)(edi);
      eax = (uint32_t)(_dividend / _dv);
      edx = (uint32_t)(_dividend % _dv); }
    POP32(esp, edi);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00101355; /* je: equal / zero */

loc_00101354: ;
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */

loc_00101355: ;
    _fa = (uint32_t)(MEM8(esi + 0x11)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(esi + 0x11), 0 (8-bit) */
    POP32(esp, esi);
    if (CMP_NE(_fa, _fb)) goto loc_0010135F; /* jne: not equal / not zero */

loc_0010135C: ;
    _fb = (uint32_t)(3) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + 3;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */

loc_0010135F: ;
    esp += 4; return; /* ret */

}

/**
 * sub_00101360
 * Original: 0x00101360 - 0x0010139A (58 bytes, 25 insns)
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00101360(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_00101360: ;
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    esi = ecx;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, MEM32(esi));
    edi = edx;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A40); PUSH32(esp, 0x0010136Fu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00101369u); } /* indirect call */
    }

loc_0010136F: ;
    ecx = MEM32(esi);
    ecx = ecx & 0xFFF;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    edx = 0x1000;
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    edx = edx - ecx;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    ecx = MEM32(esp + 0x10);
    MEM32(ecx) = edx;
    ebx = MEM32(edi);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(ebx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, ebx (32-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_0010138C; /* jbe: below or equal (unsigned <=) */

loc_0010138A: ;
    MEM32(ecx) = ebx;

loc_0010138C: ;
    edx = MEM32(ecx);
    { uint32_t _d = MEM32(edi), _r = _d - edx;
      _fb = (uint32_t)(edx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      MEM32(edi) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    ecx = MEM32(ecx);
    { uint32_t _d = MEM32(esi), _r = _d + ecx;
      _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      MEM32(esi) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_0010139A
 * Original: 0x0010139A - 0x00101698 (766 bytes, 247 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_0010139A(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_0010139A: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    _fb = (uint32_t)(0x28) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    esp = esp - 0x28;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    PUSH32(esp, ebx);
    ebx = edx;
    SET_LO16(eax, MEM16(ebx + 2));
    PUSH32(esp, esi);
    PUSH32(esp, edi);
    edi = MEM32(ebp + 8);
    MEM32(ebp + -32) = ecx;
    SET_LO8(ecx, MEM8(ecx + 0x45C));
    MEM8(ebp + -24) = LO8(ecx);
    eax = eax & 0x7FF;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    MEM32(ebp + -40) = eax;
    eax = MEM32(edi + 0x14);
    MEM32(ebp + -16) = eax;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    { uint32_t _d = MEM8(ebp + 0xB), _r = _d & LO8(eax);
      MEM8(ebp + 0xB) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _r = MEM8(ebx + 0x26) - 1;
      MEM8(ebx + 0x26) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */ }
    { uint32_t _r = MEM8(ebx + 0x27) + 1;
      MEM8(ebx + 0x27) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    SET_LO16(ecx, MEM16(edi + 0x22));
    SET_LO16(ecx, LO16(ecx) & ((0xFFFD) & 0xFFFFu));
    _fa = (uint32_t)(LO16(ecx)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* and result */
    SET_LO16(ecx, LO16(ecx) | ((4) & 0xFFFFu));
    _fa = (uint32_t)(LO16(ecx)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* or result */
    MEM16(edi + 0x22) = LO16(ecx);
    esi = MEM32(ebx + 4);
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, eax (32-bit) */
    MEM32(ebp + -20) = eax;
    MEM32(ebp + -28) = eax;
    MEM32(ebp + -12) = eax;
    MEM32(ebp + -8) = eax;
    if (CMP_EQ(_fa, _fb)) goto loc_00101400; /* je: equal / zero */

loc_001013F7: ;
    eax = MEM32(0x1F38A0);
    _fb = (uint32_t)(eax) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    esi = esi + eax;
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    goto loc_00101419;

loc_00101400: ;
    PUSH32(esp, MEM32(ebp + -24));
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00101408u); RECOMP_ABI_CALL(0x001012CFu, sub_001012CF); /* call 0x001012CF */

loc_00101408: ;
    esi = eax;
    eax = MEM32(esi + 0x10);
    { uint32_t _s = MEM32(ebx + 8);
      eax = eax ^ _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    eax = eax & 0xF;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint32_t _s = MEM32(esi + 0x10);
      eax = eax ^ _s;
      _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    MEM32(ebx + 8) = eax;

loc_00101419: ;
    _fa = (uint32_t)(MEM8(ebx + 0x11)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebx + 0x11), 0 (8-bit) */
    MEM32(ebp + -4) = esi;
    if (CMP_NE(_fa, _fb)) goto loc_00101488; /* jne: not equal / not zero */

loc_00101422: ;
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO8(eax, 0xFE);
    { uint32_t _s = MEM8(ebp + -24);
      _fb = (uint32_t)(_s) & 0xFFu; _fbs = (int32_t)(int8_t)(_fb); /* sub source, before the write */
      SET_LO8(eax, LO8(eax) - _s);
      _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* sub result */ }
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x0010142Fu); RECOMP_ABI_CALL(0x001012CFu, sub_001012CF); /* call 0x001012CF */

loc_0010142F: ;
    ecx = MEM32(edi + 0x28);
    PUSH32(esp, MEM32(ebp + -24));
    MEM32(eax) = ecx;
    ecx = MEM32(edi + 0x2C);
    MEM32(ebp + -36) = eax;
    MEM32(eax + 4) = ecx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00101445u); RECOMP_ABI_CALL(0x001012CFu, sub_001012CF); /* call 0x001012CF */

loc_00101445: ;
    esi = eax;
    eax = MEM32(ebp + -4);
    ecx = MEM32(eax);
    ecx = ecx & 0x3FFFF;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx = ecx | 0xE2E00000u;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(eax) = ecx;
    ecx = MEM32(ebp + -36);
    edx = MEM32(ecx + 0x10);
    MEM32(eax + 4) = edx;
    edx = MEM32(esi + 0x10);
    MEM32(eax + 8) = edx;
    ecx = MEM32(ecx + 0x10);
    { uint32_t _d = MEM8(eax + 0x1C), _r = _d & ((0) & 0xFFu);
      MEM8(eax + 0x1C) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    _fb = (uint32_t)(7) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + 7;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    { uint32_t _d = MEM8(eax + 0x1D), _r = _d & ((0) & 0xFFu);
      MEM8(eax + 0x1D) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    MEM8(ebp + 0xB) = 2;
    MEM32(eax + 0xC) = ecx;
    MEM32(eax + 0x14) = ebx;
    MEM8(eax + 0x1E) = 1;
    MEM32(eax + 0x18) = edi;

loc_00101488: ;
    _fa = (uint32_t)(MEM32(ebp + -16)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + -16), 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001014A4; /* je: equal / zero */

loc_0010148E: ;
    { uint32_t _icall_esp = g_esp;
    PUSH32(esp, 0);
    PUSH32(esp, MEM32(ebp + -16));
    PUSH32(esp, MEM32(edi + 0x18));
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x101A3C); PUSH32(esp, 0x0010149Cu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x00101496u); } /* indirect call */
    }

loc_0010149C: ;
    eax = MEM32(edi + 0x18);
    MEM32(ebp + -36) = eax;
    goto loc_001014A8;

loc_001014A4: ;
    MEM8(edi + 0x1C) = 1;

loc_001014A8: ;
    _fa = (uint32_t)(MEM32(ebp + -16)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + -16), 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001015C3; /* je: equal / zero */

loc_001014B2: ;
    eax = ebp + -20;
    PUSH32(esp, eax);
    edx = ebp + -16;
    ecx = ebp + -36;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001014C1u); RECOMP_ABI_CALL(0x00101360u, sub_00101360); /* call 0x00101360 */

loc_001014C1: ;
    MEM32(ebp + -4) = eax;

loc_001014C4: ;
    edx = MEM32(ebp + -20);
    eax = MEM32(ebp + -12);
    ecx = MEM32(ebp + -40);
    _fb = (uint32_t)(edx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    eax = eax + edx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, ecx (32-bit) */
    if (CMP_AE(_fa, _fb)) goto loc_001014E5; /* jae: above or equal (unsigned >=) */

loc_001014D3: ;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_0010159D; /* je: equal / zero */

loc_001014DB: ;
    _fa = (uint32_t)(MEM32(ebp + -16)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + -16), 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_0010159D; /* jne: not equal / not zero */

loc_001014E5: ;
    _fa = (uint32_t)(MEM32(ebp + -12)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + -12), 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_0010150D; /* je: equal / zero */

loc_001014EB: ;
    { uint32_t _s = MEM32(ebp + -12);
      _fb = (uint32_t)(_s) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
      ecx = ecx - _s;
      _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */ }
    eax = MEM32(ebp + -28);
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, ecx (32-bit) */
    MEM32(esi + 4) = eax;
    if (CMP_AE(_fa, _fb)) goto loc_001014FA; /* jae: above or equal (unsigned >=) */

loc_001014F8: ;
    ecx = edx;

loc_001014FA: ;
    SET_LO8(eax, MEM8(ebp + -12));
    { uint32_t _d = MEM32(ebp + -4), _r = _d + ecx;
      _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      MEM32(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    _fb = (uint32_t)(LO8(ecx)) & 0xFFu; _fbs = (int32_t)(int8_t)(_fb); /* add source, before the write */
    SET_LO8(eax, LO8(eax) + LO8(ecx));
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* add result */
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    edx = edx - ecx;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    { uint32_t _d = MEM32(ebp + -12), _r = _d & 0;
      MEM32(ebp + -12) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM8(esi + 0x1D) = LO8(eax);
    goto loc_0010152B;

loc_0010150D: ;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fb = (uint32_t)(ecx) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp edx, ecx (32-bit) */
    eax = MEM32(ebp + -4);
    MEM32(esi + 4) = eax;
    if (CMP_AE(_fa, _fb)) goto loc_00101523; /* jae: above or equal (unsigned >=) */

loc_00101517: ;
    { uint32_t _d = MEM32(ebp + -4), _r = _d + edx;
      _fb = (uint32_t)(edx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      MEM32(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    { uint32_t _d = MEM32(ebp + -20), _r = _d & 0;
      MEM32(ebp + -20) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM8(esi + 0x1D) = LO8(edx);
    goto loc_0010152E;

loc_00101523: ;
    { uint32_t _d = MEM32(ebp + -4), _r = _d + ecx;
      _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
      MEM32(ebp + -4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */ }
    MEM8(esi + 0x1D) = LO8(ecx);
    _fb = (uint32_t)(ecx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    edx = edx - ecx;
    _fa = (uint32_t)(edx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */

loc_0010152B: ;
    MEM32(ebp + -20) = edx;

loc_0010152E: ;
    eax = MEM32(ebp + -4);
    ecx = MEM32(esi);
    { uint32_t _d = MEM8(ebp + 0xB), _r = _d ^ ((1) & 0xFFu);
      MEM8(ebp + 0xB) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */ }
    { uint32_t _d = MEM8(esi + 0x1C), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x1C) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0x1E), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x1E) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    MEM32(esi + 0xC) = eax;
    eax = ZX8(MEM8(ebp + 0xB));
    PUSH32(esp, MEM32(ebp + -24));
    ecx = ecx & 0xFFBFFFF;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx = ecx | 0xE0000000u;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    eax = (uint32_t)(eax) << ((0x18) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    eax = eax ^ ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax = eax & 0x3000000;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax ^ ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM32(esi) = ecx;
    eax = eax | 0xE00000;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM32(esi) = eax;
    MEM32(esi + 0x14) = ebx;
    SET_LO8(ecx, MEM8(edi + 0x1C));
    eax = eax & 0xF3E7FFFFu;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    MEM32(esi + 0x18) = edi;
    MEM32(ebp + -8) = esi;
    ecx = ecx & 3;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx = (uint32_t)(ecx) << ((0x13) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    ecx = ecx | eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(esi) = ecx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x0010158Du); RECOMP_ABI_CALL(0x001012CFu, sub_001012CF); /* call 0x001012CF */

loc_0010158D: ;
    ecx = MEM32(ebp + -8);
    esi = eax;
    eax = MEM32(esi + 0x10);
    MEM32(ecx + 8) = eax;
    { RECOMP_BACK_EDGE(0x00101598u); goto loc_001014C4; }

loc_0010159D: ;
    _fa = (uint32_t)(MEM32(ebp + -16)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + -16), 0 (32-bit) */
    eax = MEM32(ebp + -4);
    MEM32(ebp + -28) = eax;
    MEM32(ebp + -12) = edx;
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x001015AAu); goto loc_001014B2; } /* jne: not equal / not zero */

loc_001015B0: ;
    _fa = (uint32_t)(MEM32(ebp + -8)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(ebp + -8), 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001015C3; /* je: equal / zero */

loc_001015B6: ;
    _fa = (uint32_t)(MEM8(edi + 0x1D)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edi + 0x1D), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001015C3; /* je: equal / zero */

loc_001015BC: ;
    eax = MEM32(ebp + -8);
    { uint32_t _d = MEM8(eax + 2), _r = _d | ((4) & 0xFFu);
      MEM8(eax + 2) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* or result */ }

loc_001015C3: ;
    _fa = (uint32_t)(MEM8(ebx + 0x11)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebx + 0x11), 0 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_00101633; /* jne: not equal / not zero */

loc_001015C9: ;
    { uint32_t _d = MEM8(esi + 2), _r = _d & ((0xFB) & 0xFFu);
      MEM8(esi + 2) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    ecx = MEM32(esi);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    _fa = (uint32_t)(MEM8(edi + 0x1C)) & 0xFFu; _fb = (uint32_t)(2) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(edi + 0x1C), 2 (8-bit) */
    PUSH32(esp, MEM32(ebp + -24));
    SET_LO8(eax, (CMP_NE(_fa, _fb)) ? 1 : 0); /* setne */
    MEM32(ebp + -8) = esi;
    eax++;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x80000000u); /* inc result/SF/OF; CF unchanged */
    eax = (uint32_t)(eax) << ((0x13) & 31u);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    eax = eax ^ ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    eax = eax & 0x180000;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    eax = eax ^ ecx;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    ecx = 0; /* xor self */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    MEM32(esi) = eax;
    SET_LO8(ecx, MEM8(edi + 0x1E));
    { uint32_t _d = MEM32(esi + 4), _r = _d & 0;
      MEM32(esi + 4) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _d = MEM32(esi + 0xC), _r = _d & 0;
      MEM32(esi + 0xC) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    { uint32_t _d = MEM8(esi + 0x1D), _r = _d & ((0) & 0xFFu);
      MEM8(esi + 0x1D) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }
    eax = eax & 0x1FFFFF;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    MEM32(esi + 0x14) = ebx;
    MEM8(esi + 0x1C) = 2;
    ecx = ecx & 7;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    ecx = ecx | 0xFFFFFF18u;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    ecx = (uint32_t)(ecx) << ((0x15) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    ecx = ecx | eax;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* or result */
    MEM32(esi) = ecx;
    MEM8(esi + 0x1E) = 2;
    MEM32(esi + 0x18) = edi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00101626u); RECOMP_ABI_CALL(0x001012CFu, sub_001012CF); /* call 0x001012CF */

loc_00101626: ;
    ecx = MEM32(ebp + -8);
    esi = eax;
    eax = MEM32(esi + 0x10);
    MEM32(ecx + 8) = eax;
    goto loc_0010164B;

loc_00101633: ;
    ecx = ZX8(MEM8(edi + 0x1E));
    eax = MEM32(ebp + -8);
    ecx = (uint32_t)(ecx) << ((0x15) & 31u);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* shift result */
    { uint32_t _s = MEM32(eax);
      ecx = ecx ^ _s;
      _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }
    MEM8(eax + 0x1C) = 2;
    ecx = ecx & 0xE00000;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */
    { uint32_t _d = MEM32(eax), _r = _d ^ ecx;
      MEM32(eax) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */ }

loc_0010164B: ;
    MEM8(esi + 0x1E) = 3;
    SET_LO16(eax, MEM16(edi + 0x14));
    { uint32_t _d = MEM32(edi + 0x14), _r = _d & 0;
      MEM32(edi + 0x14) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM16(edi + 0x20) = LO16(eax);
    _fa = (uint32_t)(MEM8(ebx + 0x20)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp MEM8(ebx + 0x20), 0 (8-bit) */
    eax = MEM32(esi + 0x10);
    MEM32(ebx + 4) = eax;
    if (CMP_NE(_fa, _fb)) goto loc_0010166B; /* jne: not equal / not zero */

loc_00101667: ;
    { uint32_t _d = MEM8(ebx + 1), _r = _d & ((0xBF) & 0xFFu);
      MEM8(ebx + 1) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* and result */ }

loc_0010166B: ;
    SET_LO8(ebx, MEM8(ebx + 0x11));
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), 0 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_00101680; /* jne: not equal / not zero */

loc_00101672: ;
    eax = MEM32(ebp + -32);
    eax = MEM32(eax);
    MEM32(eax + 8) = 2;
    goto loc_00101691;

loc_00101680: ;
    _fa = (uint32_t)(LO8(ebx)) & 0xFFu; _fb = (uint32_t)(2) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(ebx), 2 (8-bit) */
    if (CMP_NE(_fa, _fb)) goto loc_00101691; /* jne: not equal / not zero */

loc_00101685: ;
    eax = MEM32(ebp + -32);
    eax = MEM32(eax);
    MEM32(eax + 8) = 4;

loc_00101691: ;
    POP32(esp, edi);
    POP32(esp, esi);
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_00101698
 * Original: 0x00101698 - 0x001016EB (83 bytes, 34 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_00101698(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_00101698: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    PUSH32(esp, esi);
    esi = edx;
    _fa = (uint32_t)(MEM32(esi + 0x28)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x28), 0 (32-bit) */
    MEM32(ebp + -4) = ecx;
    if (CMP_EQ(_fa, _fb)) goto loc_001016E8; /* je: equal / zero */

loc_001016A8: ;
    PUSH32(esp, ebx);

loc_001016A9: ;
    eax = MEM32(esi + 0x28);
    SET_LO16(edx, MEM16(esi + 0x24));
    ebx = ZX16(MEM16(eax + 0x20));
    ecx = ZX16(LO16(edx));
    _fb = (uint32_t)(ebx) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* add source, before the write */
    ecx = ecx + ebx;
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* add result */
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(3) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 3 (32-bit) */
    if (CMP_G(_fas, _fbs)) goto loc_001016E7; /* jg: greater (signed >) */

loc_001016BE: ;
    ecx = MEM32(eax + 0x24);
    _fa = (uint32_t)(ecx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ecx, 0 (32-bit) */
    MEM32(esi + 0x28) = ecx;
    if (CMP_NE(_fa, _fb)) goto loc_001016CB; /* jne: not equal / not zero */

loc_001016C8: ;
    { uint32_t _d = MEM32(esi + 0x2C), _r = _d & ecx;
      MEM32(esi + 0x2C) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }

loc_001016CB: ;
    SET_LO16(ecx, MEM16(eax + 0x20));
    _fb = (uint32_t)(LO16(edx)) & 0xFFFFu; _fbs = (int32_t)(int16_t)(_fb); /* add source, before the write */
    SET_LO16(ecx, LO16(ecx) + LO16(edx));
    _fa = (uint32_t)(LO16(ecx)) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* add result */
    MEM16(esi + 0x24) = LO16(ecx);
    ecx = MEM32(ebp + -4);
    PUSH32(esp, eax);
    edx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001016E1u); RECOMP_ABI_CALL(0x0010139Au, sub_0010139A); /* call 0x0010139A */

loc_001016E1: ;
    _fa = (uint32_t)(MEM32(esi + 0x28)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x28), 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x001016E5u); goto loc_001016A9; } /* jne: not equal / not zero */

loc_001016E7: ;
    POP32(esp, ebx);

loc_001016E8: ;
    POP32(esp, esi);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_001016EB
 * Original: 0x001016EB - 0x00101738 (77 bytes, 26 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_001016EB(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_001016EB: ;
    PUSH32(esp, esi);
    esi = ecx;
    _fa = (uint32_t)(MEM32(esi + 0x424)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x424), 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00101736; /* je: equal / zero */

loc_001016F7: ;
    PUSH32(esp, edi);

loc_001016F8: ;
    edi = MEM32(esi + 0x424);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO16(eax, MEM16(edi + 0x20));
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x0010170Au); RECOMP_ABI_CALL(0x0010130Eu, sub_0010130E); /* call 0x0010130E */

loc_0010170A: ;
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00101735; /* je: equal / zero */

loc_0010170E: ;
    eax = MEM32(edi + 0x24);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    MEM32(esi + 0x424) = eax;
    if (CMP_NE(_fa, _fb)) goto loc_00101721; /* jne: not equal / not zero */

loc_0010171B: ;
    { uint32_t _d = MEM32(esi + 0x428), _r = _d & eax;
      MEM32(esi + 0x428) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }

loc_00101721: ;
    edx = MEM32(edi + 0x10);
    PUSH32(esp, edi);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x0010172Cu); RECOMP_ABI_CALL(0x0010139Au, sub_0010139A); /* call 0x0010139A */

loc_0010172C: ;
    _fa = (uint32_t)(MEM32(esi + 0x424)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x424), 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x00101733u); goto loc_001016F8; } /* jne: not equal / not zero */

loc_00101735: ;
    POP32(esp, edi);

loc_00101736: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_00101738
 * Original: 0x00101738 - 0x00101785 (77 bytes, 26 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00101738(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_00101738: ;
    PUSH32(esp, esi);
    esi = ecx;
    _fa = (uint32_t)(MEM32(esi + 0x41C)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x41C), 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00101783; /* je: equal / zero */

loc_00101744: ;
    PUSH32(esp, edi);

loc_00101745: ;
    edi = MEM32(esi + 0x41C);
    eax = 0; /* xor self */
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* xor result */
    SET_LO16(eax, MEM16(edi + 0x20));
    PUSH32(esp, eax);
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00101757u); RECOMP_ABI_CALL(0x001012EFu, sub_001012EF); /* call 0x001012EF */

loc_00101757: ;
    _fa = (uint32_t)(LO8(eax)) & 0xFFu; _fb = (uint32_t)(0) & 0xFFu;
    _fas = (int32_t)(int8_t)(_fa); _fbs = (int32_t)(int8_t)(_fb); /* cmp LO8(eax), 0 (8-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_00101782; /* je: equal / zero */

loc_0010175B: ;
    eax = MEM32(edi + 0x24);
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp eax, 0 (32-bit) */
    MEM32(esi + 0x41C) = eax;
    if (CMP_NE(_fa, _fb)) goto loc_0010176E; /* jne: not equal / not zero */

loc_00101768: ;
    { uint32_t _d = MEM32(esi + 0x420), _r = _d & eax;
      MEM32(esi + 0x420) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }

loc_0010176E: ;
    edx = MEM32(edi + 0x10);
    PUSH32(esp, edi);
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00101779u); RECOMP_ABI_CALL(0x0010139Au, sub_0010139A); /* call 0x0010139A */

loc_00101779: ;
    _fa = (uint32_t)(MEM32(esi + 0x41C)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(esi + 0x41C), 0 (32-bit) */
    if (CMP_NE(_fa, _fb)) { RECOMP_BACK_EDGE(0x00101780u); goto loc_00101745; } /* jne: not equal / not zero */

loc_00101782: ;
    POP32(esp, edi);

loc_00101783: ;
    POP32(esp, esi);
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_00101785
 * Original: 0x00101785 - 0x001017B8 (51 bytes, 17 insns)
 * Category: game_input
 * CC: cdecl, 1 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00101785(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_00101785: ;
    eax = MEM32(esp + 4);
    _fa = (uint32_t)(MEM16(eax + 0x20)) & 0xFFFFu; _fb = (uint32_t)(3) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp MEM16(eax + 0x20), 3 (16-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_00101797; /* jbe: below or equal (unsigned <=) */

loc_00101790: ;
    eax = 0x80000500u;
    goto loc_001017B5;

loc_00101797: ;
    PUSH32(esp, esi);
    esi = MEM32(edx + 0x2C);
    _fa = (uint32_t)(esi) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp esi, 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001017A4; /* je: equal / zero */

loc_0010179F: ;
    MEM32(esi + 0x24) = eax;
    goto loc_001017A7;

loc_001017A4: ;
    MEM32(edx + 0x28) = eax;

loc_001017A7: ;
    MEM32(edx + 0x2C) = eax;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001017AFu); RECOMP_ABI_CALL(0x00101698u, sub_00101698); /* call 0x00101698 */

loc_001017AF: ;
    eax = 0x40000000;
    POP32(esp, esi);

loc_001017B5: ;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 8; return; /* ret 4 */

}

/**
 * sub_001017B8
 * Original: 0x001017B8 - 0x001017F4 (60 bytes, 16 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_001017B8(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_001017B8: ;
    SET_LO16(eax, MEM16(edx + 0x20));
    _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fb = (uint32_t)(MEM16(0x1F38C4)) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp LO16(eax), MEM16(0x1F38C4) (16-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_001017CB; /* jbe: below or equal (unsigned <=) */

loc_001017C5: ;
    eax = 0x80000500u;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

loc_001017CB: ;
    eax = ecx + 0x424;
    _fa = (uint32_t)(MEM32(eax)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax), 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_001017E1; /* je: equal / zero */

loc_001017D6: ;
    eax = MEM32(ecx + 0x428);
    MEM32(eax + 0x24) = edx;
    goto loc_001017E3;

loc_001017E1: ;
    MEM32(eax) = edx;

loc_001017E3: ;
    MEM32(ecx + 0x428) = edx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x001017EEu); RECOMP_ABI_CALL(0x001016EBu, sub_001016EB); /* call 0x001016EB */

loc_001017EE: ;
    eax = 0x40000000;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_001017F4
 * Original: 0x001017F4 - 0x00101830 (60 bytes, 16 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_001017F4(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_001017F4: ;
    SET_LO16(eax, MEM16(edx + 0x20));
    _fa = (uint32_t)(LO16(eax)) & 0xFFFFu; _fb = (uint32_t)(MEM16(0x1F38C0)) & 0xFFFFu;
    _fas = (int32_t)(int16_t)(_fa); _fbs = (int32_t)(int16_t)(_fb); /* cmp LO16(eax), MEM16(0x1F38C0) (16-bit) */
    if (CMP_BE(_fa, _fb)) goto loc_00101807; /* jbe: below or equal (unsigned <=) */

loc_00101801: ;
    eax = 0x80000500u;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

loc_00101807: ;
    eax = ecx + 0x41C;
    _fa = (uint32_t)(MEM32(eax)) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp MEM32(eax), 0 (32-bit) */
    if (CMP_EQ(_fa, _fb)) goto loc_0010181D; /* je: equal / zero */

loc_00101812: ;
    eax = MEM32(ecx + 0x420);
    MEM32(eax + 0x24) = edx;
    goto loc_0010181F;

loc_0010181D: ;
    MEM32(eax) = edx;

loc_0010181F: ;
    MEM32(ecx + 0x420) = edx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x0010182Au); RECOMP_ABI_CALL(0x00101738u, sub_00101738); /* call 0x00101738 */

loc_0010182A: ;
    eax = 0x40000000;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_00101825
 * Original: 0x00101825 - 0x00101830 (11 bytes, 3 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00101825(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_00101825: ;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x0010182Au); RECOMP_ABI_CALL(0x00101738u, sub_00101738); /* call 0x00101738 */

loc_0010182A: ;
    eax = 0x40000000;
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_00101830
 * Original: 0x00101830 - 0x001018B6 (134 bytes, 53 insns)
 * Category: game_input
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: standard_frame
 */
void sub_00101830(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* prologue saves caller's frame */
    int _flags = 0; /* fallback flag var */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;

loc_00101830: ;
    PUSH32(esp, ebp);
    ebp = esp;
    g_ebp = ebp; /* publish frame for frameless callees */
    g_seh_ebp = ebp;
    PUSH32(esp, ecx);
    PUSH32(esp, ebx);
    PUSH32(esp, esi);
    esi = edx;
    PUSH32(esp, edi);
    edi = MEM32(esi + 0x10);
    ebx = ecx;
    edx = edi;
    ecx = esi;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00101847u); RECOMP_ABI_CALL(0x0010132Du, sub_0010132D); /* call 0x0010132D */

loc_00101847: ;
    MEM16(esi + 0x20) = LO16(eax);
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019E4); PUSH32(esp, 0x00101851u); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x0010184Bu); } /* indirect call */
    }

loc_00101851: ;
    { uint32_t _r = MEM8(edi + 0x26) + 1;
      MEM8(edi + 0x26) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x80u); /* inc result/SF/OF; CF unchanged */ }
    { uint32_t _d = MEM32(esi + 0x24), _r = _d & 0;
      MEM32(esi + 0x24) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* and result */ }
    MEM8(ebp + -1) = LO8(eax);
    MEM16(esi + 0x22) = 2;
    eax = ZX8(MEM8(edi + 0x11));
    _fb = (uint32_t)(0) & 0xFFFFFFFFu; _fbs = (int32_t)(int32_t)(_fb); /* sub source, before the write */
    eax = eax - 0;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sub result */
    if ((_fa == 0)) goto loc_0010188F; /* je: equal / zero */

loc_0010186A: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa == 0)) goto loc_00101884; /* je: equal / zero */

loc_0010186E: ;
    eax--;
    _fa = (uint32_t)(eax) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    if ((_fa == 0)) goto loc_00101878; /* je: equal / zero */

loc_00101871: ;
    ebx = 0x80000600u;
    goto loc_0010189E;

loc_00101878: ;
    PUSH32(esp, esi);
    edx = edi;
    ecx = ebx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00101882u); RECOMP_ABI_CALL(0x00101785u, sub_00101785); /* call 0x00101785 */

loc_00101882: ;
    goto loc_00101898;

loc_00101884: ;
    edx = esi;
    ecx = ebx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x0010188Du); RECOMP_ABI_CALL(0x001017B8u, sub_001017B8); /* call 0x001017B8 */

loc_0010188D: ;
    goto loc_00101898;

loc_0010188F: ;
    edx = esi;
    ecx = ebx;
    g_ebp = ebp; /* frame stays current across calls */
    g_seh_ebp = ebp;
    PUSH32(esp, 0x00101898u); RECOMP_ABI_CALL(0x001017F4u, sub_001017F4); /* call 0x001017F4 */

loc_00101898: ;
    ebx = eax;
    _fa = (uint32_t)(ebx) & 0xFFFFFFFFu; _fb = (uint32_t)(0) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fbs = (int32_t)(int32_t)(_fb); /* cmp ebx, 0 (32-bit) */
    if (CMP_GE(_fas, _fbs)) goto loc_001018A6; /* jge: greater or equal (signed >=) */

loc_0010189E: ;
    { uint32_t _d = MEM16(esi + 0x22), _r = _d & ((0) & 0xFFFFu);
      MEM16(esi + 0x22) = _r;
      _fa = (uint32_t)(_r) & 0xFFFFu; _fas = (int32_t)(int16_t)(_fa); /* and result */ }
    { uint32_t _r = MEM8(edi + 0x26) - 1;
      MEM8(edi + 0x26) = _r;
      _fa = (uint32_t)(_r) & 0xFFu;
      _fas = (int32_t)(int8_t)(_fa); _fb = (_fa == 0x7Fu); /* dec result/SF/OF; CF unchanged */ }

loc_001018A6: ;
    SET_LO8(ecx, MEM8(ebp + -1));
    { uint32_t _icall_esp = g_esp;
    g_ebp = ebp; g_seh_ebp = ebp; { uint32_t _icall_target = MEM32(0x1019DC); PUSH32(esp, 0x001018AFu); RECOMP_ICALL_SAFE_AT(_icall_target, _icall_esp, 0x001018A9u); } /* indirect call */
    }

loc_001018AF: ;
    POP32(esp, edi);
    POP32(esp, esi);
    eax = ebx;
    POP32(esp, ebx);
    esp = ebp;
    POP32(esp, ebp); /* leave */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 4; return; /* ret */

}

/**
 * sub_001FF97A
 * Original: 0x001FF97A - 0x001FF987 (13 bytes, 6 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_001FF97A(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    int _flags = 0; /* fallback flag var */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_001FF97A: ;
    PUSH32(esp, esi);
    RECOMP_UNIMPL("salc", 0x001FF97Bu); /* TODO: salc */
    { uint64_t _dividend = ((uint64_t)edx << 32) | eax; uint32_t _dv = (uint32_t)(MEM32(ebx + 0x60));
      eax = (uint32_t)(_dividend / _dv);
      edx = (uint32_t)(_dividend % _dv); }
    SET_LO8(eax, MEM8(ebx + LO8(eax))); /* xlatb */
    if (ecx == 0) { g_seh_ebp = ebp; sub_001FF9E0(); return; } /* jecxz */

loc_001FF982: ;
    ebx = 0x6D4E324B;

    g_seh_ebp = ebp; RECOMP_FALLOFF_TAIL(0x001FF987u); return; /* runs off the end: no function at 0x001FF987 */

}

/**
 * sub_001FFA29
 * Original: 0x001FFA29 - 0x001FFA2F (6 bytes, 2 insns)
 * CC: cdecl, 0 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_001FFA29(void)
{

loc_001FFA29: ;
    edi = 0xDA9FFEFEu;
    esp += 4; return; /* ret */

}

/**
 * sub_00200102
 * Original: 0x00200102 - 0x00203471 (13167 bytes, 12 insns)
 * CC: cdecl, 7646 params, returns int_or_void
 * Frame: fpo_leaf
 */
void sub_00200102(void)
{
    uint32_t ebp = 0;
    ebp = g_ebp;  /* frameless: caller's frame */
    uint32_t _fa = 0, _fb = 0;
    int32_t _fas = 0, _fbs = 0;
    (void)_fa; (void)_fb; (void)_fas; (void)_fbs;
    int _cf = 0; /* carry flag */
    ebp = g_seh_ebp; /* fpo_leaf: inherit caller's frame */

loc_00200102: ;
    { uint32_t _efl; POP32(esp, _efl); recomp_popfd(_efl); } /* popfd */
    _cf = (int)(g_eflags & 1u); /* popfd: CF */
    { uint32_t _pa_esp = esp; PUSH32(esp, eax); PUSH32(esp, ecx); PUSH32(esp, edx); PUSH32(esp, ebx); PUSH32(esp, _pa_esp); PUSH32(esp, ebp); PUSH32(esp, esi); PUSH32(esp, edi); } /* pushal */
    g_df = 0; /* cld */
    { uint8_t _xv = (uint8_t)(HI8(ecx));
      { uint32_t _xa = ebx + -176693664;
        if (_xa <= 0xFCFFFFFFu) _xv = (uint8_t)RECOMP_ATOMIC_XCHG8(XBOX_PTR(_xa), _xv);
        else { uint8_t _xo = MEM8(_xa); MEM8(_xa) = _xv; _xv = _xo; } }
      SET_HI8(ecx, _xv); } /* xchg */
    { uint32_t _d = MEM8(eax), _r = _d + LO8(eax);
      _fb = (uint32_t)(LO8(eax)) & 0xFFu; _fbs = (int32_t)(int8_t)(_fb); /* add source, before the write */
      _cf = (int)((((uint64_t)(_d) + (uint64_t)(LO8(eax))) >> 8) & 1);
      MEM8(eax) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* add result */ }
    { uint32_t _d = MEM8(edx), _r = _d + HI8(ecx);
      _fb = (uint32_t)(HI8(ecx)) & 0xFFu; _fbs = (int32_t)(int8_t)(_fb); /* add source, before the write */
      _cf = (int)((((uint64_t)(_d) + (uint64_t)(HI8(ecx))) >> 8) & 1);
      MEM8(edx) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* add result */ }
    esp--;
    _fa = (uint32_t)(esp) & 0xFFFFFFFFu;
    _fas = (int32_t)(int32_t)(_fa); _fb = (_fa == 0x7FFFFFFFu); /* dec result/SF/OF; CF unchanged */
    eax = SX16(eax); /* cwde */
    { uint32_t _d = MEM8(ecx + 2), _r = _d ^ HI8(eax);
      _cf = 0; /* logical op clears CF */
      MEM8(ecx + 2) = _r;
      _fa = (uint32_t)(_r) & 0xFFu; _fas = (int32_t)(int8_t)(_fa); /* xor result */ }
    { uint32_t _d = MEM32(eax + 0x7F); uint64_t _t = (uint64_t)(_d) - (uint64_t)(ecx) - (uint64_t)_cf; _cf = (int)((_t >> 32) & 1); _fb = (((uint32_t)(_d) ^ (uint32_t)(ecx)) & ((uint32_t)(_d) ^ (uint32_t)_t)) >> 31 & 1u; MEM32(eax + 0x7F) = (uint32_t)_t; _fa = (uint32_t)((uint32_t)_t) & 0xFFFFFFFFu; _fas = (int32_t)(int32_t)(_fa); /* sbb result */ }  /* sbb */
    { uint32_t _rcv = RC_ROT((uint32_t)(LO8(edx)), (unsigned)(0x6F), &_cf, 8, 0);
      SET_LO8(edx, _rcv); } /* rcr */
    g_ebp = ebp; g_seh_ebp = ebp; esp += 30588; return; /* ret 30584 */

}
