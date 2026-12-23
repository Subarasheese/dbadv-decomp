typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
typedef int s32;

typedef struct Actor Actor;
struct Actor {
    u8 id;
    u8 pad_1[3];
    s16 timer;
    u32 flags;
    u8 pad_c[0x10];
    s32 x;
    s32 y;
    u8 pad_24[0x8];
    s16 vel_x;
    s16 vel_y;
    u8 pad_30[0x30];
    Actor *target;
    u8 pad_64[0x41];
    u8 byte_a5;
    u8 byte_a6;
    u8 pad_a7[0x9];
    s16 short_b0;
    u8 pad_b2[2];
    s16 action_timer;
    u8 pad_b6[9];
    u8 byte_bf;
    u8 pad_c0[0x1c];
    struct {
        u16 pad;
        u16 index;
    } *ptr_dc;
};

extern void func_080A1588(Actor *this);
extern void func_080A1798(Actor *this);
extern void func_080A1A24(Actor *this);
extern void func_080A1A60(Actor *this);

// SYMBOL gVar_020205A0 0x020205A0
extern struct {
    u8 pad[0xA4];
    u16 state;
} gVar_020205A0;
// SYMBOL gTable_08A442B4 0x08A442B4
extern u16 gTable_08A442B4[][3];
// SYMBOL gVar_02028110 0x02028110
extern struct {
    u8 pad[0x14];
    u8 index;
} gVar_02028110;
// SYMBOL gRandSeed 0x03006C50
extern u32 gRandSeed;

void func_080A12E0(Actor *this)
{
    Actor *other;
    s32 x;
    s32 diff;
    u16 selected;
    u32 seed;
    u32 *p_seed;

    other = this->target;
    if (other == 0) {
        return;
    }

    diff = this->x - other->x;

    if ((other->flags & 1) != 0) {
        x = this->x - 0x1800;
        if (x - other->x < 0) {
            this->flags &= ~1u;
        } else {
            this->flags |= 1;
        }
    } else {
        x = this->x + 0x1800;
        if (x - other->x < 0) {
            this->flags &= ~1u;
        } else {
            this->flags |= 1;
        }
    }

    if ((this->flags & 1) != 0) {
        diff = -diff;
    }

    if (diff <= 0x13FF) {
        if ((this->flags & 1) != 0) {
            this->vel_x -= 10;
            if (this->vel_x < -0x120) {
                this->vel_x = -0x120;
            } else if (this->vel_x > 0x120) {
                this->vel_x = 0x120;
            }
        } else {
            this->vel_x += 10;
            if (this->vel_x > 0x120) {
                this->vel_x = 0x120;
            } else if (this->vel_x < -0x120) {
                this->vel_x = -0x120;
            }
        }
    } else if (diff <= 0x23FF) {
        if (this->vel_x < 0) {
            this->vel_x += 0x40;
            if (this->vel_x > 0) {
                this->vel_x = 0;
            }
        } else {
            this->vel_x -= 0x40;
            if (this->vel_x < 0) {
                this->vel_x = 0;
            }
        }
        if (this->x - other->x < 0) {
            this->flags = this->flags & ~1u;
        } else {
            this->flags = this->flags | 1;
        }
    } else {
        if ((this->flags & 1) != 0) {
            this->vel_x += 10;
            if (this->vel_x < -0x120) {
                this->vel_x = -0x120;
            } else if (this->vel_x > 0x120) {
                this->vel_x = 0x120;
            }
        } else {
            this->vel_x -= 10;
            if (this->vel_x > 0x120) {
                this->vel_x = 0x120;
            } else if (this->vel_x < -0x120) {
                this->vel_x = -0x120;
            }
        }
    }

    diff = other->y - this->y;
    if (diff <= 0x5FF) {

        /* Compare the signed 16-bit velocity in the high half of the word. */
        if ((s32)((u32)(this->vel_y -= 10) << 16) < -0x1200000) {
            this->vel_y = -0x120;
        }
    } else if (diff <= 0xFFF) {
        if (this->vel_y < 0) {
            this->vel_y += 0x40;
            if (this->vel_y > 0) {
                this->vel_y = 0;
            }
        } else {
            this->vel_y -= 0x40;
            if (this->vel_y < 0) {
                this->vel_y = 0;
            }
        }
    } else {
        this->vel_y += 10;
        if (this->vel_y > 0x120) {
            this->vel_y = 0x120;
        }
    }

    if (other->short_b0 <= 0) {
        func_080A1A60(this);
        return;
    }

    if (this->timer == 0) {
        if ((u16)(gVar_020205A0.state - 0x3D) <= 0xC) {
            func_080A1798(this);
            return;
        }
        if (other->byte_a5 >= other->byte_bf && other->byte_a5 <= other->byte_bf + 6) {
            func_080A1A24(this);
            return;
        }
    } else {
        this->timer--;
    }

    this->action_timer--;
    if (this->action_timer >= 0) {
        return;
    }

    if (this->id != 1) {
        selected = 0x100;
    } else {
        switch (this->byte_a6) {
        case 0:
            selected = 0x100;
            break;
        case 1:
            selected = 0xD4;
            break;
        case 2:
            selected = 0xC4;
            break;
        default:
            selected = 0xB4;
            break;
        }
    }
    this->action_timer = selected;

    if (other->short_b0 <= ((s16)gTable_08A442B4[other->ptr_dc->index][gVar_02028110.index] >> 1)) {
        this->action_timer = (u16)(selected >> 1);
    }

    p_seed = &gRandSeed;
    seed = *p_seed * 0x00196225 + 0x3C6EF35F;
    *p_seed = seed;
    if (((seed >> 16) & 1) != 0) {
        func_080A1588(this);
    }
}
