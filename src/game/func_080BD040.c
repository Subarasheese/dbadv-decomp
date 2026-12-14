struct MapLayers {
    unsigned char pad[0x20];
    unsigned short ground[16];
    unsigned short walls[16];
    unsigned short roof[16];
};

struct Room {
    unsigned char pad[4];
    int width;
};

extern struct MapLayers *gMapLayers;

#define SetCell(row, x, v) if ((x) >= 0 && ((x) >> 1) <= 15) (row)[(x) >> 1] |= (v) << (((x) & 1) * 8)

void func_080BD040(struct Room *room)
{
    struct MapLayers *layers = gMapLayers;
    unsigned short *ground = layers->ground;
    unsigned short *walls = layers->walls;
    unsigned short *roof = layers->roof;
    int x, i;

    ground[0] |= 1;
    walls[0] |= 5;
    roof[0] |= 10;
    x = 1;
    if (room->width > 0) {
        ground[x >> 1] |= 2 << ((x & 1) * 8);
        walls[x >> 1] |= 6 << ((x & 1) * 8);
        roof[x >> 1] |= 11 << ((x & 1) * 8);
        x++;
    }
    for (i = 2; i < room->width; i++) {
        SetCell(ground, x, 3);
        SetCell(walls, x, 7);
        SetCell(roof, x, 3);
        x++;
    }
}
