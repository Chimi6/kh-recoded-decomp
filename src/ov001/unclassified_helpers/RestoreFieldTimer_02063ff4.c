#include "nitro/types.h"

typedef struct FieldTimer {
    s32 timeLimit;
    u8 visible : 1;
    u8 running : 1;
    u8 countUp : 1;
    u8 restBits : 5;
} FieldTimer;

typedef struct FieldContext {
    u8 pad_00[0x29b0];
    FieldTimer timer;
} FieldContext;

extern FieldContext *gFieldSessionWork_020a0460;
extern BOOL IsSessionFlagSet_020645c8(int bit);
extern u32 ReadSessionPackedBits_02064574(int bit, int count);
extern void SetFieldTimerCounterMilliseconds_02068ed0(u32 value, s32 index);
extern BOOL StartCountdownTimer_0207d134(int seconds, s32 userData);
extern void StartPanelScrollOut_0207d28c(int seconds);
extern void SetCounterHudEnabledIfActive_0207d384(BOOL enable);
extern void ClearSessionFlagBit_02068e08(int index);
extern void SetSessionFlagBit_02068e34(int index);

static inline s32 TimerDirectionUserData(BOOL countUp)
{
    return (s32)(countUp ? NULL : (void *)1);
}

void RestoreFieldTimer_02063ff4(void)
{
    FieldContext *context = gFieldSessionWork_020a0460;
    FieldTimer *timer = &context->timer;
    u32 mode;
    s32 timeLimit;
    BOOL visible;
    BOOL running;
    BOOL countUp;

    if (context->timer.visible || !IsSessionFlagSet_020645c8(0x35f0)) {
        return;
    }
    mode = ReadSessionPackedBits_02064574(0x35f1, 2);
    timeLimit = ReadSessionPackedBits_02064574(0x35e6, 10) * 1000;
    visible = IsSessionFlagSet_020645c8(0x35f3);
    running = IsSessionFlagSet_020645c8(0x35f4);
    countUp = TRUE;
    if (mode & 1) {
        countUp = FALSE;
    }
    timer->countUp = (u8)countUp;
    if (context->timer.countUp) {
        timer->timeLimit = timeLimit;
        SetFieldTimerCounterMilliseconds_02068ed0(0, 0);
    } else {
        SetFieldTimerCounterMilliseconds_02068ed0(timeLimit, 0);
    }
    if (!(mode & 2)) {
        StartCountdownTimer_0207d134((u16)timeLimit, TimerDirectionUserData(context->timer.countUp));
    } else {
        StartPanelScrollOut_0207d28c((u16)timeLimit);
    }
    if (visible) {
        SetCounterHudEnabledIfActive_0207d384(visible);
    }
    if (running) {
        ClearSessionFlagBit_02068e08(0);
    } else {
        SetSessionFlagBit_02068e34(0);
    }
}
