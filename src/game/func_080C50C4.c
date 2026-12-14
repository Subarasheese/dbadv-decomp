struct MapLayers {
    unsigned short sky[16];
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

void func_080C50C4(struct Room *room)
{
    int x = 0;
    struct MapLayers *layers = gMapLayers;
    unsigned short *sky = layers->sky;
    unsigned short *ground = layers->ground;
    unsigned short *walls = layers->walls;
    unsigned short *roof = layers->roof;
    int i;

    for (i = 0; i < room->width + 6; i++) {
        if (x & 1) {
            SetCell(sky, x, 2);
            SetCell(ground, x, 4);
            SetCell(walls, x, 6);
            SetCell(roof, x, 1);
        } else {
            SetCell(sky, x, 3);
            SetCell(ground, x, 5);
            SetCell(walls, x, 7);
            SetCell(roof, x, 1);
        }
        x++;
    }
}
