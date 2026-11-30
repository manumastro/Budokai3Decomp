#include "common.h"

extern u8 *gTourMap;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_00470238;
extern f32 gFrameDelta;
extern s8 D_005D0082[];
extern u8 D_00458A90[];
extern void amModel_SetCurrent(s32, s32);
extern void func_00133780(s32, s32);
extern void func_00228430(s32);
extern void func_002284D0(s32);
extern void func_00227A30(void *);
extern void func_0022C430(s32, f32);
extern void func_00228410(void);
extern void func_002FF610(void);
extern void func_002FEED0(s32);
extern void func_002FDF70(s32);
extern void func_002FE1B0(s32);
extern void func_002FE7A0(u8 *);

typedef struct TourVec {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) TourVec;

/* Draws the tournament map: the two animated layers, the bracket lines, then each match plate in use. */
void func_00301530(void) {
    TourVec pos;
    u8 *mdl;
    u8 *p;
    s32 i;

    mdl = *(u8 **)(gTourMap + 0x30);
    {
        s32 v = *(s32 *)(gTourMap + 0x24);
        u8 *cam = *(u8 **)(gTourMap + 0x44);
        pos.x = *(f32 *)(cam + 0x30);
        pos.y = *(f32 *)(cam + 0x34);
        *(s32 *)&pos.z = 0;
        __asm__ volatile("lqc2 $vf1, 0(%0) ; vsub.xyz $vf1, $vf0, $vf1 ; sqc2 $vf1, 0(%0)" : : "r"(&pos) : "memory");
        D_00470704 = v;
        D_0047070C = 0x11405000;
        D_00470708 = 0;
        amModel_SetCurrent(v, 0x11405000);
        D_00470238 = 0;
    }
    func_00133780(0, 1);
    func_00228430(0);
    func_002284D0(0);
    func_00227A30(D_00458A90);
    p = gTourMap + 0x7C;
    func_0022C430(*(s32 *)(*(u8 **)(mdl + 0x1C) + *(s32 *)p * 4), (f32)*(s32 *)(p + 8) * gFrameDelta);
    *(s32 *)(p + 8) += 1;
    func_002FF610();
    p = gTourMap + 0xDC;
    func_0022C430(*(s32 *)(*(u8 **)(mdl + 0x1C) + *(s32 *)p * 4), (f32)*(s32 *)(p + 8) * gFrameDelta);
    *(s32 *)(p + 8) += 1;
    func_002FEED0(D_005D0082[0]);
    func_002FDF70(0);
    func_002FE1B0(0);
    func_00228410();
    func_00228430(0);
    func_00227A30(&pos);
    for (i = 0; i < (1 << D_005D0082[0]); i++) {
        u8 *e = gTourMap + i * 0x14 + 0x2EC;
        if (*(u8 *)(e + 6) != 0) {
            func_002FE7A0(e);
        }
    }
    func_00228410();
    func_00133780(0, 0);
}
extern u8 *gTourMap;
extern void func_0029DD30(s32, f32);
extern s32 func_0029E7F0(s32);
extern void func_0029E610(s32);
extern void func_0029E120(s32, s32, s32, f32, f32);
extern void Scene_FadeTo(s32, s32);
void *memcpy(void *, const void *, u32);
extern u8 D_005CFE00[];
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern s8 D_005CA030[];
extern s16 D_0046B560[];
extern f32 D_004E0614[];
extern void SoundRpc_SetVolume(s32, s32, f32);
extern void SoundRpc_Send3(s32, s32, s32, s32);
void func_00300F70(u8 *t);

/* The tournament map waits for a confirm (pad of the player(s) of the mode at +0x60), then saves the bracket and
   fades out. */
void func_00301700(u8 *t) {
    s32 i;
    s32 pad;
    s32 *cnt;

    for (i = 0; i < 2; i++) {
        func_0029DD30(*(s32 *)(gTourMap + i * 4 + 0x74), 1.0f);
    }
    *(s32 *)(gTourMap + 0x174) += 1;
    pad = 0;
    switch (*(s32 *)(gTourMap + 0x60)) {
    case 1:
        pad = D_00492FCE[0];
        break;
    case 2:
        pad = D_00493086[0];
        break;
    case 3:
        pad = D_00492FCE[0] | D_00493086[0];
        break;
    }
    cnt = (s32 *)(t + 0x30);
    if (*cnt == 0 && (pad & 0x4008)) {
        memcpy(D_005CFE00, gTourMap + 0x2EC, 0x280);
        Scene_FadeTo(-1, 0);
        *cnt += 1;
    }
}

/* Once both name plates have finished, show the two fighters' names and go on to the confirm state. */
void func_00301820(u8 *t) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (func_0029E7F0(*(s32 *)(gTourMap + i * 4 + 0x74)) == 0) {
            return;
        }
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            func_0029E610(*(s32 *)(gTourMap + j * 4 + 0x74));
            func_0029E120(*(s32 *)(gTourMap + j * 4 + 0x74),
                          D_0046B560[*(s16 *)(gTourMap + D_005CA030[0x6050 + j] * 0x14 + 0x2F4)], 1, 1.0f, 0.0f);
            func_0029DD30(*(s32 *)(gTourMap + j * 4 + 0x74), 1.0f);
        }
    }
    {
        u8 *m = *(u8 **)(gTourMap + 0x40);
        *(void **)(m + 0x1C) = (func_00300F70 == NULL) ? NULL : (void *)func_00300F70;
    }
    *(void **)(t + 0x1C) = (func_00301700 == NULL) ? NULL : (void *)func_00301700;
    SoundRpc_SetVolume(1, 0, D_004E0614[0]);
    if (!(D_004E0614[0] <= 0.0f)) {
        SoundRpc_Send3(1, 0, 5, 0);
    }
}
INCLUDE_ASM("asm/nonmatchings/unk/unk_301530", func_003019A0);
INCLUDE_ASM("asm/nonmatchings/unk/unk_301530", func_00302450);
INCLUDE_ASM("asm/nonmatchings/unk/unk_301530", func_00303A30);
