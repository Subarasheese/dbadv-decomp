// SYMBOL gMapLayers 0x02029E18

struct MapLayers {
    unsigned short sky[16];
    unsigned short ground[16];
    unsigned short walls[16];
};

struct Room {
    unsigned char pad[4];
    int width;
};

extern struct MapLayers *gMapLayers;

#define SetCell(row, x, v) if ((x) >= 0 && ((x) >> 1) <= 15) (row)[(x) >> 1] |= (v) << (((x) & 1) * 8)

void func_080C16B8(struct Room *room)
{
    struct MapLayers *layers = gMapLayers;
    unsigned short *walls = layers->walls;
    int x = 0, i;

    SetCell(walls, x, 0);
    x++;
    SetCell(walls, x, 0);
    x++;
    SetCell(walls, x, 2);
    x++;
    for (i = 0; i < room->width; i++) {
        SetCell(walls, x, 3);
        x++;
    }
    SetCell(walls, x, 4);
}
