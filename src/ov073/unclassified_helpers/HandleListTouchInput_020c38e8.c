#include "nitro/types.h"

typedef struct ListTouchSample {
    u16 x;
    u16 y;
    u16 touched;
    u16 validity;
} ListTouchSample;

typedef struct ListEntry {
    u16 unknown0;
    u16 column;
    u16 row;
    u16 unknown6;
} ListEntry;

typedef struct ListTable {
    u8 unknown0[6];
    u16 count;
    ListEntry entries[1];
} ListTable;

typedef struct ListData {
    u32 unknown0;
    ListTable *table;
} ListData;

typedef struct ListView {
    void (*onChange)(void);
    ListData *data;
    u8 unknown08[0x94 - 8];
    s32 scrollX;
    s32 targetX;
    BOOL scrolling;
    BOOL cancelled;
    s32 cursorIndex;
    s32 selectedIndex;
    u8 unknownac[0x138 - 0xac];
    ListTouchSample previousTouch;
} ListView;

void HandleListTouchInput_020c38e8(ListView *list, const ListTouchSample *touch);

void UpdateListScroll(ListView *list, const ListTouchSample *touch, u16 input);

#pragma opt_common_subs off

extern int GetScriptHandlerSlot7Index_02064784(void);
extern BOOL IsSessionFlagSet_020645c8(u32 flag);
extern BOOL TrySelectListEntry_020c3788(ListView *list, int index);
extern BOOL PlaySoundEffect_0204d924(int group, int index);
extern void SelectListEntry_020c3718(ListView *list, int index);
extern void PlaceCursorAtListEntry_020c3778(ListView *list, int index);
extern void MI_CpuCopy8_01ff89a8(const void *source, void *destination, u32 size);

void HandleListTouchInput_020c38e8(ListView *list, const ListTouchSample *touch)
{
    ListTable *table = list->data->table;

    if (GetScriptHandlerSlot7Index_02064784() == 0 && IsSessionFlagSet_020645c8(0x370b)) {
        return;
    }
    if (!list->scrolling && touch->touched == 1 && touch->validity == 0) {
        if (list->previousTouch.touched == 0) {
            int i;
            int x = touch->x - list->scrollX;
            int y = touch->y;

            for (i = 0; i < table->count; ++i) {
                ListEntry *entry = &table->entries[i];
                int column = entry->column;

                if (x >= column * 8 && (column + 12) * 8 >= x) {
                    int row = entry->row;
                    if (y >= row * 8 && (row + 3) * 8 >= y) {
                        if (!TrySelectListEntry_020c3788(list, i)) {
                            PlaySoundEffect_0204d924(0, 4);
                        } else {
                            PlaySoundEffect_0204d924(0, 0x4d);
                        }
                        break;
                    }
                }
            }
        } else {
            int x = list->scrollX + (touch->x - list->previousTouch.x);
            if (x > 0) {
                x = 0;
            } else if (x < -256) {
                x = -256;
            }
            list->scrollX = x;
            SelectListEntry_020c3718(list, list->selectedIndex);
            PlaceCursorAtListEntry_020c3778(list, list->cursorIndex);
        }
    }
    MI_CpuCopy8_01ff89a8(touch, &list->previousTouch, sizeof(*touch));
}
