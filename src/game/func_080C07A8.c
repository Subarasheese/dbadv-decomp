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

void func_080C07A8(struct Room *room)
{
    struct MapLayers *layers = gMapLayers;
    unsigned short *sky = layers->sky;
    unsigned short *ground = layers->ground;
    unsigned short *walls = layers->walls;
    unsigned short *roof = layers->roof;
    unsigned short *l4 = layers->l4;
    int x, i;

    sky[0] |= 1;
    ground[0] |= 9;
    walls[0] |= 18;
    roof[0] |= 21;
    l4[0] |= 28;
    x = 1;
    sky[x >> 1] |= 2 << ((x & 1) * 8);
    ground[x >> 1] |= 10 << ((x & 1) * 8);
    walls[x >> 1] |= 19 << ((x & 1) * 8);
    roof[x >> 1] |= 22 << ((x & 1) * 8);
    l4[x >> 1] |= 29 << ((x & 1) * 8);
    x++;
    sky[x >> 1] |= 3 << ((x & 1) * 8);
    ground[x >> 1] |= 11 << ((x & 1) * 8);
    walls[x >> 1] |= 15 << ((x & 1) * 8);
    roof[x >> 1] |= 15 << ((x & 1) * 8);
    l4[x >> 1] |= 30 << ((x & 1) * 8);
    x++;
    sky[x >> 1] |= 4 << ((x & 1) * 8);
    ground[x >> 1] |= 12 << ((x & 1) * 8);
    walls[x >> 1] |= 15 << ((x & 1) * 8);
    roof[x >> 1] |= 23 << ((x & 1) * 8);
    l4[x >> 1] |= 31 << ((x & 1) * 8);
    x++;
    for (i = 0; i < room->width; i++) {
        SetCell(sky, x, 5);
        SetCell(ground, x, 13);
        SetCell(walls, x, 15);
        SetCell(roof, x, 24);
        SetCell(l4, x, 5);
        x++;
    }
    SetCell(sky, x, 6);
    SetCell(ground, x, 14);
    SetCell(walls, x, 15);
    SetCell(roof, x, 25);
    SetCell(l4, x, 32);
    x++;
    SetCell(sky, x, 7);
    SetCell(ground, x, 15);
    SetCell(walls, x, 15);
    SetCell(roof, x, 15);
    SetCell(l4, x, 33);
    x++;
    SetCell(sky, x, 8);
    SetCell(ground, x, 16);
    SetCell(walls, x, 15);
    SetCell(roof, x, 26);
    SetCell(l4, x, 34);
    x++;
    SetCell(sky, x, 5);
    SetCell(ground, x, 17);
    SetCell(walls, x, 20);
    SetCell(roof, x, 27);
    SetCell(l4, x, 5);
}
