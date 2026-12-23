// SYMBOL gMapLayers 0x02029E18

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

void func_080C15B0(struct Room *room)
{
    struct MapLayers *layers = gMapLayers;
    unsigned short *ground = layers->ground;
    unsigned short *walls = layers->walls;
    unsigned short *roof = layers->roof;
    int x = 0, i;

    SetCell(ground, x, 0);
    SetCell(walls, x, 0);
    SetCell(roof, x, 0);
    x++;
    SetCell(ground, x, 1);
    SetCell(walls, x, 4);
    SetCell(roof, x, 7);
    x++;
    for (i = 0; i < room->width; i++) {
        SetCell(ground, x, 2);
        SetCell(walls, x, 5);
        SetCell(roof, x, 8);
        x++;
    }
    SetCell(ground, x, 3);
    SetCell(walls, x, 6);
    SetCell(roof, x, 9);
}
