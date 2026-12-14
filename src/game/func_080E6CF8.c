struct Unit {
    unsigned char pad0[0x12];
    unsigned char mode;
    unsigned char pad13;
    unsigned char kind;
    unsigned char pad15[2];
    unsigned char level;
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
};

int func_080E6CF8(struct Unit *unit)
{
    int result = 0;

    if (unit->mode == 0) {
        if (unit->kind <= 1 || unit->kind == 5
            || ((unit->c == 2 || unit->d == 2) && unit->c != 1 && unit->d != 1))
            result = 1;
    } else if (unit->kind == 2) {
        result = 1;
    } else if (unit->kind == 8) {
        if (unit->b == 2)
            result = 1;
    } else if (unit->kind == 12) {
        if (unit->a > 5 && unit->b == 2)
            result = 1;
    } else if (unit->kind == 15) {
        if (unit->level > 9 && (unit->c == 2 || unit->d == 2))
            result = 1;
    } else if (unit->kind == 4) {
        if (*(unsigned short *)&unit->a == 0x202)
            result = 1;
    } else if (unit->kind != 20) {
        if ((unit->c == 2 || unit->d == 2) && *(unsigned short *)&unit->c != 0x101)
            result = 1;
    }
    return result;
}
