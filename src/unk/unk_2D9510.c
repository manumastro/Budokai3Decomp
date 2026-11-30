#include "common.h"

typedef struct Scene2D8 {
    char pad0[0x354];
    void *f354;
    char pad358[4];
    void *f35C;
    char pad360[0x18];
    s32 f378;
    char pad37C[0x10];
    f32 f38C;
    char pad390[4];
    f32 f394;
    char pad398[0xC];
    f32 f3A4;
} Scene2D8;

extern s8 D_004703F4;
extern Scene2D8 *gOptionWork;
extern void func_002D92C0(void);
extern void func_002D96D0(void);

void func_002D9510(void) {
    Scene2D8 *s = gOptionWork;
    f32 a;

    if (D_004703F4 != 3) {
        a = 1.0f;
    } else {
        a = 1.2f;
    }
    s->f394 += a;
    if (s->f394 > 60.0f) {
        s->f394 = 0.0f;
        s->f35C = func_002D92C0;
    }
}
void func_002D9580(void) {
    Scene2D8 *s = gOptionWork;
    f32 a;

    if (D_004703F4 != 3) {
        a = 1.0f;
    } else {
        a = 1.2f;
    }
    s->f394 += a;
    if (s->f394 > 20.0f) {
        s->f394 = 0.0f;
        s->f35C = func_002D92C0;
    }
}
/* differs: about 10 of 40: the constant 1.0f/1.2f selection ends in $f0 (the original keeps it in $f2) and the field load
   moves; reordering the float locals did not change it. */
extern s8 D_004703F4;
extern void func_002D9770(s32, f32);
void func_002D95F0(void)
{
  u8 *w = (u8 *) gOptionWork;
  f32 v;
  f32 k;
  f32 f12;
  if ((*((f32 *) (w + 0x38C))) < 20.0f)
  {
    f12 = 1.0f - ((*((f32 *) (w + 0x38C))) / 20.0f);
  }
  else
  {
    f12 = 0.0f;
  }
  func_002D9770(0, f12);
  k = (D_004703F4 != 3) ? (1.0f) : (1.2f);
  v = (*((f32 *) (w + 0x38C)) = (*((f32 *) (w + 0x38C))) + k);
  if (!(v < 30.0f))
  {
    *((s32 *) (w + 0x354)) = 0;
  }
}

extern void func_002D9770(s32, f32);

void func_002D96B0(void) {
    func_002D9770(0, 1.0f);
}
void func_002D96D0(void) {
    Scene2D8 *s = gOptionWork;
    f32 a;

    func_002D9770(0, s->f38C / 15.0f);
    if (D_004703F4 != 3) {
        a = 1.0f;
    } else {
        a = 1.2f;
    }
    s->f38C += a;
    if (s->f38C >= 15.0f) {
        s->f38C = 0.0f;
        s->f354 = func_002D96B0;
    }
}
extern void func_00228430(s32);
extern void func_00227A30(u8 *);
extern void func_0022C060(f32, s32);
extern void func_00228410();
extern void func_0022CD00(s32);
extern void amModel_SetCurrent(s32, s32);
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_00470238;

