#include "common.h"
extern void func_0012E830(void);
extern void func_0011F4C0(void);
extern void func_0011F220(void);

typedef struct MotHdr {
    char pad[0x10];
    s32 n10;
    void *p14;
    s32 n18;
    void *p1C;
} MotHdr;

extern void *D_00470304;
extern s32 D_00470308;
extern void **D_004702F0;
extern char *D_00470300;
extern char D_003F0800[];
extern void amMotion_Create(void *);
s32 amMotion_MatchName(char *, char *);
extern void func_0013C1E0(void *, f32, f32);
extern void func_0013B0B0(void *);
extern void func_0013B110(s32);
extern s32 func_00127BA0(char *);
extern void func_0012EFF0(void *, void *, u32);
extern void func_00125740(void *, void *, s32);


typedef struct MotObj {
    MotHdr *hdr;
} MotObj;

typedef struct MotSlot {
    s32 id;
    s32 pad4;
    f32 f8;
    f32 fC;
    char *p10;
} MotSlot;

typedef struct MotInst {
    MotHdr *hdr;
    MotHdr *model;
    char pad8[0x400];
    s32 x408;
    char pad40C[4];
    s32 x410;
    s32 x414;
    s32 n418;
    MotSlot slot0;
    char pad430[0xC];
    MotSlot slot1;
    char pad450[0xC];
    void *p45C;
    void *p460;
    char pad464[8];
    MotHdr *anim[16];
    s32 x4AC;
    s16 map[4][256];
} MotInst;

void func_0013CC40(MotInst *, MotSlot *);
typedef struct Bone {
    char pad[0x10];
    f32 pos[4];
    char pad20[0x18];
    struct Bone *child;
    struct Bone *next;
} Bone;
extern void func_0013B060(void *);
void amMotion_WalkTree(Bone *);
extern void func_00142100(void *, void *);








typedef struct Key4 { s16 frame; s16 pad; } Key4;
typedef struct Key8 { s32 frame; s32 pad; } Key8;
typedef struct Key16 { s32 frame; s32 pad[3]; } Key16;
typedef struct Track4 { char pad[8]; s32 n; Key4 key[1]; } Track4;
typedef struct Track8 { char pad[8]; s32 n; Key8 key[1]; } Track8;
typedef struct Track16 { char pad[8]; s32 n; Key16 key[1]; } Track16;








typedef struct MotJoint {
    char pad[0x14];
    f32 f14;
    char pad18[0x28];
} MotJoint;

typedef struct Vec4 {
    f32 x, y, z, w;
} Vec4;

typedef struct MotSeq {
    s32 pad0;
    s32 n4;
    s32 n8;
    s32 nC;
} MotSeq;

typedef struct MotW {
    f32 f0;
    f32 f4;
} MotW;

extern MotSeq *D_004702EC;
extern MotW **D_004702E8;
extern Vec4 D_003F0840;
extern void func_00142280(Vec4 *, Vec4 *, void *, void *);
extern void func_0013CE50(MotInst *, MotSlot *);
extern void func_0013D360(MotInst *, MotSlot *);
extern f32 fabsf(f32);


typedef struct Key8s { s16 frame; s16 pad[3]; } Key8s;
typedef struct Track8s { char pad[8]; s32 n; Key8s key[1]; } Track8s;




extern void func_0013B960(void *);

