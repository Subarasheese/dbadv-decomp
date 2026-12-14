struct Game {
    unsigned char pad0[5];
    unsigned char lives;
    unsigned char pad6[0x4E];
    short state;
};

extern struct Game gGame;
extern void func_080A81B4(void (*callback)(void));
extern void func_080FE718(void);

void func_080FED08(void)
{
    unsigned char limit;

    switch (gGame.state) {
    case 12:
    case 13:
    case 17:
    case 18:
        gGame.state++;
        func_080A81B4(func_080FED08);
        break;
    case 14:
    case 15:
    case 19:
        if (gGame.state == 14)
            limit = 6;
        else if (gGame.state == 19)
            limit = 13;
        else if (gGame.state == 15)
            limit = 9;
        if (gGame.lives < limit)
            func_080FE718();
        break;
    }
}