void func_002D9770(s32 a0, f32 a1) {
    u8 *w = (u8 *)gOptionWork;
    s32 i;
    u8 *s1;
    u8 *s0;
    f32 v[4];

    for (i = 0; i < 6; i++) {
        if (i != *(s32 *)(w + 0x378)) {
            v[0] = 0.5f;
            v[1] = 0.5f;
            v[2] = 0.5f;
            v[3] = 1.0f;
        } else {
            v[0] = 1.0f;
            v[1] = 1.0f;
            v[2] = 1.0f;
            v[3] = 1.0f;
        }
        v[3] = a1;
        s1 = ((u8 **)(w + 0x18))[i];
        s0 = (u8 *)gOptionWork;
        func_00228430(0);
        func_00228430(0);
        if (a0 != 0) {
            func_00227A30((u8 *)a0);
        }
        {
            s32 val = *(s32 *)(s0 + 0xC);
            D_00470704 = val;
            D_00470708 = 0;
            D_0047070C = 0;
            amModel_SetCurrent(val, 0);
        }
        D_00470238 = 0;
        func_0022C060(1.0f, (s32)s1);
        func_00228410();
        if (v != 0) {
            __asm__ volatile("lqc2 $vf1, 0x0(%0)\n\tsqc2 $vf1, 0x0(%1)" : : "r"(v), "r"(*(u8 **)(s1 + 0x30) + 0x50) : "memory");
        }
        func_0022CD00((s32)s1);
        func_00228410();
    }
}
void func_002D98C0(void) {
    Scene2D8 *s = gOptionWork;
    f32 a;

    if (D_004703F4 != 3) {
        a = 1.0f;
    } else {
        a = 1.2f;
    }
    s->f38C += a;
    if (s->f38C >= 60.0f) {
        s->f38C = 0.0f;
        s->f354 = func_002D96D0;
    }
}
void func_002D9930(void) {
    Scene2D8 *s = gOptionWork;
    f32 a;

    if (D_004703F4 != 3) {
        a = 1.0f;
    } else {
        a = 1.2f;
    }
    s->f38C += a;
    if (s->f38C >= 20.0f) {
        s->f38C = 0.0f;
        s->f354 = func_002D96D0;
    }
}
extern void func_00228430(s32);
extern void func_00227A30(u8 *);
extern void func_0022C060(f32, s32);
extern void func_00228410();
extern void func_0022CD00(s32);
extern void amModel_SetCurrent(s32, s32);
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_00470238;

/* The draw of one model (as DrawModel in unk_2D2530.c): camera and position are optional. */
static inline void DrawModel9(u8 *s, u8 *m, void *eye, void *pos) {
    s32 v;

    func_00228430(0);
    func_00228430(0);
    if (eye != 0) {
        func_00227A30(eye);
    }
    D_00470704 = v = *(s32 *)(s + 0xC);
    D_00470708 = 0;
    D_0047070C = 0;
    amModel_SetCurrent(v, 0);
    D_00470238 = 0;
    func_0022C060(1.0f, (s32)m);
    func_00228410();
    if (pos != 0) {
        asm volatile("lqc2 $vf1, 0(%1)\n\tsqc2 $vf1, 0(%0)" : : "r"(*(u8 **)(m + 0x30) + 0x50), "r"(pos));
    }
    func_0022CD00((s32)m);
    func_00228410();
}

void func_002D99A0(void) {
    u8 *s = (u8 *)gOptionWork;

    DrawModel9(s, *(u8 **)(s + 0x268), 0, 0);
}
#if 0
// differs: the asm has two dead blocks after unconditional b (a jal func_00227A30 and an lqc2 from address 0 with r(0)); goto and if(1) else both drop them. The twins 2D9C20, 2D9F80, 2DA310 have the same shape
void func_002D99A0(void) {
    u8 *s1 = (u8 *)gOptionWork;
    u8 *s0 = *(u8 **)(s1 + 0x268);
    func_00228430(0);
    func_00228430(0);
    if (1) {
    } else {
        func_00227A30(s0);
    }
    D_00470704 = *(s32 *)(s1 + 0xC);
    D_00470708 = 0;
    D_0047070C = 0;
    amModel_SetCurrent(D_00470704, 0);
    D_00470238 = 0;
    func_0022C060(1.0f, (s32)s0);
    func_00228410();
    goto L9A28;
    __asm__ volatile ("lqc2 $vf1, 0x0(%0) ; sqc2 $vf1, 0x0(%1)" : : "r"(0), "r"(*(u8 **)(s0 + 0x30) + 0x50) : "memory");
L9A28:
    func_0022CD00((s32)s0);
    func_00228410();
}
#endif
// differs: dead blocks after b (a jal func_00227A30 and an lqc2 from a zero pointer), the 2D99A0 family: not matched