asm void func_0013B160(void) {
L0013B160:
    vmove.xyzw $vf24, $vf28
    vmove.xyzw $vf25, $vf29
    bnez       $a0, L0013B178
    vmove.xyzw $vf26, $vf30
    jr         $ra
    vmove.xyzw $vf27, $vf31
L0013B178:
    vmove.xyzw $vf27, $vf31
    lqc2       $vf28, 0x0($a0)
    lqc2       $vf29, 0x10($a0)
    lqc2       $vf30, 0x20($a0)
    jr         $ra
    lqc2      $vf31, 0x30($a0)
}
INCLUDE_ASM("asm/nonmatchings/sys/amMotion", func_0013B190);
asm void func_0013B2B0(void) {
L0013B2B0:
    addi       $sp, $sp, -0x40
    sq         $ra, 0x0($sp)
    sq         $s0, 0x10($sp)
    sq         $s1, 0x20($sp)
    sq         $s2, 0x30($sp)
    lw         $s0, 0x0($a0)
    lw         $s1, 0x4($a0)
    lw         $s2, 0x8($a0)
    lui        $at, 0x3f
    lq         $v0, 2048($at)
    lui        $at, 0x3f
    lq         $v1, 2064($at)
    lui        $at, 0x48
    sq         $v0, -8192($at)
    lui        $at, 0x48
    sq         $v1, -8176($at)
    jal func_0011F4C0
    mtc1      $s2, $f12
    lui        $at, 0x48
    swc1       $f0, -8188($at)
    neg.s      $f0, $f0
    lui        $at, 0x48
    swc1       $f0, -8176($at)
    jal func_0011F220
    mtc1      $s2, $f12
    lui        $at, 0x48
    swc1       $f0, -8192($at)
    lui        $at, 0x48
    swc1       $f0, -8172($at)
    lui        $at, 0x48
    lqc2       $vf1, -8192($at)
    vmulax.xyzw ACC, $vf28, $vf1x
    vmaddy.xyzw $vf1, $vf29, $vf1y
    lui        $at, 0x48
    lqc2       $vf3, -8176($at)
    vmulax.xyzw ACC, $vf28, $vf3x
    vmaddy.xyzw $vf29, $vf29, $vf3y
    vmove.xyzw $vf28, $vf1
    lui        $at, 0x3f
    lq         $v0, 2048($at)
    lui        $at, 0x3f
    lq         $v1, 2080($at)
    lui        $at, 0x48
    sq         $v0, -8192($at)
    lui        $at, 0x48
    sq         $v1, -8160($at)
    jal func_0011F4C0
    mtc1      $s1, $f12
    lui        $at, 0x48
    swc1       $f0, -8160($at)
    neg.s      $f0, $f0
    lui        $at, 0x48
    swc1       $f0, -8184($at)
    jal func_0011F220
    mtc1      $s1, $f12
    lui        $at, 0x48
    swc1       $f0, -8192($at)
    lui        $at, 0x48
    swc1       $f0, -8152($at)
    lui        $at, 0x48
    lqc2       $vf1, -8192($at)
    vmulax.xyzw ACC, $vf28, $vf1x
    vmaddz.xyzw $vf1, $vf30, $vf1z
    lui        $at, 0x48
    lqc2       $vf3, -8160($at)
    vmulax.xyzw ACC, $vf28, $vf3x
    vmaddz.xyzw $vf30, $vf30, $vf3z
    vmove.xyzw $vf28, $vf1
    lui        $at, 0x3f
    lq         $v0, 2064($at)
    lui        $at, 0x3f
    lq         $v1, 2080($at)
    lui        $at, 0x48
    sq         $v0, -8176($at)
    lui        $at, 0x48
    sq         $v1, -8160($at)
    jal func_0011F4C0
    mtc1      $s0, $f12
    lui        $at, 0x48
    swc1       $f0, -8168($at)
    neg.s      $f0, $f0
    lui        $at, 0x48
    swc1       $f0, -8156($at)
    jal func_0011F220
    mtc1      $s0, $f12
    lui        $at, 0x48
    swc1       $f0, -8172($at)
    lui        $at, 0x48
    swc1       $f0, -8152($at)
    lui        $at, 0x48
    lqc2       $vf2, -8176($at)
    vmulay.xyzw ACC, $vf29, $vf2y
    vmaddz.xyzw $vf2, $vf30, $vf2z
    lui        $at, 0x48
    lqc2       $vf3, -8160($at)
    vmulay.xyzw ACC, $vf29, $vf3y
    vmaddz.xyzw $vf30, $vf30, $vf3z
    vmove.xyzw $vf29, $vf2
    lq         $s2, 0x30($sp)
    lq         $s1, 0x20($sp)
    lq         $s0, 0x10($sp)
    lq         $ra, 0x0($sp)
    addi       $sp, $sp, 0x40
    jr         $ra
    nop
}
asm void func_0013B460(void) {
L0013B460:
    addi       $sp, $sp, -0x20
    sq         $ra, 0x0($sp)
    swc1       $f12, 0x10($sp)
    lui        $at, 0x3f
    lq         $v0, 2064($at)
    lui        $at, 0x3f
    lq         $v1, 2080($at)
    lui        $at, 0x48
    sq         $v0, -8176($at)
    lui        $at, 0x48
    sq         $v1, -8160($at)
    jal func_0011F4C0
    nop
    lui        $at, 0x48
    swc1       $f0, -8168($at)
    neg.s      $f0, $f0
    lui        $at, 0x48
    swc1       $f0, -8156($at)
    jal func_0011F220
    lwc1      $f12, 0x10($sp)
    lui        $at, 0x48
    swc1       $f0, -8172($at)
    lui        $at, 0x48
    swc1       $f0, -8152($at)
    lui        $at, 0x48
    lqc2       $vf2, -8176($at)
    vmulay.xyzw ACC, $vf29, $vf2y
    vmaddz.xyzw $vf2, $vf30, $vf2z
    lui        $at, 0x48
    lqc2       $vf3, -8160($at)
    vmulay.xyzw ACC, $vf29, $vf3y
    vmaddz.xyzw $vf30, $vf30, $vf3z
    vmove.xyzw $vf29, $vf2
    lq         $ra, 0x0($sp)
    addi       $sp, $sp, 0x20
    jr         $ra
    nop
}
asm void func_0013B500(void) {
L0013B500:
    addu       $t3, $zero, $ra
    lui        $at, 0x3f
    lq         $v1, 2064($at)
    lui        $at, 0x3f
    lq         $a3, 2080($at)
    jal func_0012E830
    nop
    lui        $at, 0x48
    sq         $v1, -8176($at)
    lui        $at, 0x48
    sq         $a3, -8160($at)
    lui        $at, 0x48
    swc1       $f0, -8168($at)
    neg.s      $f0, $f0
    lui        $at, 0x48
    swc1       $f1, -8172($at)
    lui        $at, 0x48
    swc1       $f1, -8152($at)
    lui        $at, 0x48
    swc1       $f0, -8156($at)
    lui        $at, 0x48
    lqc2       $vf2, -8176($at)
    lui        $at, 0x48
    lqc2       $vf3, -8160($at)
    vmulay.xyzw ACC, $vf29, $vf2y
    vmaddz.xyzw $vf2, $vf30, $vf2z
    addu       $ra, $zero, $t3
    vmulay.xyzw ACC, $vf29, $vf3y
    vmaddz.xyzw $vf30, $vf30, $vf3z
    jr         $ra
    vmove.xyzw $vf29, $vf2
}
asm void func_0013B580(void) {
L0013B580:
    addi       $sp, $sp, -0x20
    sq         $ra, 0x0($sp)
    swc1       $f12, 0x10($sp)
    lui        $at, 0x3f
    lq         $v0, 2048($at)
    lui        $at, 0x3f
    lq         $v1, 2080($at)
    lui        $at, 0x48
    sq         $v0, -8192($at)
    lui        $at, 0x48
    sq         $v1, -8160($at)
    jal func_0011F4C0
    nop
    lui        $at, 0x48
    swc1       $f0, -8160($at)
    neg.s      $f0, $f0
    lui        $at, 0x48
    swc1       $f0, -8184($at)
    jal func_0011F220
    lwc1      $f12, 0x10($sp)
    lui        $at, 0x48
    swc1       $f0, -8192($at)
    lui        $at, 0x48
    swc1       $f0, -8152($at)
    lui        $at, 0x48
    lqc2       $vf1, -8192($at)
    vmulax.xyzw ACC, $vf28, $vf1x
    vmaddz.xyzw $vf1, $vf30, $vf1z
    lui        $at, 0x48
    lqc2       $vf3, -8160($at)
    vmulax.xyzw ACC, $vf28, $vf3x
    vmaddz.xyzw $vf30, $vf30, $vf3z
    vmove.xyzw $vf28, $vf1
    lq         $ra, 0x0($sp)
    addi       $sp, $sp, 0x20
    jr         $ra
    nop
}
asm void func_0013B620(void) {
L0013B620:
    addu       $t3, $zero, $ra
    lui        $at, 0x3f
    lq         $v1, 2048($at)
    lui        $at, 0x3f
    lq         $a3, 2080($at)
    lui        $at, 0x3f
    lq         $a3, 2080($at)
    jal func_0012E830
    nop
    lui        $at, 0x48
    sq         $v1, -8192($at)
    lui        $at, 0x48
    sq         $a3, -8160($at)
    lui        $at, 0x48
    swc1       $f0, -8160($at)
    neg.s      $f0, $f0
    lui        $at, 0x48
    swc1       $f1, -8192($at)
    lui        $at, 0x48
    swc1       $f1, -8152($at)
    lui        $at, 0x48
    swc1       $f0, -8184($at)
    lui        $at, 0x48
    lqc2       $vf1, -8192($at)
    lui        $at, 0x48
    lqc2       $vf3, -8160($at)
    vmulax.xyzw ACC, $vf28, $vf1x
    vmaddz.xyzw $vf1, $vf30, $vf1z
    addu       $ra, $zero, $t3
    vmulax.xyzw ACC, $vf28, $vf3x
    vmaddz.xyzw $vf30, $vf30, $vf3z
    jr         $ra
    vmove.xyzw $vf28, $vf1
}
asm void func_0013B6B0(void) {
L0013B6B0:
    addi       $sp, $sp, -0x20
    sq         $ra, 0x0($sp)
    swc1       $f12, 0x10($sp)
    lui        $at, 0x3f
    lq         $v0, 2048($at)
    lui        $at, 0x3f
    lq         $v1, 2064($at)
    lui        $at, 0x48
    sq         $v0, -8192($at)
    lui        $at, 0x48
    sq         $v1, -8176($at)
    jal func_0011F4C0
    nop
    lui        $at, 0x48
    swc1       $f0, -8188($at)
    neg.s      $f0, $f0
    lui        $at, 0x48
    swc1       $f0, -8176($at)
    jal func_0011F220
    lwc1      $f12, 0x10($sp)
    lui        $at, 0x48
    swc1       $f0, -8192($at)
    lui        $at, 0x48
    swc1       $f0, -8172($at)
    lui        $at, 0x48
    lqc2       $vf1, -8192($at)
    vmulax.xyzw ACC, $vf28, $vf1x
    vmaddy.xyzw $vf1, $vf29, $vf1y
    lui        $at, 0x48
    lqc2       $vf3, -8176($at)
    vmulax.xyzw ACC, $vf28, $vf3x
    vmaddy.xyzw $vf29, $vf29, $vf3y
    vmove.xyzw $vf28, $vf1
    lq         $ra, 0x0($sp)
    addi       $sp, $sp, 0x20
    jr         $ra
    nop
}
asm void func_0013B750(void) {
L0013B750:
    addu       $t3, $zero, $ra
    lui        $at, 0x3f
    lq         $v1, 2048($at)
    lui        $at, 0x3f
    lq         $a3, 2064($at)
    jal func_0012E830
    nop
    lui        $at, 0x48
    sq         $v1, -8192($at)
    lui        $at, 0x48
    sq         $a3, -8176($at)
    lui        $at, 0x48
    swc1       $f0, -8188($at)
    neg.s      $f0, $f0
    lui        $at, 0x48
    swc1       $f1, -8192($at)
    lui        $at, 0x48
    swc1       $f1, -8172($at)
    lui        $at, 0x48
    swc1       $f0, -8176($at)
    lui        $at, 0x48
    lqc2       $vf1, -8192($at)
    lui        $at, 0x48
    lqc2       $vf3, -8176($at)
    vmulax.xyzw ACC, $vf28, $vf1x
    vmaddy.xyzw $vf1, $vf29, $vf1y
    addu       $ra, $zero, $t3
    vmulax.xyzw ACC, $vf28, $vf3x
    vmaddy.xyzw $vf29, $vf29, $vf3y
    jr         $ra
    vmove.xyzw $vf28, $vf1
}
asm void func_0013B7D0(void) {
L0013B7D0:
    addu       $t3, $zero, $ra
    lui        $at, 0x3f
    lq         $v1, 2064($at)
    lui        $at, 0x3f
    lq         $a3, 2080($at)
    jal func_0012E830
    nop
    lui        $at, 0x48
    sq         $v1, -8176($at)
    lui        $at, 0x48
    sq         $a3, -8160($at)
    lui        $at, 0x48
    swc1       $f0, -8168($at)
    neg.s      $f0, $f0
    addu       $ra, $zero, $t3
    lui        $at, 0x48
    swc1       $f1, -8172($at)
    lui        $at, 0x48
    swc1       $f1, -8152($at)
    lui        $at, 0x48
    swc1       $f0, -8156($at)
    lui        $at, 0x3f
    lqc2       $vf28, 2048($at)
    lui        $at, 0x48
    lqc2       $vf29, -8176($at)
    lui        $at, 0x48
    lqc2       $vf30, -8160($at)
    lui        $at, 0x3f
    lqc2       $vf31, 2096($at)
    jr         $ra
    nop
}
asm void func_0013B850(void) {
L0013B850:
    addu       $t3, $zero, $ra
    lui        $at, 0x3f
    lq         $v1, 2048($at)
    lui        $at, 0x3f
    lq         $a3, 2080($at)
    jal func_0012E830
    nop
    lui        $at, 0x48
    sq         $v1, -8192($at)
    lui        $at, 0x48
    sq         $a3, -8160($at)
    lui        $at, 0x48
    swc1       $f0, -8160($at)
    neg.s      $f0, $f0
    addu       $ra, $zero, $t3
    lui        $at, 0x48
    swc1       $f1, -8192($at)
    lui        $at, 0x48
    swc1       $f1, -8152($at)
    lui        $at, 0x48
    swc1       $f0, -8184($at)
    lui        $at, 0x48
    lqc2       $vf28, -8192($at)
    lui        $at, 0x3f
    lqc2       $vf29, 2064($at)
    lui        $at, 0x48
    lqc2       $vf30, -8160($at)
    lui        $at, 0x3f
    lqc2       $vf31, 2096($at)
    jr         $ra
    nop
}
asm void func_0013B8D0(void) {
L0013B8D0:
    addi       $sp, $sp, -0x20
    sq         $ra, 0x0($sp)
    swc1       $f12, 0x10($sp)
    lui        $at, 0x3f
    lq         $v0, 2048($at)
    lui        $at, 0x3f
    lq         $v1, 2064($at)
    lui        $at, 0x48
    sq         $v0, -8192($at)
    lui        $at, 0x48
    sq         $v1, -8176($at)
    jal func_0011F4C0
    nop
    lui        $at, 0x48
    swc1       $f0, -8188($at)
    neg.s      $f0, $f0
    lui        $at, 0x48
    swc1       $f0, -8176($at)
    jal func_0011F220
    lwc1      $f12, 0x10($sp)
    lui        $at, 0x48
    swc1       $f0, -8192($at)
    lui        $at, 0x48
    swc1       $f0, -8172($at)
    lui        $at, 0x48
    lqc2       $vf28, -8192($at)
    lui        $at, 0x48
    lqc2       $vf29, -8176($at)
    lui        $at, 0x3f
    lqc2       $vf30, 2080($at)
    lui        $at, 0x3f
    lqc2       $vf31, 2096($at)
    lq         $ra, 0x0($sp)
    addi       $sp, $sp, 0x20
    jr         $ra
    nop
}
asm void func_0013B960(void * a0) {
L0013B960:
    lqc2       $vf1, 0x0($a0)
    lqc2       $vf2, 0x10($a0)
    lqc2       $vf3, 0x20($a0)
    lqc2       $vf4, 0x30($a0)
    vmulax.xyzw ACC, $vf28, $vf1x
    vmadday.xyzw ACC, $vf29, $vf1y
    vmaddaz.xyzw ACC, $vf30, $vf1z
    vmaddw.xyzw $vf5, $vf31, $vf1w
    vmulax.xyzw ACC, $vf28, $vf2x
    vmadday.xyzw ACC, $vf29, $vf2y
    vmaddaz.xyzw ACC, $vf30, $vf2z
    vmaddw.xyzw $vf6, $vf31, $vf2w
    vmulax.xyzw ACC, $vf28, $vf3x
    vmadday.xyzw ACC, $vf29, $vf3y
    vmaddaz.xyzw ACC, $vf30, $vf3z
    vmaddw.xyzw $vf7, $vf31, $vf3w
    vmulax.xyzw ACC, $vf28, $vf4x
    vmadday.xyzw ACC, $vf29, $vf4y
    vmaddaz.xyzw ACC, $vf30, $vf4z
    vmaddw.xyzw $vf31, $vf31, $vf4w
    vmove.xyzw $vf28, $vf5
    vmove.xyzw $vf29, $vf6
    jr         $ra
    vmove.xyzw $vf30, $vf7
}
asm void func_0013B9C0(void) {
L0013B9C0:
    lqc2       $vf1, 0x0($a0)
    lqc2       $vf2, 0x10($a0)
    lqc2       $vf3, 0x20($a0)
    lqc2       $vf4, 0x30($a0)
    vmulax.xyzw ACC, $vf1, $vf28x
    vmadday.xyzw ACC, $vf2, $vf28y
    vmaddaz.xyzw ACC, $vf3, $vf28z
    vmaddw.xyzw $vf5, $vf4, $vf28w
    vmulax.xyzw ACC, $vf1, $vf29x
    vmadday.xyzw ACC, $vf2, $vf29y
    vmaddaz.xyzw ACC, $vf3, $vf29z
    vmaddw.xyzw $vf6, $vf4, $vf29w
    vmulax.xyzw ACC, $vf1, $vf30x
    vmadday.xyzw ACC, $vf2, $vf30y
    vmaddaz.xyzw ACC, $vf3, $vf30z
    vmaddw.xyzw $vf7, $vf4, $vf30w
    vmulax.xyzw ACC, $vf1, $vf31x
    vmadday.xyzw ACC, $vf2, $vf31y
    vmaddaz.xyzw ACC, $vf3, $vf31z
    vmaddw.xyzw $vf31, $vf4, $vf31w
    vmove.xyzw $vf28, $vf5
    vmove.xyzw $vf29, $vf6
    jr         $ra
    vmove.xyzw $vf30, $vf7
}
INCLUDE_ASM("asm/nonmatchings/sys/amMotion", func_0013BA20);
asm void func_0013BAF0(void) {
L0013BAF0:
    addi       $sp, $sp, -0x20
    sq         $ra, 0x0($sp)
    swc1       $f12, 0x10($sp)
    lui        $at, 0x3f
    lq         $v0, 2048($at)
    lui        $at, 0x3f
    lq         $v1, 2064($at)
    lui        $at, 0x48
    sq         $v0, -8192($at)
    lui        $at, 0x48
    sq         $v1, -8176($at)
    jal func_0011F4C0
    nop
    lui        $at, 0x48
    swc1       $f0, -8188($at)
    neg.s      $f0, $f0
    lui        $at, 0x48
    swc1       $f0, -8176($at)
    jal func_0011F220
    lwc1      $f12, 0x10($sp)
    lui        $at, 0x48
    swc1       $f0, -8192($at)
    lui        $at, 0x48
    swc1       $f0, -8172($at)
    lui        $at, 0x48
    lqc2       $vf1, -8192($at)
    lui        $at, 0x48
    lqc2       $vf2, -8176($at)
    lui        $at, 0x3f
    lqc2       $vf3, 2080($at)
    lui        $at, 0x3f
    lqc2       $vf4, 2096($at)
    lq         $ra, 0x0($sp)
    addi       $sp, $sp, 0x20
    vmulax.xyzw ACC, $vf1, $vf28x
    vmadday.xyzw ACC, $vf2, $vf28y
    vmaddaz.xyzw ACC, $vf3, $vf28z
    vmaddw.xyzw $vf5, $vf4, $vf28w
    vmulax.xyzw ACC, $vf1, $vf29x
    vmadday.xyzw ACC, $vf2, $vf29y
    vmaddaz.xyzw ACC, $vf3, $vf29z
    vmaddw.xyzw $vf6, $vf4, $vf29w
    vmulax.xyzw ACC, $vf1, $vf30x
    vmadday.xyzw ACC, $vf2, $vf30y
    vmaddaz.xyzw ACC, $vf3, $vf30z
    vmaddw.xyzw $vf7, $vf4, $vf30w
    vmulax.xyzw ACC, $vf1, $vf31x
    vmadday.xyzw ACC, $vf2, $vf31y
    vmaddaz.xyzw ACC, $vf3, $vf31z
    vmaddw.xyzw $vf31, $vf4, $vf31w
    vmove.xyzw $vf28, $vf5
    vmove.xyzw $vf29, $vf6
    vmove.xyzw $vf30, $vf7
    jr         $ra
    nop
}
asm void func_0013BBD0(void) {
L0013BBD0:
    mfc1       $t2, $f14
    mfc1       $t1, $f13
    mfc1       $t0, $f12
    qmtc2.ni   $t2, $vf3
    qmtc2.ni   $t1, $vf2
    qmtc2.ni   $t0, $vf1
    vaddx.x    $vf31, $vf0, $vf1x
    vaddx.y    $vf31, $vf0, $vf2x
    vaddx.z    $vf31, $vf0, $vf3x
    jr         $ra
    vaddx.w   $vf31, $vf0, $vf0x
}
asm void func_0013BC00(void) {
L0013BC00:
    mfc1       $t0, $f12
    mfc1       $t1, $f13
    mfc1       $t2, $f14
    qmtc2.ni   $t0, $vf1
    qmtc2.ni   $t1, $vf2
    qmtc2.ni   $t2, $vf3
    vmulax.xyzw ACC, $vf28, $vf1x
    vmaddax.xyzw ACC, $vf29, $vf2x
    vmaddax.xyzw ACC, $vf30, $vf3x
    vmaddw.xyzw $vf31, $vf31, $vf0w
    jr         $ra
    nop
}
asm void func_0013BC30(void) {
L0013BC30:
    mfc1       $t0, $f12
    mfc1       $t1, $f13
    mfc1       $t2, $f14
    qmtc2.ni   $t0, $vf1
    qmtc2.ni   $t1, $vf2
    qmtc2.ni   $t2, $vf3
    vaddx.y    $vf1, $vf0, $vf2x
    vaddx.z    $vf1, $vf0, $vf3x
    vmulx.xyz  $vf28, $vf28, $vf1x
    vmuly.xyz  $vf29, $vf29, $vf1y
    vmulz.xyz  $vf30, $vf30, $vf1z
    jr         $ra
    nop
}
s32 amMotion_CalcSize(MotHdr *m, u32 flags) {
    s32 size;
    s32 n;
    size = 0x24B0;
    n = m->n10;
    size += m->n10 * 64;
    size += n * 128 * ((flags & 2) ? 2 : 1);
    size += n * 64 * ((flags & 1) ? 2 : 1);
    if (flags & 4) {
        size += m->n10 * 64;
        size += m->n10 * 64;
    }
    return size;
}
void amMotion_CreateFromObj(MotObj *o) {
    D_00470304 = o;
    amMotion_Create(*(void **)o->hdr->p1C);
}
INCLUDE_ASM("asm/nonmatchings/sys/amMotion", amMotion_Create);
void amMotion_BindAnim(MotInst *o, s32 slot, MotHdr *anim) {
    s16 *map;
    MotHdr *model;
    s32 i;
    s32 found;
    s32 j;

    o->anim[slot] = anim;
    map = o->map[slot];
    model = o->model;
    for (i = 0; i < model->n10; i++) {
        found = 0;
        for (j = 0; j < anim->n18 && !found; j++) {
            found = amMotion_MatchName((char *)model->p1C + i * 32, (char *)anim->p1C + j * 32);
        }
        map[i] = found ? j - 1 : -1;
    }
}
void amMotion_Update(MotInst *o, s32 a1) {
    D_00470308 = a1;
    if (o->slot0.p10) func_0013CC40(o, &o->slot0);
    if (o->slot1.p10) func_0013CC40(o, &o->slot1);
}
INCLUDE_ASM("asm/nonmatchings/sys/amMotion", func_0013C1E0);
void amMotion_Apply(MotInst *o, f32 a, f32 b) {
    if (b != 0.0f) {
        amMotion_Update(o, 0);
        func_0013C1E0(o, a, b);
    }
}
void amMotion_BuildMatrices(MotInst *o) {
    D_004702F0 = (void **)((char *)o + 8);
    D_00470300 = (char *)o->x408;
    func_0013B0B0(D_003F0800);
    amMotion_WalkTree((Bone *)o->model->p14);
    func_0013B110(1);
}
s32 amMotion_FindBone(MotHdr *m, void *node) {
    s32 i;
    if (!m->p1C) return -1;
    for (i = 0; i < m->n10; i++) {
        if (amMotion_MatchName((char *)m->p1C + i * 32, node)) return i;
    }
    return -1;
}
void amMotion_SavePose(MotInst *o) {
    func_0012EFF0(o->p460, o->p45C, (u32)(o->n418 << 7) >> 6);
}
void amMotion_LoadPose(MotInst *o) {
    func_0012EFF0(o->p45C, o->p460, (u32)(o->n418 << 7) >> 6);
}
void amMotion_CopyPose(MotInst *dst, MotInst *src) {
    s32 i;
    s32 found;
    s32 j;
    for (i = 0; i < src->n418; i++) {
        found = 0;
        for (j = 0; j < dst->n418; j++) {
            if (*(s8 *)((char *)src->model->p1C + i * 32) == 'X') continue;
            if (*(s8 *)((char *)dst->model->p1C + j * 32) == 'X') continue;
            found = amMotion_MatchName((char *)src->model->p1C + i * 32, (char *)dst->model->p1C + j * 32);
            if (found > 0) break;
        }
        if (found > 0) {
            func_00125740((char *)dst->p45C + j * 128, (char *)src->p45C + i * 128, 0x80);
        }
    }
}
s32 amMotion_FindKey4(Track4 *t, f32 frame) {
    s32 i;
    s32 step;
    if (frame < 1.0f) return 0;
    i = t->n >> 1;
    step = (t->n + 1) >> 1;
    while (step >= 2) {
        if ((f32)t->key[i].frame <= frame) {
            i += step >> 1;
        } else {
            i -= step >> 1;
        }
        step = (step + 1) >> 1;
    }
    return ((f32)t->key[i].frame <= frame) ? i : i - 1;
}
s32 amMotion_FindKey8(Track8 *t, f32 frame) {
    s32 i;
    s32 step;
    if (frame < 1.0f) return 0;
    i = t->n >> 1;
    step = (t->n + 1) >> 1;
    while (step >= 2) {
        if ((f32)t->key[i].frame <= frame) {
            i += step >> 1;
        } else {
            i -= step >> 1;
        }
        step = (step + 1) >> 1;
    }
    return ((f32)t->key[i].frame <= frame) ? i : i - 1;
}
s32 amMotion_FindKey16(Track16 *t, f32 frame) {
    s32 i;
    s32 step;
    if (frame < 1.0f) return 0;
    i = t->n >> 1;
    step = (t->n + 1) >> 1;
    while (step >= 2) {
        if ((f32)t->key[i].frame <= frame) {
            i += step >> 1;
        } else {
            i -= step >> 1;
        }
        step = (step + 1) >> 1;
    }
    return ((f32)t->key[i].frame <= frame) ? i : i - 1;
}
s32 amMotion_MatchName(char *a, char *b) {
    s32 i;
    s32 j;
    i = func_00127BA0(a) - 1;
    j = func_00127BA0(b) - 1;
    while (i >= 0 && j >= 0) {
        if (a[i] == b[j]) {
            i--;
            j--;
        } else {
            return 0;
        }
        if (a[i] == '_' && j < 0) return 1;
        if (a[j] == '_' && i < 0) return 1;
        if (a[i] == '_' && b[j] == '_') return 1;
    }
    if (i == j) return 1;
    return 0;
}
void func_0013CC40(MotInst *o, MotSlot *s) {
    Vec4 tmp __attribute__((aligned(16)));
    MotW *w;
    f32 f;
    s32 k;
    s32 h;
    char *p;

    if (s->f8 == s->fC) return;
    k = (u16)s->id;
    h = s->id >> 16;
    h = h - 1;
    D_004702EC = (MotSeq *)((char *)o->anim[h]->p14 + k * 16);
    if ((f32)D_004702EC->n8 - 1.0f <= s->f8) {
        func_0013CE50(o, s);
    } else {
        func_0013D360(o, s);
    }
    s->fC = s->f8;
    if (D_00470308) return;
    if (!D_004702E8) return;
    if (o->x4AC < 0) return;
    if (o->x410 < 0) return;
    if (D_004702EC->n4 < 0) return;
    w = (MotW *)((char *)D_004702E8[o->x4AC] + D_004702EC->n4 * 8);
    if (o->x414 & 8) {
        tmp = D_003F0840;
        func_00142280(&tmp, &tmp, (char *)s->p10 + (o->x410 << 6), 0);
        f = 1.0f - ((1.0f - w->f4) * __s_abs(tmp.y));
        p = (char *)s->p10;
        *(f32 *)((o->x410 << 6) + (s32)p + 0x14) *= f;
    } else if (o->x414 & 4) {
        p = (char *)s->p10;
        *(f32 *)((o->x410 << 6) + (s32)p + 0x14) *= w->f4;
    }
}
INCLUDE_ASM("asm/nonmatchings/sys/amMotion", func_0013CE50);
INCLUDE_ASM("asm/nonmatchings/sys/amMotion", func_0013D360);
typedef struct McRig {
    char pad0[4];
    MotHdr *m;
} McRig;

