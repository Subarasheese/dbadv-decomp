struct AnimEntry {
    unsigned short frame;
    unsigned char length;
    unsigned char pad;
};

struct Owner {
    unsigned char pad[0xA5];
    unsigned char anim;
};

struct Sprite {
    unsigned char pad0[8];
    unsigned int flags;
    unsigned char pad0C[0x54];
    struct Owner *owner;
    unsigned char pad64[0x1C];
    unsigned short frame;
    unsigned char pad82[0x0C];
    unsigned char length;
    unsigned char done;
};

extern const struct AnimEntry gAnimEntries[];

void func_0809573C(struct Sprite *sprite)
{
    struct Owner *owner = sprite->owner;

    if (owner == 0) {
        sprite->flags |= 0x8000;
        sprite->flags |= 0x400;
    } else {
        sprite->frame = gAnimEntries[owner->anim].frame;
        sprite->length = gAnimEntries[owner->anim].length;
        if (sprite->frame == 0 && sprite->length == 0) {
            sprite->flags |= 0x400;
            sprite->done = 0xFF;
            return;
        }
        sprite->flags &= ~0x400;
    }
}
