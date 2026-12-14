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

void func_080C4B9C(struct Room *room)
{
    struct MapLayers *layers = gMapLayers;
    unsigned short *walls = layers->walls;
    unsigned short *roof = layers->roof;
    unsigned short *l4 = layers->l4;
    unsigned short *l5 = layers->l5;
    int x, i;

    walls[0] |= 1;
    roof[0] |= 2;
    l4[0] |= 7;
    l5[0] |= 1;
    x = 1;
    walls[x >> 1] |= 1 << ((x & 1) * 8);
    roof[x >> 1] |= 3 << ((x & 1) * 8);
    l4[x >> 1] |= 8 << ((x & 1) * 8);
    l5[x >> 1] |= 1 << ((x & 1) * 8);
    x++;
    for (i = 0; i < room->width; i++) {
        SetCell(walls, x, 1);
        SetCell(roof, x, 4);
        SetCell(l4, x, 9);
        SetCell(l5, x, 1);
        x++;
    }
    SetCell(walls, x, 1);
    SetCell(roof, x, 5);
    SetCell(l4, x, 10);
    SetCell(l5, x, 1);
    x++;
    SetCell(walls, x, 1);
    SetCell(roof, x, 6);
    SetCell(l4, x, 11);
    SetCell(l5, x, 1);
}