typedef struct McDst {
    char pad0[0x10];
    u8 *p10;
} McDst;

void func_0013D9B0(McRig *a0, McDst *a1) {
    s32 n;
    s32 i;
    u8 *d;
    n = a0->m->n10;
    i = 0;
    while (i < n) {
        d = a1->p10 + i * 64;
        __asm__ volatile ("lqc2 $vf1, 0(%0)\n\tsqc2 $vf1, 0(%1)" : : "r"((u8 *)a0->m->p14 + i * 80), "r"(d));
        __asm__ volatile ("sqc2 $vf0, 0(%0)" : : "r"(d + 0x10));
        __asm__ volatile ("lqc2 $vf1, 0(%0)\n\tsqc2 $vf1, 0(%1)" : : "r"((u8 *)a0->m->p14 + i * 80 + 0x20), "r"(d + 0x20));
        *(s32 *)(d + 0x30) = -1;
        *(s32 *)(d + 0x34) = -1;
        *(s32 *)(d + 0x38) = -1;
        i++;
    }
}
s32 amMotion_FindKeyHint8(Track8s *t, f32 frame, s32 i) {
    s32 mid;
    if (frame < 1.0f) return 0;
    if (i == -1) {
        mid = t->n >> 1;
        i = (t->n + 1) >> 1;
        while (i >= 2) {
            if ((f32)t->key[mid].frame <= frame) {
                mid += i >> 1;
            } else {
                mid -= i >> 1;
            }
            i = (i + 1) >> 1;
        }
        if (!((f32)t->key[mid].frame <= frame)) mid--;
    } else {
        do {
            if ((f32)t->key[i].frame <= frame) {
                if (!((f32)t->key[i + 1].frame <= frame)) return i;
                i++;
            } else {
                i--;
            }
            if (i <= 0) return 0;
        } while (i < t->n - 1);
        mid = t->n - 1;
    }
    return mid;
}
s32 amMotion_FindKeyHint16(Track16 *t, f32 frame, s32 i) {
    s32 mid;
    if (frame < 1.0f) return 0;
    if (i == -1) {
        mid = t->n >> 1;
        i = (t->n + 1) >> 1;
        while (i >= 2) {
            if ((f32)t->key[mid].frame <= frame) {
                mid += i >> 1;
            } else {
                mid -= i >> 1;
            }
            i = (i + 1) >> 1;
        }
        if (!((f32)t->key[mid].frame <= frame)) mid--;
    } else {
        do {
            if ((f32)t->key[i].frame <= frame) {
                if (!((f32)t->key[i + 1].frame <= frame)) return i;
                i++;
            } else {
                i--;
            }
            if (i <= 0) return 0;
        } while (i < t->n - 1);
        mid = t->n - 1;
    }
    return mid;
}
void amMotion_WalkTree(Bone *b) {
    void *m;
    void *pf;
    func_0013B0B0(0);
    while (b) {
        m = (s32 *)*D_004702F0;
        __asm__ volatile ("pref 0, 0(%0)" : : "r"(pf));
        __asm__ volatile (
            "lqc2 $vf1, 0(%0)\n"
            "vmulax.xyzw $ACC, $vf28, $vf1x\n"
            "vmadday.xyzw $ACC, $vf29, $vf1y\n"
            "vmaddaz.xyzw $ACC, $vf30, $vf1z\n"
            "vmaddw.xyzw $vf31, $vf31, $vf0w\n"
            : : "r"(b->pos));
        if (m) {
            func_0013B960(m);
        } else {
            func_00142100(b, 0);
        }
        __asm__ volatile (
            "sqc2 $vf28, 0(%0)\n"
            "sqc2 $vf29, 0x10(%0)\n"
            "sqc2 $vf30, 0x20(%0)\n"
            "sqc2 $vf31, 0x30(%0)\n"
            : : "r"(D_00470300));
        D_004702F0++;
        D_00470300 += 0x40;
        if (b->child) amMotion_WalkTree(b->child);
        b = b->next;
        func_0013B060(0);
    }
    func_0013B110(1);
}
void amMotion_WalkTreeRest(Bone *b) {
    func_0013B0B0(0);
    while (b) {
        __asm__ volatile (
            "lqc2 $vf1, 0(%0)\n"
            "vmulax.xyzw $ACC, $vf28, $vf1x\n"
            "vmadday.xyzw $ACC, $vf29, $vf1y\n"
            "vmaddaz.xyzw $ACC, $vf30, $vf1z\n"
            "vmaddw.xyzw $vf31, $vf31, $vf0w\n"
            : : "r"(b->pos));
        func_00142100(b, 0);
        __asm__ volatile (
            "sqc2 $vf28, 0(%0)\n"
            "sqc2 $vf29, 0x10(%0)\n"
            "sqc2 $vf30, 0x20(%0)\n"
            "sqc2 $vf31, 0x30(%0)\n"
            : : "r"(D_00470300));
        D_00470300 += 0x40;
        if (b->child) amMotion_WalkTreeRest(b->child);
        b = b->next;
        func_0013B060(0);
    }
    func_0013B110(1);
}
