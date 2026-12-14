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

void func_080C12BC(struct Room *room)
{
    struct MapLayers *layers = gMapLayers;
    unsigned short *sky = layers->sky;
    unsigned short *ground = layers->ground;
    unsigned short *walls = layers->walls;
    unsigned short *roof = layers->roof;
    unsigned short *l4 = layers->l4;
    int x, i;

    sky[0] |= 1;
    ground[0] |= 4;
    walls[0] |= 11;
    roof[0] |= 14;
    l4[0] |= 1;
    x = 1;
    sky[x >> 1] |= 2 << ((x & 1) * 8);
    ground[x >> 1] |= 5 << ((x & 1) * 8);
    walls[x >> 1] |= 12 << ((x & 1) * 8);
    roof[x >> 1] |= 15 << ((x & 1) * 8);
    l4[x >> 1] |= 21 << ((x & 1) * 8);
    x++;
    sky[x >> 1] |= 3 << ((x & 1) * 8);
    ground[x >> 1] |= 6 << ((x & 1) * 8);
    walls[x >> 1] |= 12 << ((x & 1) * 8);
    roof[x >> 1] |= 16 << ((x & 1) * 8);
    l4[x >> 1] |= 22 << ((x & 1) * 8);
    x++;
    for (i = 0; i < room->width; i++) {
        SetCell(sky, x, 1);
        SetCell(ground, x, 7);
        SetCell(walls, x, 12);
        SetCell(roof, x, 17);
        SetCell(l4, x, 1);
        x++;
    }
    SetCell(sky, x, 1);
    SetCell(ground, x, 8);
    SetCell(walls, x, 12);
    SetCell(roof, x, 18);
    SetCell(l4, x, 1);
    x++;
    SetCell(sky, x, 1);
    SetCell(ground, x, 9);
    SetCell(walls, x, 12);
    SetCell(roof, x, 19);
    SetCell(l4, x, 1);
    x++;
    SetCell(sky, x, 1);
    SetCell(ground, x, 10);
    SetCell(walls, x, 13);
    SetCell(walls, x, 20);
    SetCell(walls, x, 1);
}
