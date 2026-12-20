#include "nitro/types.h"

typedef struct RootMenuEntry {
    u16 *label;
    u16 *description;
    s32 sceneId;
} RootMenuEntry;

typedef struct RootMenu {
    u8 cursor;
    u8 entryCount;
    u8 state;
    u8 mode;
    u8 optionCursor;
    u8 cursorVisible;
    u8 reserved06[0x10 - 6];
    u16 revealTimer;
    u16 unlockMessage;
    u8 reserved14[0x508 - 0x14];
    RootMenuEntry entries[8];
    u16 *extraLabels[4];
    u8 reserved578[4];
    void *objManager;
    u8 reserved580[0x5c0 - 0x580];
    int cursorElement;
    int headerElement;
    int frameElement;
    u8 reserved5cc[0x5e8 - 0x5cc];
} RootMenu;

void HandleRootMenuConfirm_020c562c(RootMenu *menu);

extern void PushStackEntry_020bc874(int value);
extern void StartSubScene_020bbf78(int sceneId, int fadeFrames, BOOL markPending);
extern void SetEntrySlotsVisible_020b9580(void *manager, int element, BOOL visible);
extern void PlaySoundEffect_0204d924(int channel, int id);
extern void SetEventStateFlagCa34_020bc9c4(void);
extern int FindWidgetById_020b90a4(void *manager, int id);
extern void SetSecondaryElementEnabled_020bc084(BOOL enabled);
extern void RuntimeState_SetCondition_020bc03c(int value);
extern BOOL IsBattleModeOne_02064ac0(void);
extern BOOL IsGlobalPackedBitSet_02027304(int index);
extern void SetGlobalPackedBit_02027320(int index);

void HandleRootMenuConfirm_020c562c(RootMenu *menu)
{
    switch (menu->mode) {
    case 0: {
        int scene = menu->entries[menu->cursor].sceneId;
        if (scene > -2) {
            u32 mask;
            if (scene >= 0) {
                mask = 1u << scene;
            } else {
                mask = 0;
            }
            PushStackEntry_020bc874(menu->cursor);
            StartSubScene_020bbf78(scene, -1, (mask & 0x40a0f) != 0);
        } else {
            SetEntrySlotsVisible_020b9580(menu->objManager, menu->frameElement, TRUE);
            menu->optionCursor = 1;
            menu->state = 1;
            menu->mode = 1;
        }
        PlaySoundEffect_0204d924(0, 1);
        return;
    }
    case 1:
        if (menu->optionCursor == 0) {
            SetEventStateFlagCa34_020bc9c4();
            StartSubScene_020bbf78(-1, -1, TRUE);
        } else {
            SetEntrySlotsVisible_020b9580(menu->objManager, menu->frameElement, FALSE);
            menu->state = 1;
            menu->mode = 0;
        }
        PlaySoundEffect_0204d924(0, 1);
        return;
    case 2:
        SetEntrySlotsVisible_020b9580(menu->objManager, menu->headerElement, FALSE);
        SetEntrySlotsVisible_020b9580(menu->objManager, FindWidgetById_020b90a4(menu->objManager, 0x17), FALSE);
        menu->state = 1;
        menu->mode = 0;
        SetSecondaryElementEnabled_020bc084(TRUE);
        RuntimeState_SetCondition_020bc03c(1);
        PlaySoundEffect_0204d924(0, 1);
        if (IsBattleModeOne_02064ac0() && !IsGlobalPackedBitSet_02027304(0xfc3)) {
            SetGlobalPackedBit_02027320(0xfc3);
            menu->mode = 3;
            menu->unlockMessage = 12;
            menu->revealTimer = 0;
            SetSecondaryElementEnabled_020bc084(FALSE);
            RuntimeState_SetCondition_020bc03c(0);
            return;
        }
        SetEntrySlotsVisible_020b9580(menu->objManager, menu->cursorElement, TRUE);
        return;
    }
}
