extern void init_video_memory(void);
extern void sub_08001350(void);
extern void sub_08001468(void);

struct EarlyState {
    unsigned char unknown_00[8];
    unsigned char state_08;
};

extern struct EarlyState gEarlyState;

void init_early_state(void)
{
    init_video_memory();
    sub_08001350();
    gEarlyState.state_08 = 2;
    sub_08001468();
}
