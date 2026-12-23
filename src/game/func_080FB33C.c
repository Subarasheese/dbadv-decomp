typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct UnkArg_080FB33C { u8 unk0; u32 unk4; u32 unk8; u32 unkC; u32 unk10; u32 unk14; u32 *unk18; };
struct Task_080FB33C { u8 pad0[6]; u16 unk6; u8 pad8[10]; u16 unk12; };
struct Obj_080FB33C {
    u32 unk0; u32 unk4; u8 unk8; u8 unk9; u8 unkA; u8 padB; u16 unkC; u16 padE;
    u32 unk10; u32 unk14; u32 unk18; u32 unk1C;
    u8 unk20[0x10]; u8 unk30[0x10]; u8 unk40[0x8]; u8 unk48[0x8];
    u32 *unk50; u32 unk54;
};
struct Global_02029F30 { u8 pad0[8]; u8 unk8; };
extern struct Global_02029F30 gUnk_02029F30;
extern struct Task_080FB33C *func_0810D758(u32, u32, u32, u32, u32);
extern void CpuSet(const void *src, void *dst, u32 mode);
extern void func_080FB414(struct Obj_080FB33C *);
struct Task_080FB33C *func_080FB33C(struct UnkArg_080FB33C arg)
{
    struct Task_080FB33C *task;
    struct Obj_080FB33C *obj = 0;
    u32 a;
    volatile u16 fill0, fill1, fill2, fill3;
    task = func_0810D758(0x080FBCB9, 0x1D8, 0x210, 0, 0x080FBCB5);
    if (task->unk12 & 0x10)
        a = task->unk6 * 4 + 0x02000000;
    else
        a = task->unk6 + 0x03000000;
    obj = (struct Obj_080FB33C *)a;
    obj->unk8 = gUnk_02029F30.unk8 - 2;
    obj->unk0 = arg.unk4;
    obj->unkA = 0;
    obj->unkC = 0;
    obj->unk10 = 0;
    obj->unk14 = 0;
    obj->unk18 = 0;
    obj->unk1C = 0;
    fill0 = 0; CpuSet((const void *)&fill0, obj->unk20, 0x01000008);
    fill1 = 0; CpuSet((const void *)&fill1, obj->unk30, 0x01000008);
    fill2 = 0; CpuSet((const void *)&fill2, obj->unk40, 0x01000004);
    fill3 = 0; CpuSet((const void *)&fill3, obj->unk48, 0x01000004);
    obj->unk9 = arg.unk0;
    obj->unk4 = arg.unk8;
    obj->unk50 = arg.unk18;
    obj->unk54 = *arg.unk18;
    func_080FB414(obj);
    return task;
}
