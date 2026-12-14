extern void sub_0810C228(void);
extern void early_init_wrapper(void);
extern void sub_0810C90C(void);

void thumb_start(void)
{
    sub_0810C228();
    early_init_wrapper();
    sub_0810C90C();
}
