typedef struct { int unk0, unk4; } Command;
typedef struct { unsigned char unk0[14]; unsigned short unkE; } State;

int func_0810FA60(const Command *command, State *state)
{
    state->unkE -= command->unk4;
    return 1;
}
