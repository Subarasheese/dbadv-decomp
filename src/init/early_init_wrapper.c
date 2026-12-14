extern void init_early_state(void);

void early_init_wrapper(void)
{
    init_early_state();
}
