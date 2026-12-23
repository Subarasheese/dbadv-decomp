/* CgbSound from the m4a (MP2K) sound library. The library was built with
 * old_agbcc; the unit in config/functions.json selects that compiler. */
typedef unsigned char u8; typedef signed char s8; typedef unsigned int u32; typedef signed int s32;
typedef volatile unsigned char vu8; typedef volatile unsigned int vu32;

struct CgbChannel
{
    u8 statusFlags, type, rightVolume, leftVolume, attack, decay, sustain, release, key;
    u8 envelopeVolume, envelopeGoal, envelopeCounter, pseudoEchoVolume, pseudoEchoLength;
    u8 dummy1, dummy2, gateTime, midiKey, velocity, priority, rhythmPan, dummy3[3], dummy5;
    u8 sustainGoal, n4, pan, panMask, modify, length, sweep;
    u32 frequency;
    u32 *wavePointer;
    u32 *currentPointer;
    void *track, *prevChannelPointer, *nextChannelPointer;
    u8 dummy4[8];
};

struct SoundInfo
{
    u32 ident;
    u8 pcmDmaCounter, reverb, maxChans, masterVolume, freq, mode, c15, pcmDmaPeriod, maxLines, gap[3];
    s32 pcmSamplesPerVBlank, pcmFreq, divFreq;
    struct CgbChannel *cgbChans;
};

#define SOUND_INFO_PTR (*(struct SoundInfo **)0x03007FF0)
#define REG(n) (*(vu8 *)(0x04000000 + (n)))
#define WAVE(n) (*(vu32 *)(0x04000090 + (n)))

extern const u8 gCgb3Vol[];
void CgbModVol(struct CgbChannel *chan);
void CgbOscOff(u8 chanNum);

