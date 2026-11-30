#include "common.h"

/* Declarations shared by the memory card screens of this file. */
extern f32 D_004E0614[];
extern void SoundRpc_SetVolume(s32, s32, f32);
extern void SoundRpc_Send3(s32, s32, s32, s32);
extern s32 gMcState;
extern s32 gMcResult;
extern s32 D_0047084C;
extern s32 D_00470854;
extern s32 D_00470858;
extern s32 D_00470894;
extern s32 D_00470898;
s32 amMc_GetInfo(s32, s32, s32);
s32 amMc_Save(s32, s32, void *, s32, s32);
void func_0028BDB0(u8 *arg0);
extern void func_002880B0(s32);
extern void func_00288500();
extern void func_00288870(s32);
void func_0028DDA0(void);
void func_0028DDB0(u8 *arg0);
void func_0028DDF0(u8 *arg0);

/* A scheduler task: the function it runs from the next frame on is at 0x1C. */
typedef struct McTask {
    u8 pad0[0x1C];
    void *func; /* 0x1C */
} McTask;
extern McTask *D_0047088C;
#define MC_SETFUNC(t, f) (((McTask *)(t))->func = ((f) == NULL) ? NULL : (void *)(f))

/* The menu sound: volume first, then the effect if the volume is above zero. */
#define MC_SE(n)                                  \
    SoundRpc_SetVolume(0, 0, D_004E0614[0]);      \
    if (!(D_004E0614[0] <= 0.0f)) {               \
        SoundRpc_Send3(0, 0, (n), 0);             \
    }

#if 0
// differs: only in the 2nd block, p0[1] = (64 + H/2) - 0.5f*h - 0.5f: the original keeps 64 + H/2 in the
// accumulator (adda.s) and subtracts with msub.s; here it is add.s + mul.s + sub.s (the 3rd block gets its msub.s).
// Everything else lines up (array order col, p0, p1, uv0, uv1 gives the frame).
extern s32 func_001484A0(s32);
extern void func_00136E80(s32, void *, s32, s32, long);
extern void func_00137C10(void *, void *);
extern void func_00137650(void *, void *, void *);
extern void amModel_SetCurrent(s32, s32);
extern void amDraw_FlushPacket(void);
extern f32 D_0047042C;
extern f32 D_00470430;
extern s32 D_00470848;
/* Draws the memory card box: a dark frame, the card picture with a 1-pixel outline, and a bar of length n. */
void func_002880B0(s32 n) {
    f32 col[4];
    f32 p0[4];
    f32 p1[4];
    f32 uv0[4];
    f32 uv1[4];
    s32 old;
    u8 *img;

    old = func_001484A0(0);
    col[0] = 0.0f;
    col[1] = 0.0f;
    col[2] = 1.0f;
    col[3] = 1.0f;
    p0[0] = D_0047042C / 2.0f - 40.0f;
    p0[1] = (64.0f + D_00470430 / 2.0f) - 22.0f;
    p0[2] = 90.0f;
    p0[3] = 1.0f;
    p1[0] = 80.0f + p0[0];
    p1[1] = 44.0f + p0[1];
    p1[2] = p0[2];
    p1[3] = 1.0f;
    func_00136E80(0x100, col, -1, 0, 0);
    func_00137C10(p0, p1);
    amDraw_FlushPacket();

    img = (u8 *)(D_00470848 + *(s32 *)(D_00470848 + *(s32 *)(D_00470848 + 0x14) + 0x84));
    col[0] = 1.0f;
    col[1] = 1.0f;
    col[2] = 1.0f;
    col[3] = 1.0f;
    p0[0] = D_0047042C / 2.0f - 0.5f * *(s16 *)(img + 0x10) - 0.5f;
    p0[1] = (64.0f + D_00470430 / 2.0f) - 0.5f * *(s16 *)(img + 0x12) - 0.5f;
    p0[2] = 80.0f;
    uv0[0] = 0.0f;
    uv0[1] = 0.0f;
    uv0[2] = 1.0f;
    p1[0] = 0.5f + (p0[0] + *(s16 *)(img + 0x10));
    p1[1] = 0.5f + (p0[1] + *(s16 *)(img + 0x12));
    p1[2] = 80.0f;
    uv1[0] = *(s16 *)(img + 0x10);
    uv1[2] = 1.0f;
    uv1[1] = *(s16 *)(img + 0x12);
    amModel_SetCurrent(D_00470848, 0x43322110);
    func_00136E80(0x40000C26, 0, 0x21, 0x44,
                  ((long)(*(s16 *)(img + 0x10) - 1) << 14) | 0xA | ((long)(*(s16 *)(img + 0x12) - 1) << 34));
    func_00137650(p0, col, uv0);
    func_00137650(p1, col, uv1);
    p0[1] -= 1.0f;
    p1[1] -= 1.0f;
    p1[2] -= 1.0f;
    col[3] = 0.25f;
    func_00137650(p0, col, uv0);
    func_00137650(p1, col, uv1);
    p0[1] += 2.0f;
    p1[1] += 2.0f;
    p1[2] -= 1.0f;
    func_00137650(p0, col, uv0);
    func_00137650(p1, col, uv1);
    amDraw_FlushPacket();

    col[0] = 0.0f;
    col[1] = 0.0f;
    col[2] = 0.0f;
    col[3] = 0.5f;
    p0[0] = D_0047042C / 2.0f - 40.0f;
    p0[1] = (64.0f + D_00470430 / 2.0f) - 22.0f * n;
    p0[2] = 70.0f;
    p1[0] = 80.0f + p0[0];
    p1[1] = 22.0f + p0[1];
    p1[2] = 70.0f;
    func_00136E80(0x900, col, -1, 0x44, 0);
    func_00137C10(p0, p1);
    amDraw_FlushPacket();
    func_001484A0(old);
}
#endif
INCLUDE_ASM("asm/nonmatchings/sys/mc_opr", func_002880B0);
INCLUDE_ASM("asm/nonmatchings/sys/mc_opr", func_00288500);
extern s32 D_00470888;
extern f32 D_005AA540[];
extern void *D_00470890;
extern f32 D_00470884;
extern void func_0028DE30(u8 *);
extern s32 func_0028D810();
extern void func_0028DEA0(u8 *);
void func_00288870(s32 arg0) {
    D_00470888 = arg0;
    if (arg0 != -1) {
        switch (arg0) {
        case 9:
        case 0xE:
        case 0x13:
        case 0x1C:
        case 0x14:
        case 0x16:
        case 0x17:
        case 0x18:
            D_005AA540[0] = 0.75f;
            D_005AA540[1] = 0.25f;
            D_005AA540[2] = 0.25f;
            D_005AA540[3] = 0.5f;
            break;
        default:
            D_005AA540[0] = 0.0f;
            D_005AA540[1] = 0.75f;
            D_005AA540[2] = 0.25f;
            D_005AA540[3] = 0.5f;
            break;
        }
    }
    if (arg0 < 0) {
        { McTask *t = D_00470890; MC_SETFUNC(t, func_0028DE30); }
    } else if (D_00470884 == 1.0f) {
        { McTask *t = D_00470890; MC_SETFUNC(t, func_0028D810); }
    } else {
        { McTask *t = D_00470890; MC_SETFUNC(t, func_0028DEA0); }
    }
}
typedef struct McSlotInfo {
    s32 type;
    s32 format;
    s32 free; /* 0x8 */
    u8 pad1[0x34];
} McSlotInfo;

