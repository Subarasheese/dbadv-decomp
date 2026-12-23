// SYMBOL gUnk_08A46150 0x08A46150

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef short s16;

struct Owner {
    u8 type;
    u8 pad1[0x1C - 1];
    int x;
    u8 pad20[0xA6 - 0x20];
    u8 level;
    u8 padA7[0xD4 - 0xA7];
    struct Owner *target;
};

struct Part {
    u8 pad0[0x1E];
    u8 state;
    u8 pad1F[0x11];
};

struct Actor {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x60 - 0x10];
    struct Owner *owner;
    u8 pad64[0x190 - 0x64];
    struct Part parts[3];
    u8 pad220[4];
    u32 u224[3];
    u8 pad230[4];
    u16 h234;
    s16 timers[3];
    u8 b23c[3];
    u8 b23f[3];
};

extern const u8 gUnk_08A46150[][12];
extern void func_080640F4(struct Owner *, int, int, int, int, int, int, int);

static inline int get_level_val(struct Owner *owner, int v0, int v1, int v2, int v3)
{
    if (owner->type != 1)
        return v0;
    switch (owner->level) {
    case 0:
        return v0;
    case 1:
        return v1;
    case 2:
        return v2;
    default:
        return v3;
    }
}

void func_080868CC(struct Actor *actor, u8 idx)
{
    struct Actor *p = actor;
    struct Owner *owner = actor->owner;

    if (idx == 2 && !(actor->flags & 0x40000000)) {
        actor->h234 = 0;
        {
            s16 *t = &actor->timers[2];
            s16 val = get_level_val(owner, 0x40, 0x10, 0x10, 0x10);
            u8 z = 0;
            *t = val;
            p->b23f[idx] = z;
            p->b23c[idx] = z;
        }
        if (idx == 2)
            actor->flags |= 0x40000000;
        p->parts[idx].state = gUnk_08A46150[idx][0];
    }

    switch (p->parts[idx].state) {
    case 0x1C:
        if (p->u224[idx] & 2) {
            p->parts[idx].state = gUnk_08A46150[idx][1];
        }
        break;
    case 0x1D:
        if (p->u224[idx] & 2) {
            p->timers[idx]--;
            if (p->timers[idx] < 0) {
                s16 vx, vy, ax, ay;

                vx = get_level_val(owner, 0x40, 0x80, 0xC0, 0x100);
                vy = 0;
                ax = get_level_val(owner, 0x10, 0x1C, 0x16, 0x18);
                ay = 0;

                if (((owner->target->x - owner->x >= 0) ? (owner->target->x - owner->x) : (owner->x - owner->target->x)) <= 0x3BFF) {
                    vy = (vx * 0xB5) >> 8;
                    vx = vy;
                    ay = (ax * 0xB5) >> 8;
                    ax = ay;
                }

                p->parts[idx].state = gUnk_08A46150[idx][2];
                if (idx == 2) {
                    func_080640F4(owner, 8, 0x1C, vx, vy, ax, ay, 100);
                }
            }
        }
        break;
    case 0x1E:
        if (p->u224[idx] & 2) {
            p->parts[idx].state = 0;
            if (idx == 2) {
                actor->flags &= ~0x40000000;
            }
        }
        break;
    }
}