void func_0810B8EC(void)
{
    s32 ch;
    struct CgbChannel *channels;
    s32 envelopeStepTimeAndDir;
    s32 prevC15;
    struct SoundInfo *soundInfo = SOUND_INFO_PTR;
    vu8 *nrx0ptr;
    vu8 *nrx1ptr;
    vu8 *nrx2ptr;
    vu8 *nrx3ptr;
    vu8 *nrx4ptr;
    int mask = 0xff;

    if (soundInfo->c15)
        soundInfo->c15--;
    else
        soundInfo->c15 = 14;

    for (ch = 1, channels = soundInfo->cgbChans; ch <= 4; ch++, channels++)
    {
        if (!(channels->statusFlags & 0xc7))
            continue;

        switch (ch)
        {
        case 1:
            nrx0ptr = &REG(0x60); nrx1ptr = &REG(0x62); nrx2ptr = &REG(0x63); nrx3ptr = &REG(0x64); nrx4ptr = &REG(0x65);
            break;
        case 2:
            nrx0ptr = &REG(0x61); nrx1ptr = &REG(0x68); nrx2ptr = &REG(0x69); nrx3ptr = &REG(0x6c); nrx4ptr = &REG(0x6d);
            break;
        case 3:
            nrx0ptr = &REG(0x70); nrx1ptr = &REG(0x72); nrx2ptr = &REG(0x73); nrx3ptr = &REG(0x74); nrx4ptr = &REG(0x75);
            break;
        default:
            nrx0ptr = &REG(0x71); nrx1ptr = &REG(0x78); nrx2ptr = &REG(0x79); nrx3ptr = &REG(0x7c); nrx4ptr = &REG(0x7d);
            break;
        }

        prevC15 = soundInfo->c15;
        envelopeStepTimeAndDir = *nrx2ptr;

        if (channels->statusFlags & 0x80)
        {
            if (!(channels->statusFlags & 0x40))
            {
                channels->statusFlags = 3;
                channels->modify = 3;
                CgbModVol(channels);
                switch (ch)
                {
                case 1:
                    *nrx0ptr = channels->sweep;
                case 2:
                    *nrx1ptr = ((u32)channels->wavePointer << 6) + channels->length;
                    goto init_env_step_time_dir;
                case 3:
                    if (channels->wavePointer != channels->currentPointer)
                    {
                        *nrx0ptr = 0x40;
                        WAVE(0) = channels->wavePointer[0];
                        WAVE(4) = channels->wavePointer[1];
                        WAVE(8) = channels->wavePointer[2];
                        WAVE(12) = channels->wavePointer[3];
                        channels->currentPointer = channels->wavePointer;
                    }
                    *nrx0ptr = 0;
                    *nrx1ptr = channels->length;
                    if (channels->length)
                        channels->n4 = 0xC0;
                    else
                        channels->n4 = 0x80;
                    break;
                default:
                    *nrx1ptr = channels->length;
                    *nrx3ptr = (u32)channels->wavePointer << 3;
                init_env_step_time_dir:
                    envelopeStepTimeAndDir = channels->attack + 8;
                    if (channels->length)
                        channels->n4 = 0x40;
                    else
                        channels->n4 = 0x00;
                    break;
                }
                channels->envelopeCounter = channels->attack;
                if ((s8)(channels->attack & mask))
                {
                    channels->envelopeVolume = 0;
                    goto envelope_step_complete;
                }
                else
                    goto envelope_decay_start;
            }
            else
                goto oscillator_off;
        }
        else if (channels->statusFlags & 0x04)
        {
            channels->pseudoEchoLength--;
            if ((s8)(channels->pseudoEchoLength & mask) <= 0)
            {
            oscillator_off:
                CgbOscOff(ch);
                channels->statusFlags = 0;
                goto channel_complete;
            }
            goto envelope_complete;
        }
        else if ((channels->statusFlags & 0x40) && (channels->statusFlags & 0x03))
        {
            channels->statusFlags &= ~0x03;
            channels->envelopeCounter = channels->release;
            if ((s8)(channels->release & mask))
            {
                channels->modify |= 1;
                if (ch != 3)
                    envelopeStepTimeAndDir = channels->release;
                goto envelope_step_complete;
            }
            else
                goto envelope_pseudoecho_start;
        }
        else
        {
        envelope_step_repeat:
            if (channels->envelopeCounter == 0)
            {
                if (ch == 3)
                    channels->modify |= 1;
                CgbModVol(channels);
                if ((channels->statusFlags & 0x03) == 0)
                {
                    channels->envelopeVolume--;
                    if ((s8)(channels->envelopeVolume & mask) <= 0)
                    {
                    envelope_pseudoecho_start:
                        channels->envelopeVolume = ((channels->envelopeGoal * channels->pseudoEchoVolume) + 0xFF) >> 8;
                        if (channels->envelopeVolume)
                        {
                            channels->statusFlags |= 0x04;
                            channels->modify |= 1;
                            if (ch != 3)
                                envelopeStepTimeAndDir = 8;
                            goto envelope_complete;
                        }
                        else
                            goto oscillator_off;
                    }
                    else
                        channels->envelopeCounter = channels->release;
                }
                else if ((channels->statusFlags & 0x03) == 1)
                {
                envelope_sustain:
                    channels->envelopeVolume = channels->sustainGoal;
                    channels->envelopeCounter = 7;
                }
                else if ((channels->statusFlags & 0x03) == 2)
                {
                    int envelopeVolume, sustainGoal;

                    channels->envelopeVolume--;
                    envelopeVolume = (s8)(channels->envelopeVolume & mask);
                    sustainGoal = (s8)(channels->sustainGoal);
                    if (envelopeVolume <= sustainGoal)
                    {
                    envelope_sustain_start:
                        if (channels->sustain == 0)
                        {
                            channels->statusFlags &= ~0x03;
                            goto envelope_pseudoecho_start;
                        }
                        else
                        {
                            channels->statusFlags--;
                            channels->modify |= 1;
                            if (ch != 3)
                                envelopeStepTimeAndDir = 8;
                            goto envelope_sustain;
                        }
                    }
                    else
                        channels->envelopeCounter = channels->decay;
                }
                else
                {
                    channels->envelopeVolume++;
                    if ((u8)(channels->envelopeVolume & mask) >= channels->envelopeGoal)
                    {
                    envelope_decay_start:
                        channels->statusFlags--;
                        channels->envelopeCounter = channels->decay;
                        if ((u8)(channels->envelopeCounter & mask))
                        {
                            channels->modify |= 1;
                            channels->envelopeVolume = channels->envelopeGoal;
                            if (ch != 3)
                                envelopeStepTimeAndDir = channels->decay;
                            goto envelope_step_complete;
                        }
                        else
                            goto envelope_sustain_start;
                    }
                    else
                        channels->envelopeCounter = channels->attack;
                }
            }
        }

    envelope_step_complete:
        channels->envelopeCounter--;
        if (prevC15 == 0)
        {
            prevC15--;
            goto envelope_step_repeat;
        }

    envelope_complete:
        if (channels->modify & 2)
        {
            if (ch < 4 && (channels->type & 0x08))
            {
                int dac_pwm_rate = REG(0x89);

                if (dac_pwm_rate < 0x40)
                    channels->frequency = (channels->frequency + 2) & 0x7fc;
                else if (dac_pwm_rate < 0x80)
                    channels->frequency = (channels->frequency + 1) & 0x7fe;
            }

            if (ch != 4)
                *nrx3ptr = channels->frequency;
            else
                *nrx3ptr = (*nrx3ptr & 0x08) | channels->frequency;
            channels->n4 = (channels->n4 & 0xC0) + (*((u8 *)(&channels->frequency) + 1));
            *nrx4ptr = (s8)(channels->n4 & mask);
        }

        if (channels->modify & 1)
        {
            REG(0x81) = (REG(0x81) & ~channels->panMask) | channels->pan;
            if (ch == 3)
            {
                *nrx2ptr = gCgb3Vol[channels->envelopeVolume];
                if (channels->n4 & 0x80)
                {
                    *nrx0ptr = 0x80;
                    *nrx4ptr = channels->n4;
                    channels->n4 &= 0x7f;
                }
            }
            else
            {
                envelopeStepTimeAndDir &= 0xf;
                *nrx2ptr = (channels->envelopeVolume << 4) + envelopeStepTimeAndDir;
                *nrx4ptr = channels->n4 | 0x80;
                if (ch == 1 && !(*nrx0ptr & 0x08))
                    *nrx4ptr = channels->n4 | 0x80;
            }
        }

    channel_complete:
        channels->modify = 0;
    }
}