void func_002D9A50(void) {
    u8 *s = (u8 *)gOptionWork;
    u8 *m;

    m = *(u8 **)(s + 0x68);
    DrawModel9(s, m, 0, 0);
    m = *(u8 **)(s + 0x4C);
    DrawModel9((u8 *)gOptionWork, m, 0, 0);
    s = *(u8 **)(s + 0x50);
    DrawModel9((u8 *)gOptionWork, s, 0, 0);
}
void func_002D9C20(void) {
    u8 *s = (u8 *)gOptionWork;

    DrawModel9(s, *(u8 **)(s + 0x14), 0, 0);
}
// differs: dead blocks after b (a jal func_00227A30 and an lqc2 from a zero pointer), the 2D99A0 family: not matched
extern void func_002D7450(void);
extern void func_0022C7D0(void *, s32, f32);
typedef struct Vec4_2D9 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4_2D9;
void func_002D9CD0(void) {
    u8 *s = (u8 *)gOptionWork;
    f32 a;

    if (D_004703F4 != 3) {
        a = 1.0f;
    } else {
        a = 1.2f;
    }
    *(f32 *)(s + 0x390) += a;
    if (!(*(f32 *)(s + 0x390) < 60.0f)) {
        u8 *m = *(u8 **)(s + 0x34);
        DrawModel9((u8 *)gOptionWork, m, 0, 0);
        func_002D7450();
    }
}
// differs: dead blocks after b (a jal func_00227A30 and an lqc2 from a zero pointer), the 2D99A0 family: not matched
void func_002D9DE0(void) {
    u8 *s = (u8 *)gOptionWork;
    Vec4_2D9 v;
    f32 a;

    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(&v));
    v.y = 167.0f * *(f32 *)(s + 0x390) / 25.0f;
    v.x = -52.0f * *(f32 *)(s + 0x390) / 25.0f;
    DrawModel9((u8 *)gOptionWork, *(u8 **)(s + 0x34), &v, 0);
    func_0022C7D0(*(void **)(s + 0x10), 1, 35.0f);
    if (D_004703F4 != 3) {
        a = 1.0f;
    } else {
        a = 1.2f;
    }
    *(f32 *)(s + 0x390) += a;
    if (!(*(f32 *)(s + 0x390) < 25.0f)) {
        *(f32 *)(s + 0x390) = 0.0f;
        *(s32 *)(s + 0x34C) = 0;
        func_0022C7D0(*(void **)(s + 0x10), 1, 300.0f);
        func_0022C7D0(*(void **)(s + 0x264), 1, 0.0f);
    }
}
void func_002D9F80(void) {
    u8 *s = (u8 *)gOptionWork;

    DrawModel9(s, *(u8 **)(s + 0x34), 0, 0);
}
void func_002DA030(void) {
    u8 *s = (u8 *)gOptionWork;
    u8 *m;

    m = *(u8 **)(s + 0x38);
    DrawModel9(s, m, 0, 0);
    m = *(u8 **)(s + 0x58);
    DrawModel9((u8 *)gOptionWork, m, 0, 0);
    m = *(u8 **)(s + 0x5C);
    DrawModel9((u8 *)gOptionWork, m, 0, 0);
    m = *(u8 **)(s + 0x60);
    DrawModel9((u8 *)gOptionWork, m, 0, 0);
    s = *(u8 **)(s + 0x64);
    DrawModel9((u8 *)gOptionWork, s, 0, 0);
}
void func_002DA310(void) {
    u8 *s = (u8 *)gOptionWork;

    DrawModel9(s, *(u8 **)(s + 0x10), 0, 0);
}
INCLUDE_ASM("asm/nonmatchings/unk/unk_2D9510", func_002DA3C0);
INCLUDE_ASM("asm/nonmatchings/unk/unk_2D9510", func_002DAB30);
INCLUDE_ASM("asm/nonmatchings/unk/unk_2D9510", func_002DAE10);
INCLUDE_ASM("asm/nonmatchings/unk/unk_2D9510", func_002DB0E0);
INCLUDE_ASM("asm/nonmatchings/unk/unk_2D9510", func_002DB3B0);
INCLUDE_ASM("asm/nonmatchings/unk/unk_2D9510", func_002DB600);
