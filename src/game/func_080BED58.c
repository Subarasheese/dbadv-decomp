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

void func_080BED58(struct Room *room)
{
    struct MapLayers *layers = gMapLayers;
    unsigned short *ground = layers->ground;
    unsigned short *walls = layers->walls;
    unsigned short *roof = layers->roof;
    unsigned short *l4 = layers->l4;
    int x, i;

    ground[0] |= 1;
    walls[0] |= 7;
    roof[0] |= 13;
    l4[0] |= 3;
    x = 1;
    ground[x >> 1] |= 2 << ((x & 1) * 8);
    walls[x >> 1] |= 8 << ((x & 1) * 8);
    roof[x >> 1] |= 14 << ((x & 1) * 8);
    l4[x >> 1] |= 3 << ((x & 1) * 8);
    x++;
    for (i = 0; i < room->width - 3; i++) {
        SetCell(ground, x, 3);
        SetCell(walls, x, 9);
        SetCell(roof, x, 3);
        SetCell(l4, x, 3);
        x++;
    }
    if (room->width > 2) {
        SetCell(ground, x, 4);
        SetCell(walls, x, 10);
        SetCell(roof, x, 15);
        SetCell(l4, x, 3);
        x++;
    }
    if (room->width > 1) {
        SetCell(ground, x, 5);
        SetCell(walls, x, 11);
        SetCell(roof, x, 16);
        SetCell(l4, x, 18);
        x++;
    }
    if (room->width > 0) {
        SetCell(ground, x, 6);
        SetCell(walls, x, 12);
        SetCell(roof, x, 17);
        SetCell(l4, x, 3);
    }
}
