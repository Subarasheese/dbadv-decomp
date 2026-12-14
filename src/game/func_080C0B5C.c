struct MapLayers {
    unsigned short sky[16];
    unsigned short ground[16];
    unsigned short walls[16];
    unsigned short roof[16];
    unsigned short l4[16];
    unsigned short l5[16];
};

struct Room {
    unsigned char pad[4];
    int width;
};

extern struct MapLayers *gMapLayers;

#define SetCell(row, x, v) if ((x) >= 0 && ((x) >> 1) <= 15) (row)[(x) >> 1] |= (v) << (((x) & 1) * 8)

void func_080C0B5C(struct Room *room)
{
    struct MapLayers *layers = gMapLayers;
    unsigned short *sky = layers->sky;
    unsigned short *ground = layers->ground;
    unsigned short *walls = layers->walls;
    unsigned short *roof = layers->roof;
    unsigned short *l4 = layers->l4;
    int x, i;

    sky[0] |= 1;
    ground[0] |= 8;
    walls[0] |= 17;
    roof[0] |= 21;
    l4[0] |= 30;
    x = 1;
    sky[x >> 1] |= 2 << ((x & 1) * 8);
    ground[x >> 1] |= 9 << ((x & 1) * 8);
    walls[x >> 1] |= 18 << ((x & 1) * 8);
    roof[x >> 1] |= 22 << ((x & 1) * 8);
    l4[x >> 1] |= 31 << ((x & 1) * 8);
    x++;
    sky[x >> 1] |= 3 << ((x & 1) * 8);
    ground[x >> 1] |= 10 << ((x & 1) * 8);
    walls[x >> 1] |= 19 << ((x & 1) * 8);
    roof[x >> 1] |= 23 << ((x & 1) * 8);
    l4[x >> 1] |= 32 << ((x & 1) * 8);
    x++;
    sky[x >> 1] |= 4 << ((x & 1) * 8);
    ground[x >> 1] |= 11 << ((x & 1) * 8);
    walls[x >> 1] |= 19 << ((x & 1) * 8);
    roof[x >> 1] |= 24 << ((x & 1) * 8);
    l4[x >> 1] |= 33 << ((x & 1) * 8);
    x++;
    for (i = 0; i < room->width; i++) {
        SetCell(sky, x, 1);
        SetCell(ground, x, 12);
        SetCell(walls, x, 19);
        SetCell(roof, x, 25);
        SetCell(l4, x, 1);
        x++;
    }
    SetCell(sky, x, 5);
    SetCell(ground, x, 13);
    SetCell(walls, x, 19);
    SetCell(roof, x, 26);
    SetCell(l4, x, 34);
    x++;
    SetCell(sky, x, 6);
    SetCell(ground, x, 14);
    SetCell(walls, x, 19);
    SetCell(roof, x, 27);
    SetCell(l4, x, 35);
    x++;
    SetCell(sky, x, 7);
    SetCell(ground, x, 15);
    SetCell(walls, x, 19);
    SetCell(roof, x, 28);
    SetCell(l4, x, 36);
    x++;
    SetCell(sky, x, 1);
    SetCell(ground, x, 16);
    SetCell(walls, x, 20);
    SetCell(roof, x, 29);
    SetCell(l4, x, 1);
}