extern s32 D_0047084C;
extern s32 D_00470858;
extern s32 D_00470894;
extern McSlotInfo gMcInfo[];
extern char D_0046B960[];
extern s32 amMc_Delete(s32, s32, char *);
extern void func_00288870(s32);
extern void func_0028DDF0(u8 *);
extern void func_0028C580(u8 *);
extern void func_0028C3E0(u8 *);
void func_002889C0(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 i;
    s32 avail;
    u32 sz;

    avail = 0x6B;
    for (i = 0; i < arg2; i++) {
        sz = (*(u32 *)(arg1 + 0x10) + 0x3FF) >> 10;
        avail -= sz;
        if (*(u16 *)(arg1 + 0x14) & 0x20) {
            avail--;
        }
        arg1 += 0x40;
    }
    if (gMcInfo[D_0047084C].free >= avail) {
        if (amMc_Delete(D_0047084C, 0, D_0046B960) != 0) {
            func_00288870(0x13);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470858 = 3;
            D_00470894 = (s32)func_0028C580;
        } else {
            func_00288870(0x11);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470894 = (s32)func_0028C3E0;
        }
    } else {
        func_00288870(0xF);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028C580;
    }
}
extern s32 func_00127940(void *, void *);
extern u8 D_004535E0[];
s32 func_00288AF0(u8 *arg0, s32 arg1, char *arg2) {
    s32 k;
    s32 count;
    u8 *found;
    u8 *e;

    found = NULL;
    if (arg1 != 5) {
        return 0;
    }
    count = 0;
    while (arg1 > 0) {
        e = (arg2 != 0) ? (u8 *)arg2 : D_004535E0;
        for (k = 0; k < 3; k++) {
            if (*(s32 *)(arg0 + 0x10) == *(s32 *)e) {
                if (func_00127940(arg0 + 0x20, e + 4) == 0) {
                    count++;
                    if (k == 2) {
                        found = arg0;
                    }
                    break;
                }
            }
            e += 0x24;
        }
        arg1--;
        arg0 += 0x40;
    }
    if (count != 3) {
        found = NULL;
    }
    return (s32)found;
}
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern u16 D_0049308A[];
extern u16 D_004930EA[];
void func_00289210(u8 *arg0);
void func_00289380(u8 *arg0);
void func_00288BF0(u8 *arg0) {
    s32 pad;

    switch (gMcState) {
    case 2:
        switch (gMcResult) {
        case 0:
            break;
        case -1:
        case -2:
            func_00288870(0x20);
            MC_SETFUNC(arg0, func_00289210);
            return;
        case -5:
        default:
            func_00288870(5);
            break;
        }
        break;
    case 3:
        MC_SETFUNC(arg0, func_00289380);
        return;
    }
    amMc_GetInfo(D_0047084C, 0, 0);
    func_002880B0(D_00470854);
    if ((D_00492FCE[0] | D_00493086[0]) & 0x4000) {
        if (D_00470854 != 0) {
            MC_SE(5);
            return;
        }
        MC_SE(3);
        func_00288870(-1);
        MC_SETFUNC(arg0, func_0028DDB0);
        D_00470894 = (s32)func_0028DDA0;
        D_00470858 = 1;
        return;
    }
    pad = ((D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0])) & 0x50;
    switch (pad) {
    case 0x10:
    case 0x40:
        MC_SE(2);
        D_00470854 ^= 1;
        break;
    default:
        return;
    }
}
INCLUDE_ASM("asm/nonmatchings/sys/mc_opr", func_00288E70);
extern char D_0046B9A0[];
extern u8 D_005AA3C0[];
extern s32 D_00470838;
s32 amMc_CheckFile(s32, s32, void *, void *, s32);
void func_00289380(u8 *arg0);
void func_00288E70(u8 *arg0);
void func_00288BF0(u8 *arg0);

void func_00289210(u8 *arg0) {
    switch (gMcState) {
    case 2:
        break;
    case 3:
        gMcResult = -5;
        break;
    default:
        return;
    }

    switch (gMcResult) {
    case 0:
        if (((s32 *)&D_00470838)[D_0047084C] != 0) {
            break;
        }
    case -1:
    case -2:
        if (amMc_CheckFile(D_0047084C, 0, D_0046B9A0, D_005AA3C0, 6) != 0) {
            break;
        }
        ((s32 *)&D_00470838)[D_0047084C] = 2;
        MC_SETFUNC(arg0, func_00288E70);
        return;
    case -5:
    default:
        ((s32 *)&D_00470838)[D_0047084C] = 1;
        func_00288870(5);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_00288BF0;
        D_00470854 = 1;
        return;
    }
    MC_SETFUNC(arg0, func_00289380);
}
void func_00289380(u8 *arg0) {
    void (*var_v1)(u8 *);

    if (amMc_GetInfo(D_0047084C, 0, 0) == 0) {
        func_00288870(0x20);
        var_v1 = (func_0028DDF0 == NULL) ? NULL : func_0028DDF0;
        *(void (**)(u8 *))((u8 *)arg0 + 0x1C) = var_v1;
        D_00470894 = (int)(&func_00289210);
    }
}
extern void *D_0047054C;
extern s32 D_00470558;
extern void *D_004708A0;
extern s32 func_001EF510(s32, s32);
extern void amHeap_Free(void *);
s32 memcmp(const void *, const void *, u32);
extern char D_004B4BC0[];
extern u8 D_004B4B40[];
extern void func_001EFDB0(void *, u8 *);
void func_00289DF0(u8 *arg0);
typedef struct McQword {
    s32 w[4];
} __attribute__((aligned(16))) McQword;

typedef struct McSave_F3 {
    f32 x;
    f32 y;
    f32 z;
} McSave_F3;

typedef struct McSave_B3 {
    u8 v[3];
} McSave_B3;

typedef struct McSave_0 {
    s8 v[0x8];
} McSave_0;
typedef struct McSave_10 {
    s8 v[0x10];
} McSave_10;
typedef struct McSave_20 {
    s8 v[0x10];
} McSave_20;
typedef struct McSave_68 {
    s8 v[0x14];
} McSave_68;
typedef struct McSave_A6 {
    s16 v[0x318];
} McSave_A6;
typedef struct McSave_6D8 {
    s32 v[0x72];
} McSave_6D8;
typedef struct McSave_8A0 {
    s16 v[0x216];
} McSave_8A0;
typedef struct McSave_CCC {
    s8 v[0xC];
} McSave_CCC;
typedef struct McSave_CD8 {
    s32 v[0x20];
} McSave_CD8;
typedef struct McSave_D60 {
    McQword v[0xC6B];
} McSave_D60;
typedef struct McSave_D41D {
    s8 v[0x260];
} McSave_D41D;

/* The game's save (0xD680 bytes); members by offset until they are named. */
typedef struct McSave {
    McSave_0 f0;
    s32 f8;
    s32 fC;
    McSave_10 f10;
    McSave_20 f20;
    McQword f30;
    McQword f40;
    s32 f50;
    McSave_F3 f54;
    s16 f60;
    s16 f62;
    s16 f64;
    s16 f66;
    McSave_68 f68;
    s16 f7C;
    s16 f7E;
    s16 f80;
    s16 f82;
    s8 f84;
    s8 f85;
    u8 f86;
    u8 f87;
    u8 f88;
    s8 f89;
    s8 f8A;
    s8 f8B;
    s8 f8C;
    McSave_B3 f8D;
    s64 f90;
    s32 f98;
    s32 f9C;
    s8 fA0;
    McSave_B3 fA1;
    u16 fA4;
    McSave_A6 fA6;
    McSave_6D8 f6D8;
    McSave_8A0 f8A0;
    McSave_CCC fCCC;
    McSave_CD8 fCD8;
    McSave_D60 fD60;
    s64 fD410;
    s32 fD418;
    s8 fD41C;
    McSave_D41D fD41D;
} McSave;
extern McSave D_0058F680[];

/* After a card read: on a good read, the save (checked, and fixed up when it is the default one) is copied to its
   slot member by member; then the other card. */
