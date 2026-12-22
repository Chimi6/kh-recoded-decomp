#include "nitro/types.h"

typedef struct OSLockWord {
    u32 lockFlag;
    u16 ownerID;
    u16 extension;
} OSLockWord;

#define HW_INIT_LOCK_BUF ((OSLockWord *)0x02fffff0)
#define HW_LOCK_ID_FLAG_MAIN ((u32 *)0x02ffffb0)
#define REG_EXMEMCNT (*(volatile u16 *)0x04000204)
#define OS_MAINP_SYSTEM_LOCK_ID 0x7f

extern void OS_LockByWord_020021a4(u16 lockID, OSLockWord *lockp, void (*callback)(void));
extern void OS_UnlockByWord_02002228(u16 lockID, OSLockWord *lockp, void (*callback)(void));
extern void WaitByLoop_020006c6(u32 count);
extern void MIi_CpuClear32_01ff86fc(u32 value, void *destination, u32 size);

void OS_InitLock_02002088(void)
{
    static int isInitialized_02056b4c;
    OSLockWord *lockp;

    if (isInitialized_02056b4c) {
        return;
    }
    isInitialized_02056b4c = 1;
    lockp = HW_INIT_LOCK_BUF;

    lockp->lockFlag = 0;
    OS_LockByWord_020021a4(OS_MAINP_SYSTEM_LOCK_ID - 1, lockp, 0);

    while (lockp->extension != 0) {
        WaitByLoop_020006c6(0x400);
    }

    HW_LOCK_ID_FLAG_MAIN[0] = 0xffffffff;
    HW_LOCK_ID_FLAG_MAIN[1] = 0xffff0000;
    MIi_CpuClear32_01ff86fc(0, HW_LOCK_ID_FLAG_MAIN + 4, 0x28);

    REG_EXMEMCNT |= 0x800;
    REG_EXMEMCNT |= 0x80;

    OS_UnlockByWord_02002228(OS_MAINP_SYSTEM_LOCK_ID - 1, lockp, 0);
    OS_LockByWord_020021a4(OS_MAINP_SYSTEM_LOCK_ID, lockp, 0);
}
