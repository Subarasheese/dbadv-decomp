typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Entry
{
    u8 id;
    u8 pad0;
    u16 field2;
    u8 type;
    u8 pad1[3];
    int x;
    int y;
    u8 pad2[12];
    u32 flags;
    u32 pad3[2];
} Entry;

typedef struct Node
{
    u32 field0;
    struct Node *next;
    void *ref;
    u16 value;
    u16 pad;
} Node;

// SYMBOL gRam 0x02029E70
struct State
{
    Node *heads[4];
    u32 counts[4];
    u16 flags;
};
extern struct State gRam;
// SYMBOL gEntryTable 0x08A43FAC
extern u32 (*gEntryTable[])(Entry *);

extern u32 func_080A2DFC(void);
extern Entry *func_080A2E08(void);
extern u32 func_080A30A8(void);
extern u32 func_080A714C(Entry *entry);
extern Node *func_080A7ECC(u32 size);
extern void func_080A7F0C(Node *node, Node *head);

extern void func_080A62B0(Entry *entry);

static inline u32 lookup(Entry *entry)
{
    Node *cur = gRam.heads[entry->type];
    u32 idx;
    for (idx = 0; idx < gRam.counts[entry->type]; idx++)
    {
        if (((Entry *)cur->ref)->id == entry->id && cur->value == func_080A30A8())
            return (u32)cur;
        cur = cur->next;
    }
    return 0;
}
static inline u32 check(Entry *entry)
{
    u32 found = lookup(entry);
    if (entry->type > 2 && !found)
        return func_080A714C(entry);
    return found;
}
#define CHECK_ENTRY(e, r) (r = check(e))

#define SPAWN_ENTRY(entry)                                                                         \
    do                                                                                             \
    {                                                                                              \
        if ((entry)->id != 0xff)                                                                   \
        {                                                                                          \
            u32 type = entry->type;                                                                \
            struct State *ram = &gRam;                                                             \
            Node *node = func_080A7ECC(16);                                                        \
            Node **slot;                                                                           \
            node->ref = entry;                                                                     \
            node->value = (u16)func_080A30A8();                                                    \
            slot = &ram->heads[type];                                                              \
            if (*slot == 0)                                                                        \
            {                                                                                      \
                *slot = node;                                                                      \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                func_080A7F0C(node, *slot);                                                        \
            }                                                                                      \
            ram->counts[entry->type]++;                                                            \
        }                                                                                          \
        if (gEntryTable[(entry)->field2](entry) == 0)                                              \
        {                                                                                          \
            func_080A62B0(entry);                                                                  \
        }                                                                                          \
    } while (0)

void func_080A688C(int arg0, int arg1, int arg2, int arg3, u32 mode)
{
    u32 count;
    Entry *entries;
    u32 i;

    count = func_080A2DFC();
    entries = func_080A2E08();

    if ((gRam.flags & 0x8000) != 0)
    {
        return;
    }
    if ((gRam.flags & 1) != 0)
    {
        return;
    }

    if (mode == 1)
    {
        for (i = 0; i < count; i++)
        {
            Entry *entry = &entries[i];
            u32 result;

            if (entry->id == 0xff)
            {
                continue;
            }
            if ((entry->flags & 1) == 0)
            {
                continue;
            }
            CHECK_ENTRY(entry, result);
            if (result != 0)
            {
                continue;
            }
            SPAWN_ENTRY(entry);
        }
        return;
    }

    for (i = 0; i < count; i++)
    {
        Entry *entry = &entries[i];

        u32 result;

        if (entry->id == 0xff)
        {
            continue;
        }

        if (((arg0 <= (entry->x >> 5)) & ((entry->x >> 5) <= arg2)) &
            ((arg1 <= (entry->y >> 5)) & ((entry->y >> 5) <= arg3)))
        {
            CHECK_ENTRY(entry, result);
            if (result == 0)
            {
                SPAWN_ENTRY(entry);
            }
        }
        else if ((entry->flags & 0x40) != 0)
        {
            if ((arg1 <= (entry->y >> 5)) & ((entry->y >> 5) <= arg3))
            {
                CHECK_ENTRY(entry, result);
                if (result == 0)
                {
                    SPAWN_ENTRY(entry);
                }
            }
        }
        else if ((entry->flags & 0x80) != 0)
        {
            if ((arg0 <= (entry->x >> 5)) & ((entry->x >> 5) <= arg2))
            {
                CHECK_ENTRY(entry, result);
                if (result == 0)
                {
                    SPAWN_ENTRY(entry);
                }
            }
        }
    }
}
