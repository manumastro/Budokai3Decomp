#include "common.h"

INCLUDE_ASM("asm/nonmatchings/unk/unk_2CC840", func_002CC840);
INCLUDE_ASM("asm/nonmatchings/unk/unk_2CC840", func_002CCB70);
extern void *gBattle;
extern s32 Input_IsHeld(s32);
extern u8 *func_0021C660(s32);
extern void func_0022C560(s32);

void func_002CCFD0(u8 *arg0)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  u8 *temp_s2;
  s32 var_s1;
  s32 new_var;
  u8 *var_s0;
  if ((*((s8 *) (((u8 *) gBattle) + 0x8975))) == 1)
  {
    goto block_3;
  }
  if (Input_IsHeld(0x80000000) != 0)
  {
    goto block_4;
  }
  block_3:
  return;

  block_4:
  if (Input_IsHeld(1) == 0)
  {
    goto block_13;
  }

  temp_s2 = arg0 + 0x30;
  new_var = *((s32 *) (((u8 *) (*((u8 **) (((u8 *) arg0) + 0x30)))) + 0xC));
  func_0021C660(new_var);
  var_s1 = 0;
  var_s0 = temp_s2;
  loop_6:
  temp_a0 = *((s32 *) (((u8 *) var_s0) + 4));

  if (temp_a0 == 0)
  {
    goto block_8;
  }
  func_0022C560(temp_a0);
  block_8:
  var_s1 += 1;

  var_s0 += 4;
  if (var_s1 < 3)
  {
    goto loop_6;
  }
  temp_a0_2 = *((s32 *) (((u8 *) temp_s2) + 0x10));
  if (temp_a0_2 == 0)
  {
    goto block_11;
  }
  func_0022C560(temp_a0_2);
  block_11:
  temp_a0_3 = *((s32 *) (((u8 *) temp_s2) + 0x14));

  if (temp_a0_3 == 0)
  {
    goto block_13;
  }
  func_0022C560(temp_a0_3);
  block_13:
  return;

}
extern s32 func_0022D0E0(s32, s32);
extern s32 D_005C2050[4];
extern void amTask_Kill(void *);

void func_002CD0C0(u8 *arg0)
{
    s32 temp_a0_3;
    s32 temp_a0;
    s32 temp_a0_2;
    u8 *temp_a0_4;
    u8 *temp_s3;
    u8 *var_s2;
    s32 var_s1;
    u8 *var_s0;
    u8 *temp_v0;
    temp_s3 = ((arg0 + 0x30));
    temp_v0 = *(((u8 **)((((((u8 *)arg0)) + 0x30)))));
    var_s2 = NULL;
    if (((temp_v0 != NULL)))
    {
        var_s2 = ((temp_v0 + 0x30));
    }
    func_0021C660(*(((s32 *)((((((u8 *)0xC)) + (((s32)(((u8 *)temp_s3))))))))));
    var_s1 = 0;
    if (((var_s2 != NULL)))
    {
        var_s0 = var_s2;
        do
        {
            temp_a0 = *(((s32 *)((((((u8 *)4)) + (((s32)(((u8 *)var_s0)))))))));
            if (((temp_a0 != 0)))
            {
                func_0022D0E0(temp_a0, 1);
                *(((s32 *)((((((u8 *)var_s0)) + 4))))) = 0;
            }
            var_s1 += 1;
            var_s0 += 4;
        }
        while (((var_s1 < 3)));
        temp_a0_2 = *(((s32 *)((((((u8 *)var_s2)) + 0x10)))));
        if (((temp_a0_2 != 0)))
        {
            func_0022D0E0(temp_a0_2, 1);
            *(((s32 *)((((((u8 *)0x10)) + (((s32)(((u8 *)var_s2))))))))) = 0;
        }
        temp_a0_3 = *(((s32 *)((((((u8 *)var_s2)) + 0x14)))));
        if (((temp_a0_3 != 0)))
        {
            func_0022D0E0(temp_a0_3, 1);
            *(((s32 *)((((((u8 *)0x14)) + (((s32)(((u8 *)var_s2))))))))) = 0;
        }
    }
    temp_a0_4 = *(((u8 **)((((((u8 *)arg0)) + 0x30)))));
    if (((temp_a0_4 != NULL)))
    {
        amTask_Kill(temp_a0_4);
    }
    *(((u8 **)((((((u8 *)arg0)) + 0x30))))) = NULL;
    *(((*(((s32 *)((((((u8 *)temp_s3)) + 0xC))))) + &D_005C2050[0]))) = 0;
}
extern s32 func_0021C360(s32);
extern s32 *BtlSys_GetSlot(s32);
extern f32 D_00470710;
extern s32 D_00470920;
extern u8 *gBtlSys;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_00470238;
extern void amModel_SetCurrent(s32, s32);
extern void func_0022C060(s32, f32);
void func_002CC840(u8 *, u8 *, s32);
void func_002CCB70(u8 *, u8 *, s32, s32);
void func_002CD2D0(u8 *t);

