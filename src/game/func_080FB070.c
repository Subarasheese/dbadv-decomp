struct Sprite {
    unsigned char pad0[8];
    unsigned int flags;
    unsigned short tile;
    unsigned char pad0E[2];
    short x;
    short y;
    unsigned char pad14[6];
    unsigned char palette;
    unsigned char pad1B[0x15];
};

struct Pose {
    unsigned char pad0;
    unsigned char palette;
    unsigned short tile;
    unsigned char pad4[0x10];
};

struct Actor {
    unsigned char pad0[4];
    unsigned char *pose;
    unsigned char pad8[0x0E];
    unsigned char facing;
    unsigned char pad17[5];
    int x;
    int y;
    unsigned char pad24[0x0C];
    struct Sprite body;
    struct Sprite shadow;
    struct Sprite marker;
};

extern const struct Pose gPoseTable[];
extern void func_0810FD70(struct Sprite *sprite);
extern void func_08110CA0(struct Sprite *sprite);

void func_080FB070(struct Actor *actor)
{
    unsigned char pose = *actor->pose;
    struct Sprite *sprite;

    sprite = &actor->body;
    if (actor->facing & 1)
        sprite->x = (actor->x >> 8) - 40;
    else
        sprite->x = (actor->x >> 8) + 40;
    sprite->tile = gPoseTable[pose].tile;
    sprite->palette = gPoseTable[pose].palette;
    sprite->y = actor->y >> 8;
    func_0810FD70(sprite);
    func_08110CA0(sprite);

    sprite = &actor->shadow;
    if (actor->facing & 1)
        sprite->x = (actor->x >> 8) - 46;
    else
        sprite->x = (actor->x >> 8) + 46;
    sprite->y = (actor->y >> 8) + 10;
    func_08110CA0(sprite);

    if (actor->facing <= 1) {
        sprite = &actor->marker;
        sprite->x = actor->x >> 8;
        sprite->y = actor->y >> 8;
        if (actor->facing <= 1) {
            if (actor->facing != 0)
                sprite->flags |= 0x400;
            else
                sprite->flags &= ~0x400;
        } else
            sprite->flags &= ~0x400;
        func_08110CA0(sprite);
    }
}