void func_002893F0(u8 *arg0) {
    s32 *st;
    McSave *dst;
    McSave *src;

    switch (gMcState) {
    case 2:
        st = &((s32 *)&D_00470838)[D_0047084C];
        if (*st & 0x8000) {
            amHeap_Free(D_0047054C);
            D_0047054C = NULL;
        } else if (D_00470558 != 0xD680) {
            *st = 5;
        } else {
            D_004708A0 = D_0047054C;
            D_0047054C = NULL;
            if (func_001EF510((s32)D_004708A0, 0xD680) != 0) {
                amHeap_Free(D_004708A0);
                D_004708A0 = NULL;
                ((s32 *)&D_00470838)[D_0047084C] = 5;
            } else {
                if (memcmp(D_004B4BC0, (u8 *)D_004708A0 + 0x30, 0x24) == 0) {
                    func_001EFDB0(D_004708A0, D_004B4B40);
                }
                src = (McSave *)D_004708A0;
                dst = &D_0058F680[D_0047084C];
                dst->f0 = src->f0;
                dst->f8 = src->f8;
                dst->fC = src->fC;
                dst->f10 = src->f10;
                dst->f20 = src->f20;
                dst->f30 = src->f30;
                dst->f40 = src->f40;
                dst->f50 = src->f50;
                dst->f54 = src->f54;
                dst->f60 = src->f60;
                dst->f62 = src->f62;
                dst->f64 = src->f64;
                dst->f66 = src->f66;
                dst->f68 = src->f68;
                dst->f7C = src->f7C;
                dst->f7E = src->f7E;
                dst->f80 = src->f80;
                dst->f82 = src->f82;
                dst->f84 = src->f84;
                dst->f85 = src->f85;
                dst->f86 = src->f86;
                dst->f87 = src->f87;
                dst->f88 = src->f88;
                dst->f89 = src->f89;
                dst->f8A = src->f8A;
                dst->f8B = src->f8B;
                dst->f8C = src->f8C;
                dst->f8D = src->f8D;
                dst->f90 = src->f90;
                dst->f98 = src->f98;
                dst->f9C = src->f9C;
                dst->fA0 = src->fA0;
                dst->fA1 = src->fA1;
                dst->fA4 = src->fA4;
                dst->fA6 = src->fA6;
                dst->f6D8 = src->f6D8;
                dst->f8A0 = src->f8A0;
                dst->fCCC = src->fCCC;
                dst->fCD8 = src->fCD8;
                dst->fD60 = src->fD60;
                dst->fD410 = src->fD410;
                dst->fD418 = src->fD418;
                dst->fD41C = src->fD41C;
                dst->fD41D = src->fD41D;
                D_004708A0 = NULL;
                ((s32 *)&D_00470838)[D_0047084C] = 4;
            }
        }
        break;
    case 3:
        st = &((s32 *)&D_00470838)[D_0047084C];
        if (!(*st & 0x8000)) {
            *st = 5;
        }
        break;
    default:
        return;
    }
    D_0047084C ^= 1;
    MC_SETFUNC(arg0, func_00289DF0);
}
INCLUDE_ASM("asm/nonmatchings/sys/mc_opr", func_002898F0);
void func_002898F0(u8 *arg0);
void func_00289DF0(u8 *arg0);
void func_00289BE0(u8 *arg0);
void func_00289BE0(u8 *arg0) {
    s32 *slot;
    s32 st;

    switch (gMcState) {
    case 2:
        break;
    case 3:
        gMcResult = -5;
        break;
    default:
        return;
    }

    slot = &((s32 *)&D_00470838)[D_0047084C];
    st = *slot;
    if (st & 0x8000) {
        D_0047084C ^= 1;
        MC_SETFUNC(arg0, func_00289DF0);
        if (((s32 *)&D_00470838)[D_0047084C] & 0x8000) {
            D_0047084C ^= 1;
        } else if (amMc_GetInfo(D_0047084C, 0, 0) != 0) {
            D_0047084C ^= 1;
        } else {
            *(void (**)(u8 *))((u8 *)arg0 + 0x1C) = (func_00289BE0 == NULL) ? NULL : func_00289BE0;
        }
        return;
    }
    switch (gMcResult) {
    case 0:
        if (st != 0 && st != 1) {
            break;
        }
        /* fallthrough */
    case -1:
        if (gMcInfo[D_0047084C].format == 0) {
            *slot = 5;
            break;
        }
        if (amMc_CheckFile(D_0047084C, 0, D_0046B9A0, D_005AA3C0, 6) == 0) {
            ((s32 *)&D_00470838)[D_0047084C] = 2;
            MC_SETFUNC(arg0, func_002898F0);
            return;
        }
        break;
    case -2:
        *slot = 5;
        break;
    case -5:
    default:
        *slot = 1;
        break;
    }
    D_0047084C ^= 1;
    MC_SETFUNC(arg0, func_00289DF0);
}
extern s32 D_00470838;
extern void func_00289BE0(u8 *arg0);
void func_00289DF0(u8 *arg0) {
    if (((s32 *)&D_00470838)[D_0047084C] & 0x8000) {
        D_0047084C ^= 1;
        return;
    }
    if (amMc_GetInfo(D_0047084C, 0, 0) != 0) {
        D_0047084C ^= 1;
        return;
    }
    MC_SETFUNC(arg0, func_00289BE0);
}
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern s32 D_00470850;
void func_00289E80(void) {
    if ((D_00492FCE[0] | D_00493086[0]) & 0x4000) {
        MC_SE(3);
        D_00470858 = 2;
        func_00288870(-1);
        { McTask *t = D_0047088C; MC_SETFUNC(t, func_0028DDB0); }
        D_00470894 = (s32)func_0028DDA0;
    }
}
extern s32 D_00470558;
extern void *D_0047054C;
extern void *D_004708A0;
extern u8 D_004B4B48[];
extern u8 D_004B4B50[];
extern u8 D_004B4B40[];
extern s8 D_004B4B64[];
extern s8 D_004B4B65[];
extern s32 func_001EF510(s32, s32);
extern void func_001EF930(u8 *, s32);
extern void amHeap_Free(void *);
void func_0028A9E0(u8 *arg0);
void func_00289F30(u8 *arg0) {
    switch (gMcState) {
    case 2:
        if (D_00470558 == 0xD680) {
            break;
        }
    case 3:
        func_00288870(9);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_00289E80;
        if (D_0047054C != 0) {
            amHeap_Free(D_0047054C);
            D_0047054C = 0;
        }
        return;
    default:
        return;
    }
    D_004708A0 = D_0047054C;
    D_0047054C = 0;
    if (func_001EF510((s32)D_004708A0, 0xD680) != 0) {
        func_00288870(9);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_00289E80;
        amHeap_Free(D_004708A0);
        D_004708A0 = 0;
        return;
    }
    *(s64 *)D_004B4B48 = 1;
    *(s32 *)D_004B4B50 = 1;
    func_001EF930(D_004B4B40, (s32)D_004708A0);
    amHeap_Free(D_004708A0);
    D_004B4B65[0] = 0;
    D_004708A0 = 0;
    D_004B4B64[0] = (s8)D_0047084C;
    func_00288870(0xA);
    MC_SETFUNC(arg0, func_0028DDF0);
    D_00470894 = (s32)func_0028A9E0;
    D_00470850 = 0x78;
}
typedef struct McDateTime {
    u8 resv2;
    u8 sec;
    u8 min;
    u8 hour;
    u8 day;
    u8 month;
    u16 year;
} McDateTime;

typedef struct McName {
    u8 name[32];
} McName;

typedef struct McDirEnt {
    McDateTime create;
    McDateTime modify;
    u32 size;
    u16 attr;
    u16 resv1;
    u32 resv2;
    u32 pdaAplNo;
    McName name;
} McDirEnt;

extern McDirEnt D_005AA380;
extern char D_0046B8F0[];
extern u8 D_005AA3C0[];
s32 amMc_Load(s32, s32, char *, void *, McDirEnt *, u32);

