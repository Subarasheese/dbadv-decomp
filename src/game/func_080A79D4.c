// SYMBOL gData_02029F00 0x02029F00
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Bounds { int left, top, right, bottom; } Bounds;
typedef struct Target { u8 pad[8]; Bounds b; } Target;
typedef struct S { Target **t; u32 pad4; Bounds cur; u32 pad18; u16 flags; u8 stepX; u8 stepY; } S;
extern S gData_02029F00;

#define ABS(x) (x) < 0 ? -(x) : (x)
#define STEP_FIELD(field, step) \
    if (tb->field != cb->field) { \
        if (ABS(tb->field - cb->field) > step) { \
            if (tb->field < cb->field) cb->field -= step; \
            else if (tb->field > cb->field) cb->field += step; \
        } else { \
            cb->field = tb->field; \
        } \
    }

void func_080A79D4(void) {
    u8 sx = gData_02029F00.stepX;
    u8 sy = gData_02029F00.stepY;
    if (!(gData_02029F00.flags & 0x8000)) {
        Bounds *tb = &(*gData_02029F00.t)->b;
        Bounds *cb = &gData_02029F00.cur;
        gData_02029F00.flags |= 1;
        if (tb->left == cb->left && tb->right == cb->right && tb->top == cb->top && tb->bottom == cb->bottom) {
            gData_02029F00.flags &= ~1;
            if (gData_02029F00.flags & 2) {
                gData_02029F00.flags |= 1;
                gData_02029F00.flags &= ~2;
            }
        } else {
            gData_02029F00.flags |= 2;
            STEP_FIELD(left, sx);
            STEP_FIELD(right, sx);
            STEP_FIELD(top, sy);
            STEP_FIELD(bottom, sy);
        }
    }
}
