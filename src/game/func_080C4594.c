struct MapLayers {
    unsigned short sky[16];
    unsigned short ground[16];
    unsigned short walls[16];
    unsigned short roof[16];
    unsigned short l4[16];
    unsigned short l5[16];
    unsigned short l6[16];
};

struct Room {
    unsigned char pad[4];
    int width;
};

extern struct MapLayers *gMapLayers;

#define SetCell(row, x, v) if ((x) >= 0 && ((x) >> 1) <= 15) (row)[(x) >> 1] |= (v) << (((x) & 1) * 8)

void func_080C4594(struct Room *room)
{
    struct MapLayers *layers = gMapLayers;
    unsigned short *ground = layers->ground;
    unsigned short *walls = layers->walls;
    unsigned short *roof = layers->roof;
    unsigned short *l4 = layers->l4;
    unsigned short *l5 = layers->l5;
    unsigned short *l6 = layers->l6;
    int x, i;

    ground[0] |= 1;
    walls[0] |= 8;
    roof[0] |= 13;
    l4[0] |= 18;
    l5[0] |= 23;
    l6[0] |= 27;
    x = 1;
    ground[x >> 1] |= 2 << ((x & 1) * 8);
    walls[x >> 1] |= 9 << ((x & 1) * 8);
    roof[x >> 1] |= 10 << ((x & 1) * 8);
    l4[x >> 1] |= 10 << ((x & 1) * 8);
    l5[x >> 1] |= 24 << ((x & 1) * 8);
    l6[x >> 1] |= 28 << ((x & 1) * 8);
    x++;
    ground[x >> 1] |= 3 << ((x & 1) * 8);
    walls[x >> 1] |= 10 << ((x & 1) * 8);
    roof[x >> 1] |= 10 << ((x & 1) * 8);
    l4[x >> 1] |= 10 << ((x & 1) * 8);
    l5[x >> 1] |= 10 << ((x & 1) * 8);
    l6[x >> 1] |= 29 << ((x & 1) * 8);
    x++;
    ground[x >> 1] |= 4 << ((x & 1) * 8);
    walls[x >> 1] |= 10 << ((x & 1) * 8);
    roof[x >> 1] |= 10 << ((x & 1) * 8);
    l4[x >> 1] |= 10 << ((x & 1) * 8);
    l5[x >> 1] |= 10 << ((x & 1) * 8);
    l6[x >> 1] |= 30 << ((x & 1) * 8);
    x++;
    ground[x >> 1] |= 5 << ((x & 1) * 8);
    walls[x >> 1] |= 11 << ((x & 1) * 8);
    roof[x >> 1] |= 10 << ((x & 1) * 8);
    l4[x >> 1] |= 10 << ((x & 1) * 8);
    l5[x >> 1] |= 25 << ((x & 1) * 8);
    l6[x >> 1] |= 31 << ((x & 1) * 8);
    x++;
    ground[x >> 1] |= 6 << ((x & 1) * 8);
    walls[x >> 1] |= 12 << ((x & 1) * 8);
    roof[x >> 1] |= 14 << ((x & 1) * 8);
    l4[x >> 1] |= 19 << ((x & 1) * 8);
    l5[x >> 1] |= 26 << ((x & 1) * 8);
    l6[x >> 1] |= 32 << ((x & 1) * 8);
    x++;
    for (i = 0; i < room->width; i++) {
        SetCell(ground, x, 7);
        SetCell(walls, x, 7);
        SetCell(roof, x, 15);
        SetCell(l4, x, 20);
        SetCell(l5, x, 7);
        SetCell(l6, x, 7);
        x++;
    }
    SetCell(ground, x, 7);
    SetCell(walls, x, 7);
    SetCell(roof, x, 16);
    SetCell(l4, x, 21);
    SetCell(l5, x, 7);
    SetCell(l6, x, 7);
    x++;
    SetCell(ground, x, 7);
    SetCell(walls, x, 7);
    SetCell(roof, x, 17);
    SetCell(l4, x, 22);
    SetCell(l5, x, 7);
    SetCell(l6, x, 7);
}
