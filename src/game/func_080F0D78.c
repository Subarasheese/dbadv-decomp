struct Actor {
    unsigned char pad0[4];
    unsigned int *timer;
    unsigned char pad8[9];
    unsigned char stage;
    unsigned char pad12;
    unsigned char count;
    unsigned char pad14;
    unsigned char steps;
    unsigned char ticks;
    unsigned char pad17[0x30];
    unsigned char flag;
    unsigned char pad48[0x28];
    unsigned char sub[1];
};

struct GameState {
    unsigned char pad[0x16];
    unsigned char paused;
};

extern const unsigned char gStageLimits[];
extern struct GameState gGameState;
extern int func_080F13DC(void *sub);

void func_080F0D78(struct Actor *actor)
{
    if (func_080F13DC(actor->sub) == 1) {
        if (actor->count == 0)
            *actor->timer = 100;
        actor->count++;
        if (actor->count <= gStageLimits[actor->stage]) {
            actor->flag = 0xFF;
            actor->steps++;
            actor->ticks = 0;
        }
        if (actor->count > gStageLimits[actor->stage] && gGameState.paused == 0)
            *actor->timer = 3000;
    }
}