void func_0028A0A0(u8 *arg0) {
    McDirEnt *ent;

    switch (gMcState) {
    case 2:
    case 3:
        break;
    default:
        return;
    }

    ent = (McDirEnt *)func_00288AF0(D_005AA3C0, gMcResult, NULL);
    if (ent != NULL) {
        D_005AA380.create = ent->create;
        D_005AA380.modify = ent->modify;
        D_005AA380.size = ent->size;
        D_005AA380.attr = ent->attr;
        D_005AA380.resv1 = ent->resv1;
        D_005AA380.resv2 = ent->resv2;
        D_005AA380.pdaAplNo = ent->pdaAplNo;
        D_005AA380.name = ent->name;

        if (amMc_Load(D_0047084C, 0, D_0046B8F0, NULL, &D_005AA380, 0) != 0) {
            func_00288870(9);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470894 = (s32)func_00289E80;
        } else {
            func_00288870(8);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470894 = (s32)func_00289F30;
        }
    } else {
        switch (gMcResult) {
        case -4:
        case -5:
        case -2:
        case -6:
        case 0:
            func_00288870(7);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470894 = (s32)func_00289E80;
            break;
        default:
            func_00288870(9);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470894 = (s32)func_00289E80;
            break;
        }
    }
}
extern char D_0046B9A0[];
extern u8 D_005AA3C0[];
extern void func_00289E80(void);
extern void func_0028A0A0(u8 *arg0);
s32 amMc_GetDir(s32, s32, char *, u8 *, s32);

