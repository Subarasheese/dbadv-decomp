typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
struct B { u8 p[0x1c]; s32 x; };
struct C { u16 p0; u16 idx; };
struct A { u8 p0[8]; u32 flags; u32 f; u8 p1[0xc]; s32 x; u8 p2[0x90]; s16 h; u8 p3[0x22]; struct B *tgt; u8 p4[4]; struct C *c; };
extern u32 gRng;
extern u8 gB[];
extern u16 gTab[];
extern void func_08083000(struct A *);
extern void func_08083C98(struct A *);
extern void func_080835D4(struct A *);
extern void func_08083A84(struct A *);
void func_08082684(struct A *a)
{
    s32 d, ox, tx;
    s32 A, B, C, D, E, F;
    s8 r;
    gRng = gRng * 0x196225 + 0x3C6EF35F;
    r = (gRng >> 16) & 0xF;
    tx = a->tgt->x;
    ox = a->x;
    d = tx - ox;
    if (d < 0) d = ox - tx;
    B = 5;
    F = 5;
    if (d <= 0x2FFF) {
        A = 0; B = 0; C = 0; E = 3; D = 8;
        if (a->h <= (s16)gTab[gB[0x14] + a->c->idx * 3] >> 1) {
            E = 4; D = 4; F = 8;
        }
        if ((tx < ox && !(a->flags & 1)) || (tx > ox && (a->flags & 1))) {
            A = 0xE; D = 0; F = 0;
        }
    } else if (d <= 0x5FFF) {
        A = 0; B = 6; C = 2; D = 1; F = 4; E = 3;
        if (a->h <= (s16)gTab[gB[0x14] + a->c->idx * 3] >> 1) {
            B = 4; D = 0; F = 5; E = 5;
        }
    } else {
        A = 0; C = 8; E = 2; D = 0; F = 1;
    }
    r -= D;
    if (r < 0) { func_08083000(a); return; }
    r -= F;
    if (r < 0) { a->f |= 0x40000000; func_08083000(a); return; }
    r -= A;
    if (r < 0) { func_08083C98(a); return; }
    r -= C;
    if (r < 0) { func_080835D4(a); return; }
    r -= E;
    if (r < 0) { a->f |= 0x40000000; func_080835D4(a); return; }
    r -= B;
    if (r < 0) func_08083A84(a);
}
