#include "nitro/types.h"

#pragma optimization_level 3

typedef struct PackedTextView {
    u32 key;
    u32 count;
    const u8 *records;
} PackedTextView;

typedef struct BoardHelpState {
    u8 reserved0000[0x6500];
    PackedTextView messages;
    u8 normalFont[0xc];
    u8 smallFont[0xc];
    u8 textLayer[0x66e0 - 0x6524];
    BOOL useCustomFont;
    u8 reserved66e4[0x66fe - 0x66e4];
    s8 helpMode;
} BoardHelpState;

typedef struct BoardHelpCursor {
    u8 reserved00[0xc];
    u16 value;
    u8 reserved0e[0x23 - 0xe];
    s8 selectedSlot;
    u8 progress;
    u8 goal;
    s8 selectedType;
    u8 reserved27[0x88 - 0x27];
    BOOL finished;
} BoardHelpCursor;

typedef struct BoardHelpGlobals {
    BoardHelpState *state;
    u32 reserved04;
    BoardHelpCursor *cursor;
} BoardHelpGlobals;

extern BoardHelpGlobals gBoardScreenGlobals_020b7520;
extern s16 GetLanguageIndex_0202b788(void);
extern const u16 *GetPackedFileEntry_020ba2a8(const PackedTextView *view, int index);
extern u16 *FormatPackedWideText_020ba2e0(const PackedTextView *view, unsigned index,
                              u16 *buffer, unsigned capacity, ...);
extern void CallVirtualHandlerSlot1_02001574(void *layer, u32 value);
extern void *GetFieldFont2_020711d4(void);
extern void DrawTextAnchoredWithFontFallback_0200160c(void *layer, u32 x, u32 y, u32 color, u32 flags,
                         const u16 *text, void *font, int maxWidth);
extern void FlushBufferAndRunCallback_0200153c(void *layer);

void UpdateBoardHelpText_020b6bb0(void)
{
    u16 helpText[0x40];
    u16 valueText[0x40];
    const u16 *text;
    int value;

    if (gBoardScreenGlobals_020b7520.cursor->selectedType >= 0 &&
        gBoardScreenGlobals_020b7520.cursor->selectedSlot >= 0) {
        if (gBoardScreenGlobals_020b7520.state->helpMode == 0) {
            return;
        }
        gBoardScreenGlobals_020b7520.state->helpMode = 0;
        if (gBoardScreenGlobals_020b7520.cursor->selectedType == 0x16 &&
            gBoardScreenGlobals_020b7520.cursor->value == 1) {
            text = GetPackedFileEntry_020ba2a8(&gBoardScreenGlobals_020b7520.state->messages, 0x3e);
        } else if (gBoardScreenGlobals_020b7520.cursor->selectedType == 0x18 &&
                   gBoardScreenGlobals_020b7520.cursor->value == 1) {
            text = GetPackedFileEntry_020ba2a8(&gBoardScreenGlobals_020b7520.state->messages, 0x3f);
        } else if (gBoardScreenGlobals_020b7520.cursor->selectedType == 0x19 &&
                   gBoardScreenGlobals_020b7520.cursor->value == 1) {
            text = GetPackedFileEntry_020ba2a8(&gBoardScreenGlobals_020b7520.state->messages, 0x40);
        } else if (gBoardScreenGlobals_020b7520.cursor->selectedType == 0x1d &&
                   gBoardScreenGlobals_020b7520.cursor->value == 1) {
            text = GetPackedFileEntry_020ba2a8(&gBoardScreenGlobals_020b7520.state->messages, 0x41);
        } else if (gBoardScreenGlobals_020b7520.cursor->selectedType == 0x1e &&
                   gBoardScreenGlobals_020b7520.cursor->value == 1) {
            text = GetPackedFileEntry_020ba2a8(&gBoardScreenGlobals_020b7520.state->messages, 0x42);
        } else {
            value = gBoardScreenGlobals_020b7520.cursor->value;
            if (value != 0) {

                if ((u8)(s8)(gBoardScreenGlobals_020b7520.cursor->selectedType - 3) <= 4 &&
                    GetLanguageIndex_0202b788() != 0) {
                    value--;
                }
                text = FormatPackedWideText_020ba2e0(&gBoardScreenGlobals_020b7520.state->messages,
                       gBoardScreenGlobals_020b7520.cursor->selectedType + 3,
                       valueText, 0x40, value);
            } else {
                text = GetPackedFileEntry_020ba2a8(&gBoardScreenGlobals_020b7520.state->messages,
                       gBoardScreenGlobals_020b7520.cursor->selectedType + 3);
            }
        }
        text = FormatPackedWideText_020ba2e0(&gBoardScreenGlobals_020b7520.state->messages,
                                 0x2a, helpText, 0x40, text);
    } else if (!gBoardScreenGlobals_020b7520.cursor->finished) {
        if (gBoardScreenGlobals_020b7520.state->helpMode == 1) {
            return;
        }
        gBoardScreenGlobals_020b7520.state->helpMode = 1;
        text = GetPackedFileEntry_020ba2a8(&gBoardScreenGlobals_020b7520.state->messages, 0x2b);
    } else if (gBoardScreenGlobals_020b7520.cursor->progress == gBoardScreenGlobals_020b7520.cursor->goal) {
        if (gBoardScreenGlobals_020b7520.state->helpMode == 2) {
            return;
        }
        gBoardScreenGlobals_020b7520.state->helpMode = 2;
        text = GetPackedFileEntry_020ba2a8(&gBoardScreenGlobals_020b7520.state->messages, 0x30);
    } else {
        if (gBoardScreenGlobals_020b7520.state->helpMode == 3) {
            return;
        }
        gBoardScreenGlobals_020b7520.state->helpMode = 3;
        text = GetPackedFileEntry_020ba2a8(&gBoardScreenGlobals_020b7520.state->messages, 0x2f);
    }
    if (text != NULL) {
        CallVirtualHandlerSlot1_02001574(gBoardScreenGlobals_020b7520.state->textLayer, 0);
        if (gBoardScreenGlobals_020b7520.state->useCustomFont) {
            DrawTextAnchoredWithFontFallback_0200160c(gBoardScreenGlobals_020b7520.state->textLayer, 0, 4, 2, 0,
                         text, gBoardScreenGlobals_020b7520.state->smallFont, 0xe0);
        } else {
            DrawTextAnchoredWithFontFallback_0200160c(gBoardScreenGlobals_020b7520.state->textLayer, 0, 4, 2, 0,
                         text, GetFieldFont2_020711d4(), 0xe0);
        }
        FlushBufferAndRunCallback_0200153c(gBoardScreenGlobals_020b7520.state->textLayer);
    }
}