void func_0028A300(u8 *arg0) {
    switch (gMcState) {
    case 2:
        break;
    case 3:
        gMcResult = -5;
        break;
    default:
        return;
    }

    switch (gMcResult) {
    case 0:
    case -1:
    case -2:
        if (gMcInfo[D_0047084C].format != 0) {
            if (amMc_GetDir(D_0047084C, 0, D_0046B9A0, D_005AA3C0, 6) != 0) {
                func_00288870(4);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470894 = (s32)func_00289E80;
            } else {
                MC_SETFUNC(arg0, func_0028A0A0);
            }
        } else {
            func_00288870(0x19);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470894 = (s32)func_00289E80;
        }
        break;
    case -5:
    default:
        func_00288870(4);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_00289E80;
        break;
    }
}
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern u16 D_0049308A[];
extern u16 D_004930EA[];
extern void func_00289E80(void);
void func_0028A480(u8 *arg0) {
    s32 btn;

    func_002880B0(D_00470854);
    btn = D_00492FCE[0] | D_00493086[0];
    if (btn & 0x1000) {
        MC_SE(5);
        D_00470858 = 2;
        func_00288870(-1);
        { McTask *t = D_0047088C; MC_SETFUNC(t, func_0028DDB0); }
        D_00470894 = (s32)func_0028DDA0;
    } else if (btn & 0x4000) {
        if (D_00470854 != 0) {
            MC_SE(5);
            D_00470858 = 2;
            func_00288870(-1);
            { McTask *t = D_0047088C; MC_SETFUNC(t, func_0028DDB0); }
            D_00470894 = (s32)func_0028DDA0;
        } else {
            MC_SE(3);
            if (amMc_GetInfo(D_0047084C, 0, 1) != 0) {
                func_00288870(4);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470894 = (s32)func_00289E80;
            } else {
                func_00288870(0x20);
                MC_SETFUNC(arg0, func_0028A300);
            }
            return;
        }
    } else {
        switch (((D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0])) & 0x50) {
        case 0x10:
        case 0x40:
            MC_SE(2);
            D_00470854 ^= 1;
            break;
        default:
            return;
        }
    }
}
extern s32 D_00470850;
extern s32 D_00470870;
extern u8 D_004B4B40[];
extern s32 D_004B4BE0[];
extern s8 D_004B4B64[];
extern s32 func_001EF510(s32, s32);
extern void func_001EF930(u8 *, s32);
extern void func_001EF730(s32);
void func_0028A9E0(u8 *arg0);
void func_0028A730(u8 *arg0) {
    s32 btn;

    func_002880B0(D_00470854);
    btn = D_00492FCE[0] | D_00493086[0];
    if (btn & 0x1000) {
        MC_SE(5);
        D_00470858 = 2;
        func_00288870(-1);
        { McTask *t = D_0047088C; MC_SETFUNC(t, func_0028DDB0); }
        D_00470894 = (s32)func_0028DDA0;
    } else {
        if (btn & 0x4000) {
            if (D_00470854 != 0) {
                MC_SE(5);
                D_00470858 = 2;
                func_00288870(-1);
                { McTask *t = D_0047088C; MC_SETFUNC(t, func_0028DDB0); }
                D_00470894 = (s32)func_0028DDA0;
            } else {
                MC_SE(3);
                func_001EF510(D_00470870, 0xD680);
                func_001EF930(D_004B4B40, D_00470870);
                func_001EF730(D_00470870);
                D_004B4BE0[0] = 0;
                D_004B4B64[0] = -1;
                func_00288870(3);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470894 = (s32)func_0028A9E0;
                D_00470850 = 0x78;
            }
        }
        switch (((D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0])) & 0x50) {
        case 0x10:
        case 0x40:
            MC_SE(2);
            D_00470854 ^= 1;
            break;
        default:
            return;
        }
    }
}
void func_0028A9E0(u8 *arg0) {
    if (--D_00470850 == 0 || ((D_00492FCE[0] | D_00493086[0]) & 0x4000)) {
        MC_SE(3);
        D_00470858 = 1;
        func_00288870(-1);
        { McTask *t = D_0047088C; MC_SETFUNC(t, func_0028DDB0); }
        D_00470894 = (s32)func_0028DDA0;
    }
}
extern s32 D_00470860;
/* The sound of each step of the slot animation, -1 ends it (8 bytes in .sdata) */
typedef struct McSteps {
    s8 se[8];
} McSteps;
extern McSteps D_00470050;
void func_0028AAA0(u8 *arg0) {
    McSteps steps;
    s32 k;

    steps = D_00470050;
    if (D_00470888 == 0x12 && D_00470860 == 0) {
        MC_SETFUNC(arg0, func_0028A9E0);
    }
    if (--D_00470850 == 0 || ((D_00492FCE[0] | D_00493086[0]) & 0x4000)) {
        D_00470850 = 0x78;
        MC_SE(3);
        switch (D_00470888) {
        case 0x12:
            k = D_00470860;
            if (k != 0) {
                if (((k >> 1) & 1) && ((k >> 2) & 1)) {
                    func_00288870(0x27);
                    D_00470860 = 7;
                } else if ((k >> 2) & 1) {
                    func_00288870(0x26);
                    D_00470860 = 3;
                } else if ((k >> 1) & 1) {
                    func_00288870(0x25);
                    D_00470860 = 1;
                }
            } else {
                MC_SETFUNC(arg0, func_0028A9E0);
            }
            break;
        case 0x25:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2A:
            k = D_00470860;
            if (steps.se[k] >= 0) {
                D_00470860 = k - 1;
                func_00288870(steps.se[k]);
                MC_SETFUNC(arg0, func_0028DDF0);
                if (steps.se[D_00470860] < 0) {
                    D_00470894 = (s32)func_0028A9E0;
                } else {
                    D_00470894 = (s32)func_0028AAA0;
                }
            } else {
                MC_SETFUNC(arg0, func_0028A9E0);
            }
            break;
        default:
            MC_SETFUNC(arg0, func_0028A9E0);
            break;
        }
    }
}
extern u8 D_005AA3C0[];
extern char D_00453650[];
extern char D_0046B8F0[];
extern s32 func_00288AF0(u8 *, s32, char *);
extern void func_0026D9C0(s32, s32);
void func_0028BEB0(u8 *arg0);
void func_0028AD20(u8 *arg0) {
    switch (gMcState) {
    default:
        return;
    case 2:
    case 3:
        break;
    }
    if (func_00288AF0(D_005AA3C0, gMcResult, D_00453650) != 0) {
        D_00470860 |= 2;
        func_001EF510(D_00470870, 0xD680);
        ((u8 *)D_00470870)[0xD61A] = 1;
        func_0026D9C0(D_00470870, 0x1FD);
        if (D_00470860 & 4) {
            ((u8 *)D_00470870)[0xD607] = 1;
            func_0026D9C0(D_00470870, 0x1EA);
        }
        func_001EF730(D_00470870);
    }
    if (amMc_Save(D_0047084C, 0, D_0046B8F0, D_00470870, 0xD680) != 0) {
        MC_SETFUNC(arg0, func_0028BDB0);
        D_00470898 = 0;
    } else {
        MC_SETFUNC(arg0, func_0028BEB0);
    }
}
extern char D_004536C0[];
extern char D_0046B9E0[];
s32 amMc_GetDir(s32, s32, char *, u8 *, s32);
void func_0028AE60(u8 *arg0) {
    switch (gMcState) {
    default:
        return;
    case 2:
    case 3:
        break;
    }
    if (func_00288AF0(D_005AA3C0, gMcResult, D_004536C0) != 0) {
        D_00470860 |= 4;
        func_001EF510(D_00470870, 0xD680);
        ((u8 *)D_00470870)[0xD52E] = 1;
        func_0026D9C0(D_00470870, 0x111);
        func_001EF730(D_00470870);
    }
    if (amMc_GetDir(D_0047084C, 0, D_0046B9E0, D_005AA3C0, 6) != 0) {
        if (amMc_Save(D_0047084C, 0, D_0046B8F0, D_00470870, 0xD680) != 0) {
            MC_SETFUNC(arg0, func_0028BDB0);
            D_00470898 = 0;
        } else {
            MC_SETFUNC(arg0, func_0028BEB0);
        }
    } else {
        MC_SETFUNC(arg0, func_0028AD20);
    }
}
extern s32 D_00470864;
extern s32 D_00470868;
void func_0028A730(u8 *arg0);
extern void func_0028C580(u8 *);
extern void func_0028D4D0(u8 *arg0);
void func_0028AFB0(u8 *arg0) {
    s32 btn;

    func_002880B0(D_00470854);
    btn = D_00492FCE[0] | D_00493086[0];
    if (btn & 0x1000) {
        MC_SE(5);
        func_00288870(2);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028A730;
        D_00470854 = 1;
    } else if (btn & 0x4000) {
        if (D_00470854 != 0) {
            MC_SE(5);
            func_00288870(2);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470894 = (s32)func_0028A730;
            D_00470854 = 1;
        } else {
            MC_SE(3);
            if (amMc_GetInfo(D_0047084C, 0, 1) != 0) {
                func_00288870(4);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470858 = 3;
                D_00470894 = (s32)func_0028C580;
                D_00470854 = 1;
            } else {
                D_00470864 = 0;
                D_00470868 = 0;
                func_00288870(0x20);
                MC_SETFUNC(arg0, func_0028D4D0);
            }
        }
        return;
    } else {
        switch (((D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0])) & 0x50) {
        case 0x10:
        case 0x40:
            MC_SE(2);
            D_00470854 ^= 1;
            break;
        default:
            return;
        }
    }
}
extern s32 gMcState;
extern s32 gMcResult;
extern s32 D_0047084C;
extern s32 D_00470854;
extern s32 D_00470858;
extern s32 D_00470860;
extern s32 D_00470894;
extern void func_00288870(s32);
extern void func_0028DDF0(u8 *);
extern void func_0028AFB0(u8 *);
extern void func_0028C580(u8 *);
void func_0028B270(u8 *arg0) {
    switch (gMcState) {
    case 2:
        break;
    case 3:
        gMcResult = -5;
        break;
    default:
        return;
    }
    D_00470860 = 0;
    switch (gMcResult) {
    case 0:
    case -1:
    case -2:
        func_00288870(D_0047084C + 0xB);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028AFB0;
        D_00470854 = 1;
        break;
    case -5:
    default:
        func_00288870(4);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470858 = 3;
        D_00470894 = (s32)func_0028C580;
        D_00470854 = 1;
    }
}
extern u8 D_00470840[8];
extern char D_0046B9F8[];
extern u32 func_0012EAE0(s32);
extern void *amHeap_Alloc(s32, s32, char *, s32);
extern void func_001F0280(u8 *);
extern void func_001EFDB0(void *, u8 *);
extern void BtbEntry_DecodeColors(void *, void *);
void func_0028B270(u8 *arg0);
void func_0028B380(u8 *arg0) {
    s32 pad;
    s32 sel;

    func_002880B0(D_00470854);
    pad = D_00492FCE[0] | D_00493086[0];
    if (pad & 0x1000) {
        MC_SE(5);
        D_00470858 = 2;
        func_00288870(-1);
        { McTask *t = D_0047088C; MC_SETFUNC(t, func_0028DDB0); }
        D_00470894 = (s32)func_0028DDA0;
        return;
    }
    if (pad & 0x4000) {
        if (D_00470854 != 0) {
            MC_SE(5);
            D_00470858 = 2;
            func_00288870(-1);
            { McTask *t = D_0047088C; MC_SETFUNC(t, func_0028DDB0); }
            D_00470894 = (s32)func_0028DDA0;
        } else {
            MC_SE(3);
            D_004708A0 = amHeap_Alloc(0xD680, 0, D_0046B9F8, 0x8B8);
            func_001F0280(D_004B4B40);
            func_001EFDB0(D_004708A0, D_004B4B40);
            ((u8 *)D_004708A0)[0x30] = D_00470840[7];
            ((u8 *)D_004708A0)[0x31] = D_00470840[6];
            ((u8 *)D_004708A0)[0x32] = D_00470840[5];
            ((u8 *)D_004708A0)[0x33] = D_00470840[3];
            ((u8 *)D_004708A0)[0x34] = D_00470840[2];
            ((u8 *)D_004708A0)[0x35] = D_00470840[1];
            *(u16 *)((u8 *)D_004708A0 + 0x36) = func_0012EAE0(D_00470840[1] & 0x1F);
            *(u32 *)((u8 *)D_004708A0 + 0x38) = func_0012EAE0(D_00470840[2] & 0x1F);
            *(u32 *)((u8 *)D_004708A0 + 0x3C) = func_0012EAE0(D_00470840[5] & 0x1F);
            *(u32 *)((u8 *)D_004708A0 + 0x50) = 0;
            BtbEntry_DecodeColors(D_004708A0, D_00470840);
            func_001EF730((s32)D_004708A0);
            D_00470870 = (s32)D_004708A0;
            if (amMc_GetInfo(D_0047084C, 0, 1) != 0) {
                func_00288870(4);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470858 = 3;
                D_00470894 = (s32)func_0028C580;
                D_00470854 = 1;
            } else {
                D_00470864 = 0;
                D_00470868 = 0;
                func_00288870(0x20);
                MC_SETFUNC(arg0, func_0028B270);
            }
        }
        return;
    }
    sel = ((D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0])) & 0x50;
    switch (sel) {
    case 0x10:
    case 0x40:
        MC_SE(2);
        D_00470854 ^= 1;
        break;
    default:
        return;
    }
}
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern u16 D_0049308A[];
extern u16 D_004930EA[];
extern void func_00289E80(void);
extern void func_0028D4D0(u8 *arg0);
extern void func_0028C580(u8 *);
void func_0028B720(u8 *arg0) {
    s32 btn;

    func_002880B0(D_00470854);
    btn = D_00492FCE[0] | D_00493086[0];
    if (btn & 0x1000) {
        MC_SE(5);
        D_00470858 = 2;
        func_00288870(-1);
        { McTask *t = D_0047088C; MC_SETFUNC(t, func_0028DDB0); }
        D_00470894 = (s32)func_0028DDA0;
    } else if (btn & 0x4000) {
        if (D_00470854 != 0) {
            MC_SE(5);
            D_00470858 = 2;
            func_00288870(-1);
            { McTask *t = D_0047088C; MC_SETFUNC(t, func_0028DDB0); }
            D_00470894 = (s32)func_0028DDA0;
        } else {
            MC_SE(3);
            if (amMc_GetInfo(D_0047084C, 0, 1) != 0) {
                func_00288870(4);
                func_0028C580(arg0);
            } else {
                func_00288870(0x20);
                MC_SETFUNC(arg0, func_0028D4D0);
            }
        }
        return;
    } else {
        switch (((D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0])) & 0x50) {
        case 0x10:
        case 0x40:
            MC_SE(2);
            D_00470854 ^= 1;
            break;
        default:
            return;
        }
    }
}
extern s32 D_00470048;
extern s32 D_00470874;
s32 memcmp(const void *, const void *, u32);
extern void func_0028D1E0(u8 *);
/* After the card was read: the save there is the same one (or not), and what to do next depends on the mode
   (D_00470048); on a read error, the same choice without the comparison. */
