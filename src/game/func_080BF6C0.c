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

void func_080BF6C0(struct Room *room)
{
    struct MapLayers *layers = gMapLayers;
    unsigned short *sky = layers->sky;
    unsigned short *ground = layers->ground;
    unsigned short *walls = layers->walls;
    unsigned short *roof = layers->roof;
    unsigned short *l4 = layers->l4;
    int x, i;

    sky[0] |= 1;
    ground[0] |= 3;
    walls[0] |= 9;
    roof[0] |= 15;
    l4[0] |= 1;
    x = 1;
    sky[x >> 1] |= 1 << ((x & 1) * 8);
    ground[x >> 1] |= 4 << ((x & 1) * 8);
    walls[x >> 1] |= 10 << ((x & 1) * 8);
    roof[x >> 1] |= 16 << ((x & 1) * 8);
    l4[x >> 1] |= 1 << ((x & 1) * 8);
    x++;
    sky[x >> 1] |= 1 << ((x & 1) * 8);
    ground[x >> 1] |= 5 << ((x & 1) * 8);
    walls[x >> 1] |= 11 << ((x & 1) * 8);
    roof[x >> 1] |= 17 << ((x & 1) * 8);
    l4[x >> 1] |= 1 << ((x & 1) * 8);
    x++;
    for (i = 0; i < room->width - 3; i++) {
        SetCell(sky, x, 1);
        SetCell(ground, x, 1);
        SetCell(walls, x, 12);
        SetCell(roof, x, 1);
        SetCell(l4, x, 1);
        x++;
    }
    if (room->width > 2) {
        SetCell(sky, x, 1);
        SetCell(ground, x, 6);
        SetCell(walls, x, 13);
        SetCell(roof, x, 18);
        SetCell(l4, x, 21);
        x++;
    }
    if (room->width > 1) {
        SetCell(sky, x, 2);
        SetCell(ground, x, 7);
        SetCell(walls, x, 10);
        SetCell(roof, x, 19);
        SetCell(l4, x, 22);
        x++;
    }
    if (room->width > 0) {
        SetCell(sky, x, 1);
        SetCell(ground, x, 8);
        SetCell(walls, x, 14);
        SetCell(roof, x, 20);
        SetCell(l4, x, 1);
    }
}
