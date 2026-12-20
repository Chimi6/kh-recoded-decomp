#include "nitro/types.h"

#pragma optimization_level 3

#pragma opt_common_subs off

typedef struct ListTouchInput {
    u16 x;
    u16 y;
    u16 down;
    u16 status;
} ListTouchInput;

typedef struct ListTouchRow {
    u16 value;
    u16 tileX;
    u16 tileY;
    u16 reserved06;
} ListTouchRow;

typedef struct ListTouchRowTable {
    u8 reserved00[6];
    u16 count;
    ListTouchRow rows[];
} ListTouchRowTable;

typedef struct ListTouchData {
    u8 reserved00[4];
    ListTouchRowTable *table;
} ListTouchData;

typedef struct ListTouchView {
    u8 reserved00[4];
    ListTouchData *data;
    u8 reserved08[0x8c];
    s32 scrollPos;
    s32 scrollTarget;
    BOOL scrolling;
    s32 busy;
    s32 cursorIndex;
    s32 selectedIndex;
    u8 reservedac[0x8c];
    ListTouchInput previousTouch;
} ListTouchView;

void HandleListTouch_020b6e70(ListTouchView *list, const ListTouchInput *touch);

extern int GetScriptHandlerSlot7Index_02064784(void);
extern BOOL IsSessionFlagSet_020645c8(u32 flag);
extern BOOL TrySelectListEntry_020b6d10(ListTouchView *list, int index);
extern BOOL PlaySoundEffect_0204d924(int archive, int sound);
extern void SetListHighlightEntry_020b6ca0(ListTouchView *list, int index);
extern void SetListCursorEntry_020b6d00(ListTouchView *list, int index);
extern void MI_CpuCopy8_01ff89a8(const void *source, void *destination, u32 size);

void HandleListTouch_020b6e70(ListTouchView *list, const ListTouchInput *touch)
{
    ListTouchRowTable *table = list->data->table;

    if (GetScriptHandlerSlot7Index_02064784() == 0 && IsSessionFlagSet_020645c8(0x370b)) {
        return;
    }
    if (!list->scrolling && touch->down == 1 && touch->status == 0) {
        if (list->previousTouch.down == 0) {
            s32 index = 0;
            s32 x = touch->x - list->scrollPos;
            s32 y = touch->y;

            for (; index < table->count; ++index) {
                ListTouchRow *row;
                row = &table->rows[index];
                s32 tileX;
                tileX = row->tileX;
                if (x < tileX * 8) {
                    continue;
                }
                if ((tileX + 12) * 8 < x) {
                    continue;
                }
                s32 tileY;
                tileY = row->tileY;
                if (y < tileY * 8) {
                    continue;
                }
                if ((tileY + 3) * 8 < y) {
                    continue;
                }

                if (!TrySelectListEntry_020b6d10(list, index)) {
                    PlaySoundEffect_0204d924(0, 4);
                } else {
                    PlaySoundEffect_0204d924(0, 0x4d);
                }
                break;
            }
        } else {
            s32 scroll = list->scrollPos + (touch->x - list->previousTouch.x);
            if (scroll > 0) {
                scroll = 0;
            } else if (scroll < -256) {
                scroll = -256;
            }
            list->scrollPos = scroll;
            SetListHighlightEntry_020b6ca0(list, list->selectedIndex);
            SetListCursorEntry_020b6d00(list, list->cursorIndex);
        }
    }
    MI_CpuCopy8_01ff89a8(touch, &list->previousTouch, sizeof(*touch));
}