void func_0028B9B0(u8 *arg0) {
    s32 same;

    switch (gMcState) {
    case 2:
        if (D_00470558 == 0xD680) {
            break;
        }
        goto noread;
    case 3:
        goto noread;
    default:
        return;
    }
    D_004708A0 = D_0047054C;
    D_0047054C = NULL;
    if (func_001EF510((s32)D_004708A0, 0xD680) != 0) {
        amHeap_Free(D_004708A0);
        D_004708A0 = NULL;
        goto noread;
    }
    if (D_00470874 != 0 && memcmp((u8 *)D_004708A0 + 0x30, (void *)D_00470874, 0x24) != 0) {
        same = 0;
    } else {
        same = 1;
    }
    amHeap_Free(D_004708A0);
    D_004708A0 = NULL;
    switch (D_00470048) {
    case 2:
        if (D_00470868 != 0) {
            goto save;
        }
        if (same) {
            func_00288870(0x15);
        } else {
            func_00288870(0x17);
        }
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028D1E0;
        D_00470854 = 1;
        break;
    case 5:
    case 4:
        if (D_00470868 != 0 || same) {
            goto save;
        }
        func_00288870(0x17);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028D1E0;
        D_00470854 = 1;
        break;
    case 8:
    case 9:
    case 10:
        if (same) {
            goto save;
        }
        func_00288870(0x2B);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028C580;
        D_00470854 = 1;
        break;
    }
    return;

save:
    if (D_00470048 == 4 || D_00470048 == 2) {
        D_004708A0 = amHeap_Alloc(0xD680, 0, D_0046B9F8, 0x815);
        func_001EFDB0(D_004708A0, D_004B4B40);
        BtbEntry_DecodeColors(D_004708A0, D_00470840);
        func_001EF730((s32)D_004708A0);
        D_00470870 = (s32)D_004708A0;
    }
    if (amMc_Save(D_0047084C, 0, D_0046B8F0, D_00470870, 0xD680) != 0) {
        func_00288870(0x1C);
        MC_SETFUNC(arg0, func_0028C580);
    } else {
        func_00288870(0x1A);
        MC_SETFUNC(arg0, func_0028BEB0);
    }
    return;

noread:
    switch (D_00470048) {
    case 2:
    case 4:
    case 5:
        if (D_00470868 != 0) {
            goto save;
        }
        func_00288870(0x17);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028D1E0;
        D_00470854 = 1;
        break;
    case 8:
    case 9:
    case 10:
        func_00288870(0x2B);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028C580;
        D_00470854 = 1;
        break;
    default:
        func_00288870(0x18);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028DDA0;
        D_00470854 = 1;
        break;
    }
}
extern char *D_00453740[];
s32 amMc_Unformat(s32, s32, void *);
void func_0028BDB0(u8 *arg0) {
    do {
        if (!(D_00470898 & 1)) {
            if (amMc_Unformat(D_0047084C, 0, D_00453740[D_00470898 >> 1]) != 0) {
                D_00470898 += 2;
            } else {
                D_00470898 += 1;
                return;
            }
        } else {
            switch (gMcState) {
            case 2:
            case 3:
                D_00470898 += 1;
                break;
            default:
                return;
            }
        }
    } while (D_00470898 < 2);
    func_00288870(0x13);
    MC_SETFUNC(arg0, func_0028DDF0);
    D_00470858 = 3;
    D_00470894 = (s32)func_0028C580;
}
extern s32 D_00470874;
extern char D_004B4BC0[];
extern s32 D_00470870;
extern s32 func_001EF510(s32, s32);
extern void func_001EF930(u8 *, s32);
extern void func_001EF730(s32);
extern s8 D_004B4B64[];
extern s8 D_004B4B65[];
extern s32 D_00470048;
extern s32 D_00470850;
extern s32 D_00470830;
extern void func_0028AAA0(u8 *arg0);
extern void func_0028C4C0(u8 *arg0);
extern void func_0028DF10(void);
s32 memcmp(const void *, const void *, u32);

void func_0028BEB0(u8 *arg0) {
    switch (gMcState) {
    case 2:
        break;
    case 3:
        MC_SETFUNC(arg0, func_0028BDB0);
        D_00470898 = 0;
        return;
    default:
        return;
    }

    if (D_00470874 != 0 && memcmp(D_004B4BC0, (void *)D_00470874, 0x24) == 0) {
        func_001EF510(D_00470870, 0xD680);
        func_001EF930(D_004B4B40, D_00470870);
        func_001EF730(D_00470870);
    }

    D_004B4B65[0] = 0;
    D_004B4B64[0] = D_0047084C;

    switch (D_00470048) {
    case 0:
        func_001EF510(D_00470870, 0xD680);
        func_001EF930(D_004B4B40, D_00470870);
        func_001EF730(D_00470870);
        func_00288870(0x12);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470850 = 0x78;
        D_00470894 = (s32)func_0028AAA0;
        return;
    case 4:
    case 5:
    case 2:
        D_00470858 = 1;
        func_00288870(0x1B);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470858 = 1;
        D_00470850 = 0x78;
        D_00470894 = (s32)func_0028C4C0;
        return;
    case 8:
    case 9:
        D_00470830 = 1;
        MC_SETFUNC(arg0, func_0028DF10);
        return;
    case 10:
        func_00288870(-1);
        D_00470894 = (s32)func_0028DDA0;
        D_00470858 = 1;
        MC_SETFUNC(arg0, func_0028DDB0);
        return;
    default:
        D_00470830 = 1;
        MC_SETFUNC(arg0, func_0028DF10);
        return;
    }
}
extern s32 D_00470048;
extern s32 D_00470898;
extern char D_0046BA10[];
extern u8 D_005AA3C0[];
extern char D_0046B8F0[];
extern s32 D_00470860;
void func_0028AE60(u8 *arg0);
void func_0028AD20(u8 *arg0);
void func_0028C0F0(u8 *arg0) {
    switch (gMcState) {
    case 2:
        break;
    case 3:
        MC_SETFUNC(arg0, func_0028BDB0);
        D_00470898 = 0;
        return;
    default:
        return;
    }
    if (D_00470048 == 0) {
        D_00470860 = 0;
        func_00288870(0x11);
        if (amMc_GetDir(D_0047084C, 0, D_0046BA10, D_005AA3C0, 6) == 0) {
            MC_SETFUNC(arg0, func_0028AE60);
        } else if (amMc_GetDir(D_0047084C, 0, D_0046BA10, D_005AA3C0, 6) == 0) {
            MC_SETFUNC(arg0, func_0028AD20);
        } else {
            return;
        }
    } else {
        if (amMc_Save(D_0047084C, 0, D_0046B8F0, D_00470870, 0xD680) != 0) {
            MC_SETFUNC(arg0, func_0028BDB0);
            D_00470898 = 0;
        } else {
            MC_SETFUNC(arg0, func_0028BEB0);
        }
    }
}
extern s32 D_0047087C;
extern char D_0046B920[];
extern void func_0028C0F0(u8 *arg0);
void func_0028C250(u8 *arg0) {
    switch (gMcState) {
    case 2:
        break;
    case 3:
        MC_SETFUNC(arg0, func_0028BDB0);
        D_00470898 = 0;
        return;
    default:
        return;
    }
    if (amMc_Save(D_0047084C, 0, D_0046B920, D_0047087C, 0xBC4A) != 0) {
        MC_SETFUNC(arg0, func_0028BDB0);
        D_00470898 = 0;
    } else {
        MC_SETFUNC(arg0, func_0028C0F0);
    }
}
extern s32 D_00470878;
extern char D_0046B940[];
void func_0028C310(u8 *arg0) {
    switch (gMcState) {
    case 2:
        break;
    case 3:
        if (gMcResult < -10) {
            MC_SETFUNC(arg0, func_0028BDB0);
            D_00470898 = 0;
            return;
        }
        break;
    default:
        return;
    }
    if (amMc_Save(D_0047084C, 0, D_0046B940, D_00470878, 0x3C4) != 0) {
        MC_SETFUNC(arg0, func_0028BDB0);
        D_00470898 = 0;
    } else {
        MC_SETFUNC(arg0, func_0028C250);
    }
}
extern char D_0046BA30[];
s32 amMc_Unformat(s32, s32, void *);
void func_0028C3E0(u8 *arg0) {
    switch (gMcState) {
    case 2:
        break;
    case 3:
        if (gMcResult != -4) {
            func_00288870(0x13);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470858 = 3;
            D_00470894 = (s32)func_0028C580;
            return;
        }
        break;
    default:
        return;
    }
    if (amMc_Unformat(D_0047084C, 0, D_0046BA30) != 0) {
        MC_SETFUNC(arg0, func_0028BDB0);
        D_00470898 = 0;
    } else {
        MC_SETFUNC(arg0, func_0028C310);
    }
}
void func_0028C4C0(u8 *arg0) {
    if (--D_00470850 == 0 || ((D_00492FCE[0] | D_00493086[0]) & 0x4000)) {
        MC_SE(3);
        func_00288870(-1);
        MC_SETFUNC(arg0, func_0028DDB0);
        D_00470894 = (s32)func_0028DDA0;
    }
}
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern s32 D_00470048;
extern s32 D_0047085C;
extern s32 D_00470864;
extern s32 D_00470868;
extern void func_0028A730(u8 *arg0);
extern void func_0028B720(u8 *arg0);