/* The three states of this effect's task (counted in frames at w+8): the last one ends the task at 30. */
void func_002CD1B0(u8 *t) {
    u8 *w;
    u8 *obj;
    u8 *chr;
    s32 n;

    if ((gBattle != NULL ? *(s32 *)((u8 *)gBattle + 0x88EC) : 0) != 0) {
        return;
    }
    w = t + 0x30;
    obj = *(u8 **)(t + 0x30) + 0x30;
    chr = func_0021C660(*(s32 *)(w + 0xC));
    n = func_0021C360(*(s32 *)(w + 0xC));
    *(f32 *)(w + 8) += D_00470710;
    if (*(s32 *)BtlSys_GetSlot(*(s32 *)(w + 0xC)) & 0x80) {
        if (D_00470920 == 0) {
            func_002CCB70(obj, chr, n, 1);
            D_00470920 = 1;
        }
    } else {
        D_00470920 = 0;
    }
    func_002CC840(obj, chr, 1);
    if (!(*(f32 *)(w + 8) < 30.0f)) {
        amTask_Kill(t);
    }
}

void func_002CD2D0(u8 *t) {
    u8 *sys = gBtlSys;
    u8 *w;
    u8 *obj;
    u8 *chr;
    s32 n;
    s32 flags;

    if ((gBattle != NULL ? *(s32 *)((u8 *)gBattle + 0x88EC) : 0) != 0) {
        return;
    }
    w = t + 0x30;
    obj = *(u8 **)(t + 0x30) + 0x30;
    chr = func_0021C660(*(s32 *)(w + 0xC));
    n = func_0021C360(*(s32 *)(w + 0xC));
    *(f32 *)(w + 8) += D_00470710;
    if (*(s32 *)BtlSys_GetSlot(*(s32 *)(w + 0xC)) & 0x80) {
        if (D_00470920 == 0) {
            func_002CCB70(obj, chr, n, 2);
            D_00470920 = 1;
        }
    } else {
        D_00470920 = 0;
    }
    func_002CC840(obj, chr, 2);
    {
        s32 v;
        s32 m;
        D_00470704 = v = *(s32 *)(sys + 0xE84);
        D_0047070C = m = 0x4010000;
        D_00470708 = 0;
        amModel_SetCurrent(v, m);
        D_00470238 = 0;
    }
    func_0022C060(*(s32 *)(obj + 0x14), 1.0f);
    flags = *(s32 *)(chr + 0xCC);
    if (flags & 0x20040000) {
        if (*(f32 *)(w + 8) < *(f32 *)(w + 4) || (flags & 0x20000000)) {
            return;
        }
    } else if (!(*(f32 *)(chr + 0xE4) <= 0.0f)) {
        return;
    }
    *(f32 *)(w + 8) = 0.0f;
    func_002CCB70(obj, chr, n, 1);
    *(void **)(t + 0x1C) = (func_002CD1B0 == NULL) ? NULL : (void *)func_002CD1B0;
}

void func_002CD480(u8 *t) {
    u8 *sys = gBtlSys;
    u8 *w;
    u8 *obj;
    u8 *chr;
    s32 n;

    if ((gBattle != NULL ? *(s32 *)((u8 *)gBattle + 0x88EC) : 0) != 0) {
        return;
    }
    w = t + 0x30;
    obj = *(u8 **)(t + 0x30) + 0x30;
    chr = func_0021C660(*(s32 *)(w + 0xC));
    n = func_0021C360(*(s32 *)(w + 0xC));
    *(f32 *)(w + 8) += D_00470710;
    if (*(s32 *)BtlSys_GetSlot(*(s32 *)(w + 0xC)) & 0x80) {
        if (D_00470920 == 0) {
            func_002CCB70(obj, chr, n, 0);
            D_00470920 = 1;
        }
    } else {
        D_00470920 = 0;
    }
    func_002CC840(obj, chr, 0);
    {
        s32 v;
        s32 m;
        D_00470704 = v = *(s32 *)(sys + 0xE84);
        D_0047070C = m = 0x4010000;
        D_00470708 = 0;
        amModel_SetCurrent(v, m);
        D_00470238 = 0;
    }
    func_0022C060(*(s32 *)(obj + 0x14), 1.0f);
    if (!(*(f32 *)(w + 8) < 30.0f)) {
        func_002CCB70(obj, chr, n, 2);
        *(void **)(t + 0x1C) = (func_002CD2D0 == NULL) ? NULL : (void *)func_002CD2D0;
    }
}
