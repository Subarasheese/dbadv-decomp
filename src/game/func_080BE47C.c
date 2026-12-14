struct MapLayers {
    unsigned char pad[0x20];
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

void func_080BE47C(struct Room *room)
{
    struct MapLayers *layers = gMapLayers;
    unsigned short *ground = layers->ground;
    unsigned short *walls = layers->walls;
    unsigned short *roof = layers->roof;
    int x, i;

    ground[0] |= 1;
    walls[0] |= 2;
    roof[0] |= 8;
    x = 1;
    ground[x >> 1] |= 1 << ((x & 1) * 8);
    walls[x >> 1] |= 3 << ((x & 1) * 8);
    roof[x >> 1] |= 9 << ((x & 1) * 8);
    x++;
    for (i = 0; i < room->width; i++) {
        SetCell(ground, x, 1);
        SetCell(walls, x, 4);
        SetCell(roof, x, 1);
        x++;
    }
    SetCell(ground, x, 1);
    SetCell(walls, x, 5);
    SetCell(roof, x, 10);
    x++;
    SetCell(ground, x, 1);
    SetCell(walls, x, 6);
    SetCell(roof, x, 11);
    x++;
    SetCell(ground, x, 1);
    SetCell(walls, x, 7);
    SetCell(roof, x, 1);
}