void func_0028C580(u8 *arg0) {
    if ((D_00492FCE[0] | D_00493086[0]) & 0x4000) {
        MC_SE(3);
        switch (D_00470048) {
        case 0:
            func_00288870(2);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470894 = (s32)func_0028A730;
            D_00470854 = 1;
            break;
        case 2:
            func_00288870(-1);
            MC_SETFUNC(arg0, func_0028DDB0);
            D_00470894 = (s32)func_0028DDA0;
            break;
        case 4:
        case 5:
        case 9:
        case 10:
        case 8:
            func_00288870(D_0047085C);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470854 = 0;
            D_00470864 = 0;
            D_00470894 = (s32)func_0028B720;
            D_00470868 = 0;
            break;
        default:
            func_00288870(-1);
            MC_SETFUNC(arg0, func_0028DDB0);
            D_00470894 = (s32)func_0028DDA0;
            break;
        }
    }
}

void func_0028C730(void) {
}

/* After the save was searched for on the card: load it (or not) by mode; when the card has no save, create it. */
void func_0028C740(u8 *arg0) {
    McDirEnt *ent;

    switch (gMcState) {
    case 2:
    case 3:
        break;
    default:
        return;
    }

    ent = (McDirEnt *)func_00288AF0(D_005AA3C0, gMcResult, NULL);
    if (ent != NULL) {
        D_005AA380.create = ent->create;
        D_005AA380.modify = ent->modify;
        D_005AA380.size = ent->size;
        D_005AA380.attr = ent->attr;
        D_005AA380.resv1 = ent->resv1;
        D_005AA380.resv2 = ent->resv2;
        D_005AA380.pdaAplNo = ent->pdaAplNo;
        D_005AA380.name = ent->name;

        switch (D_00470048) {
        case 0:
            if (D_00470868 != 0) {
                goto create;
            }
            func_00288870(0x14);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470894 = (s32)func_0028D1E0;
            D_00470854 = 1;
            break;
        case 2:
        case 4:
        case 5:
            if (amMc_Load(D_0047084C, 0, D_0046B8F0, NULL, &D_005AA380, 0) != 0) {
                if (D_00470868 != 0) {
                    goto create;
                }
                func_00288870(0x18);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470858 = 3;
                D_00470894 = (s32)func_0028C730;
                D_00470854 = 1;
            } else {
                MC_SETFUNC(arg0, func_0028B9B0);
            }
            break;
        case 8:
        case 9:
        case 10:
            if (amMc_Load(D_0047084C, 0, D_0046B8F0, NULL, &D_005AA380, 0) != 0) {
                func_00288870(0x2B);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470894 = (s32)func_0028C580;
            } else {
                MC_SETFUNC(arg0, func_0028B9B0);
            }
            break;
        }
    } else {
        switch (gMcResult) {
        case -2:
        case -4:
        case -5:
        case -6:
        case 0:
            switch (D_00470048) {
            case 8:
            case 9:
            case 10:
                func_00288870(7);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470894 = (s32)func_0028C580;
                break;
            default:
                func_002889C0(arg0, D_005AA3C0, gMcResult);
                break;
            }
            break;
        default:
            if (gMcResult < -10) {
                goto broken;
            }
            if (D_00470868 != 0) {
                func_002889C0(arg0, D_005AA3C0, gMcResult);
            } else {
                func_00288870(0x16);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470854 = 1;
                D_00470894 = (s32)func_0028D1E0;
            }
            break;
        }
    }
    return;

create:
    switch (D_00470048) {
    case 0:
        func_00288870(0x11);
        if (amMc_GetDir(D_0047084C, 0, D_0046BA10, D_005AA3C0, 6) == 0) {
            MC_SETFUNC(arg0, func_0028AE60);
            return;
        }
        if (amMc_GetDir(D_0047084C, 0, D_0046B9E0, D_005AA3C0, 6) == 0) {
            MC_SETFUNC(arg0, func_0028AD20);
            return;
        }
    case 2:
    case 4:
    case 5:
    default:
        if (amMc_Save(D_0047084C, 0, D_0046B8F0, D_00470870, 0xD680) != 0) {
            MC_SETFUNC(arg0, func_0028BDB0);
            D_00470898 = 0;
        } else {
            func_00288870(0x11);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470894 = (s32)func_0028BEB0;
        }
        break;
    }
    return;

broken:
    func_00288870(4);
    MC_SETFUNC(arg0, func_0028DDF0);
    D_00470858 = 3;
    D_00470894 = (s32)func_0028C580;
}
extern s32 D_00470850;
extern s32 D_00470864;
extern s32 D_00470868;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern void func_00288870(s32);
extern void func_0028DDF0(u8 *);
extern void func_0028D4D0(u8 *arg0);
extern void func_0028C580(u8 *);
void func_0028CCE0(u8 *arg0) {
    if (--D_00470850 == 0 || ((D_00492FCE[0] | D_00493086[0]) & 0x4000)) {
        if ((D_00492FCE[0] | D_00493086[0]) & 0x4000) {
            MC_SE(3);
        }
        if (amMc_GetInfo(D_0047084C, 0, 1) != 0) {
            func_00288870(4);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470858 = 3;
            D_00470894 = (s32)func_0028C580;
            D_00470854 = 1;
        } else {
            D_00470864 = 0;
            D_00470868 = 0;
            func_00288870(0x20);
            MC_SETFUNC(arg0, func_0028D4D0);
        }
    }
}
void func_0028CCE0(u8 *arg0);
void func_0028CE10(u8 *arg0) {
    switch (gMcState) {
    case 2:
        break;
    case 3:
        gMcResult = -5;
        break;
    default:
        return;
    }
    if (gMcResult == 0) {
        func_00288870(0xD);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470850 = 0x3C;
        D_00470894 = (s32)func_0028CCE0;
    } else {
        func_00288870(0xE);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470858 = 3;
        D_00470894 = (s32)func_0028C580;
    }
}
extern s32 D_00470048;
extern s32 D_0047085C;
void func_0028CEF0(u8 *arg0) {
    s32 btn;

    func_002880B0(D_00470854);
    btn = D_00492FCE[0] | D_00493086[0];
    if (!(btn & 0x1000)) {
        if (btn & 0x4000) {
            if (D_00470854 == 0) {
                MC_SE(3);
                if (amMc_GetInfo(D_0047084C, 0, 1) != 0) {
                    func_00288870(4);
                    MC_SETFUNC(arg0, func_0028DDF0);
                    D_00470858 = 3;
                    D_00470894 = (s32)func_0028C580;
                    D_00470854 = 1;
                } else {
                    D_00470864 = 1;
                    D_00470868 = 0;
                    func_00288870(0x20);
                    MC_SETFUNC(arg0, func_0028D4D0);
                }
                return;
            }
        } else {
            switch (((D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0])) & 0x50) {
            case 0x10:
            case 0x40:
                MC_SE(2);
                D_00470854 ^= 1;
                break;
            }
            return;
        }
    }
    MC_SE(5);
    switch (D_00470048) {
    case 0:
        func_00288870(2);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028A730;
        D_00470854 = 1;
        break;
    case 2:
        D_00470858 = 2;
        func_00288870(-1);
        MC_SETFUNC(arg0, func_0028DDB0);
        D_00470894 = (s32)func_0028DDA0;
        break;
    case 4:
    case 5:
        func_00288870(D_0047085C);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470854 = 0;
        D_00470864 = 0;
        D_00470894 = (s32)func_0028B720;
        D_00470868 = 0;
        break;
    }
}
void func_0028D1E0(u8 *arg0) {
    s32 btn;

    func_002880B0(D_00470854);
    btn = D_00492FCE[0] | D_00493086[0];
    if (!(btn & 0x1000)) {
        if (btn & 0x4000) {
            if (D_00470854 == 0) {
                MC_SE(3);
                if (amMc_GetInfo(D_0047084C, 0, 1) != 0) {
                    func_00288870(4);
                    MC_SETFUNC(arg0, func_0028DDF0);
                    D_00470858 = 3;
                    D_00470894 = (s32)func_0028C580;
                    D_00470854 = 1;
                } else {
                    D_00470868 = 1;
                    D_00470864 = 0;
                    func_00288870(0x20);
                    MC_SETFUNC(arg0, func_0028D4D0);
                }
                return;
            }
        } else {
            switch (((D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0])) & 0x50) {
            case 0x10:
            case 0x40:
                MC_SE(2);
                D_00470854 ^= 1;
                break;
            default:
                return;
            }
            return;
        }
    }
    MC_SE(5);
    switch (D_00470048) {
    case 0:
        func_00288870(2);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028A730;
        D_00470854 = 1;
        break;
    case 2:
        D_00470858 = 2;
        func_00288870(-1);
        MC_SETFUNC(arg0, func_0028DDB0);
        D_00470894 = (s32)func_0028DDA0;
        break;
    case 4:
    case 5:
        func_00288870(D_0047085C);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470854 = 0;
        D_00470864 = 0;
        D_00470894 = (s32)func_0028B720;
        D_00470868 = 0;
        break;
    }
}
s32 amMc_Format(s32, s32);
void func_0028C740(u8 *arg0);
void func_0028D4D0(u8 *arg0) {
    switch (gMcState) {
    case 2:
        break;
    case 3:
        gMcResult = -5;
        break;
    default:
        return;
    }

    switch (gMcResult) {
    case 0:
    case -1:
    case -2:
        if (gMcInfo[D_0047084C].format != 0) {
            if (amMc_GetDir(D_0047084C, 0, D_0046B9A0, D_005AA3C0, 6) != 0) {
                goto fail;
            }
            MC_SETFUNC(arg0, func_0028C740);
        } else {
            switch (D_00470048) {
            case 0:
            case 2:
                if (D_00470864 != 0) {
                    if (amMc_Format(D_0047084C, 0) != 0) {
                        goto fail;
                    }
                    func_00288870(0xC);
                    MC_SETFUNC(arg0, func_0028CE10);
                } else {
                    func_00288870(6);
                    MC_SETFUNC(arg0, func_0028DDF0);
                    D_00470894 = (s32)func_0028CEF0;
                    D_00470854 = 1;
                }
                break;
            case 5:
            case 4:
                if (D_00470864 != 0) {
                    if (amMc_Format(D_0047084C, 0) != 0) {
                        goto fail;
                    }
                    func_00288870(0xC);
                    MC_SETFUNC(arg0, func_0028CE10);
                } else if (D_00470868 != 0) {
                    func_00288870(6);
                    MC_SETFUNC(arg0, func_0028DDF0);
                    D_00470894 = (s32)func_0028CEF0;
                    D_00470854 = 1;
                } else {
                    func_00288870(0x17);
                    MC_SETFUNC(arg0, func_0028DDF0);
                    D_00470894 = (s32)func_0028D1E0;
                    D_00470854 = 1;
                }
                break;
            case 8:
            case 9:
            case 0xA:
                func_00288870(0x19);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470858 = 3;
                D_00470894 = (s32)func_0028C580;
                break;
            default:
                goto fail;
            }
        }
        return;
    case -5:
    default:
        break;
    }
fail:
    switch (D_00470048) {
    case 0:
    case 2:
    case 4:
    case 5:
    case 8:
    case 9:
    case 0xA:
        func_00288870(4);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470858 = 3;
        D_00470894 = (s32)func_0028C580;
        break;
    }
}
INCLUDE_ASM("asm/nonmatchings/sys/mc_opr", func_0028D810);
extern s32 D_00470830;
void func_0028DF20(void);
void func_0028DDA0(void) {
    D_00470830 = D_00470858;
    func_0028DF20();
}
extern f32 D_00470884;
extern s32 D_00470894;
void func_0028DDB0(u8 *arg0) {
    s32 var_v1;

    if (D_00470884 == 0.0f) {
        var_v1 = D_00470894;
        if (var_v1 == 0) {
            var_v1 = 0;
        }
        *(s32 *)((u8 *)arg0 + 0x1C) = var_v1;
    }
}

