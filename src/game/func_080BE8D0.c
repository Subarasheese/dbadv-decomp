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

void func_080BE8D0(struct Room *room)
{
    unsigned short *walls = gMapLayers->walls;
    int x, i;

    walls[0] |= 1;
    x = 1;
    for (i = 0; i < room->width - 2; i++) {
        switch (i & 3) {
        case 0:
            SetCell(walls, x, 2);
            break;
        case 1:
            SetCell(walls, x, 3);
            break;
        case 2:
            SetCell(walls, x, 4);
            break;
        case 3:
            SetCell(walls, x, 5);
            break;
        }
        x++;
    }
    SetCell(walls, x, 6);
}
