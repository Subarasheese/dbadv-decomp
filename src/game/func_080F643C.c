typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;

struct Ent {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    u8 pad14[0x1F - 0x14];
    u8 f1F;
    u8 pad20[0x30 - 0x20];
};

struct Obj {
    u8 pad0[4];
    u8 *p4;
    u8 f8;
    u8 pad9[0x30 - 9];
    s32 x[4];
    s32 y[4];
    u8 pad50[0xB8 - 0x50];
    struct Ent ents[4];
};

struct G {
    u8 pad0[8];
    u8 f8;
    u8 pad9[0x24 - 9];
    u8 f24;
};

void func_081184A8(void *, const void *, int);
void func_0810FD70(struct Ent *);
void func_08110CA0(struct Ent *);

void func_080F643C(struct Obj *o)
{
    u8 counts[3];
    u8 off;
    u8 i;
    u8 t;
    struct Ent *e;
    struct G *g;
    u8 *flags;

    func_081184A8(counts, (const void *)0x08A64208, 3);
    g = (struct G *)0x02029F30;
    t = g->f8 - 2;
    off = 0;
    if (t == 4)
        off = 0xFC;
    i = 0;
    if (i < counts[o->f8]) {
        flags = &g->f24;
    loop:
            if (o->f8 <= 1) {
                e = &o->ents[i];
                e->x = (o->x[i] >> 8) + (s8)off;
                e->y = o->y[i] >> 8;
                if (*o->p4 == i)
                    e->f1F = 5;
                else
                    e->f1F = 8;
                func_0810FD70(e);
                func_08110CA0(e);
            } else if (o->f8 == 2) {
                e = &o->ents[i];
                e->x = o->x[i] >> 8;
                e->y = o->y[i] >> 8;
                if (i <= 2) {
                    if (*o->p4 == i)
                        e->f1F = 5;
                    else
                        e->f1F = 8;
                }
                if (i <= 1) {
                    func_0810FD70(e);
                    func_08110CA0(e);
                } else if (i == 2) {
                    if (*flags & 0x10) {
                        func_0810FD70(e);
                        func_08110CA0(e);
                    }
                } else if (i == 3) {
                    u8 v = *o->p4;
                    if (!(*flags & 0x10))
                        v++;
                    if (v == 3)
                        e->f1F = 5;
                    else
                        e->f1F = 8;
                    if (*flags & 0x80) {
                        func_0810FD70(e);
                        func_08110CA0(e);
                    }
                }
            }
            i++;
        if (i < counts[o->f8])
            goto loop;
    }
}