extern f32 D_00470884;
void func_0028DDF0(u8 *arg0) {
    if (D_00470884 == 1.0f) {
        ((McTask *)arg0)->func = (D_00470894 == 0) ? NULL : (void *)D_00470894;
    }
}
void func_0028DF10(void);
void func_0028DE30(u8 *arg0) {
    D_00470884 = D_00470884 - 0.05f;
    if (D_00470884 <= 0.0f) {
        D_00470884 = 0.0f;
        MC_SETFUNC(arg0, func_0028DF10);
    } else {
        func_00288500();
    }
}
extern s32 func_0028D810();
void func_0028DEA0(u8 *arg0) {
    s32 (*var_v0)();

    D_00470884 = D_00470884 + 0.05f;
    if (!(D_00470884 < 1.0f)) {
        var_v0 = func_0028D810;
        D_00470884 = 1.0f;
        if (func_0028D810 == NULL) {
            var_v0 = NULL;
        }
        *(s32 (**)())((u8 *)arg0 + 0x1C) = var_v0;
        func_0028D810();
        return;
    }
    func_00288500();
}

void func_0028DF10(void) {
}

extern void amHeap_Free(void *);
extern void amTask_Kill(void *);
extern s32 D_00470048;
extern s32 D_00470838;
extern s32 D_0047083C;
extern s32 D_00470848;

extern void *D_00470890;
extern void *D_0047089C;
extern void *D_004708A0;
extern void amHeap_Free(void *);
extern void amTask_Kill(void *);
void func_0028DF20(void) {
    if (D_0047088C != NULL) {
        amTask_Kill(D_0047088C);
    }
    if (D_00470890 != NULL) {
        amTask_Kill(D_00470890);
    }
    if (D_0047089C != NULL) {
        amHeap_Free(D_0047089C);
    }
    if (D_004708A0 != NULL) {
        amHeap_Free(D_004708A0);
    }
    D_00470848 = 0;
    D_0047088C = NULL;
    D_00470048 = -1;
    D_00470890 = NULL;
    D_00470884 = 0;
    D_0047089C = NULL;
    D_004708A0 = NULL;
    D_00470838 = 0;
    D_0047083C = 0;
}

INCLUDE_ASM("asm/nonmatchings/sys/mc_opr", func_0028DFC0);
