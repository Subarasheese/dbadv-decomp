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

void func_080BF9B4(struct Room *room)
{
    struct MapLayers *layers = gMapLayers;
    unsigned short *sky = layers->sky;
    unsigned short *ground = layers->ground;
    unsigned short *walls = layers->walls;
    unsigned short *roof = layers->roof;
    unsigned short *l4 = layers->l4;
    int x, i;

    sky[0] |= 1;
    ground[0] |= 5;
    walls[0] |= 12;
    roof[0] |= 19;
    l4[0] |= 1;
    x = 1;
    sky[x >> 1] |= 1 << ((x & 1) * 8);
    ground[x >> 1] |= 6 << ((x & 1) * 8);
    walls[x >> 1] |= 13 << ((x & 1) * 8);
    roof[x >> 1] |= 20 << ((x & 1) * 8);
    l4[x >> 1] |= 1 << ((x & 1) * 8);
    x++;
    sky[x >> 1] |= 1 << ((x & 1) * 8);
    ground[x >> 1] |= 7 << ((x & 1) * 8);
    walls[x >> 1] |= 14 << ((x & 1) * 8);
    roof[x >> 1] |= 21 << ((x & 1) * 8);
    l4[x >> 1] |= 1 << ((x & 1) * 8);
    x++;
    for (i = 0; i < room->width - 3; i++) {
        SetCell(sky, x, 1);
        SetCell(ground, x, 8);
        SetCell(walls, x, 15);
        SetCell(roof, x, 22);
        SetCell(l4, x, 1);
        x++;
    }
    if (room->width > 2) {
        SetCell(sky, x, 2);
        SetCell(ground, x, 9);
        SetCell(walls, x, 16);
        SetCell(roof, x, 23);
        SetCell(l4, x, 26);
        x++;
    }
    if (room->width > 1) {
        SetCell(sky, x, 3);
        SetCell(ground, x, 10);
        SetCell(walls, x, 17);
        SetCell(roof, x, 24);
        SetCell(l4, x, 27);
        x++;
    }
    if (room->width > 0) {
        SetCell(sky, x, 4);
        SetCell(ground, x, 11);
        SetCell(walls, x, 18);
        SetCell(roof, x, 25);
        SetCell(l4, x, 28);
    }
}
