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

void func_080BD4D0(struct Room *room)
{
    struct MapLayers *layers = gMapLayers;
    unsigned short *sky = layers->sky;
    unsigned short *ground = layers->ground;
    unsigned short *walls = layers->walls;
    unsigned short *roof = layers->roof;
    unsigned short *l4 = layers->l4;
    int x, i;

    sky[0] |= 1;
    ground[0] |= 6;
    walls[0] |= 13;
    roof[0] |= 20;
    l4[0] |= 27;
    x = 1;
    if (room->width > 0) {
        sky[x >> 1] |= 2 << ((x & 1) * 8);
        ground[x >> 1] |= 7 << ((x & 1) * 8);
        walls[x >> 1] |= 14 << ((x & 1) * 8);
        roof[x >> 1] |= 21 << ((x & 1) * 8);
        l4[x >> 1] |= 28 << ((x & 1) * 8);
        x++;
    }
    for (i = 2; i < room->width; i++) {
        SetCell(sky, x, 3);
        SetCell(ground, x, 9);
        SetCell(walls, x, 16);
        SetCell(roof, x, 23);
        SetCell(l4, x, 3);
        x++;
    }
    SetCell(sky, x, 3);
    SetCell(ground, x, 10);
    SetCell(walls, x, 17);
    SetCell(roof, x, 24);
    SetCell(l4, x, 3);
    x++;
    SetCell(sky, x, 4);
    SetCell(ground, x, 11);
    SetCell(walls, x, 18);
    SetCell(roof, x, 25);
    SetCell(l4, x, 29);
    x++;
    SetCell(sky, x, 5);
    SetCell(ground, x, 12);
    SetCell(walls, x, 19);
    SetCell(roof, x, 26);
    SetCell(l4, x, 30);
}
