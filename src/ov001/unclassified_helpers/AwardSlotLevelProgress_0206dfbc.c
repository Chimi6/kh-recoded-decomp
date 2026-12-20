#include "nitro/types.h"
#include "nitro/fx.h"

typedef struct ProgressSave {
    u8 reserved0000[0x28cc];
    u32 experience;
} ProgressSave;

typedef struct ProgressRecord {
    u16 kind : 2;
    u16 reserved00 : 14;
    u16 active : 1;
    u16 level : 7;
    u16 category : 8;
} ProgressRecord;

extern ProgressSave *gSaveIoStateDataTail_0205fe0c;
extern void *GetOverlaySelectionRecord(u32 index);
extern fx32 HalveForEachFlag_0205122c(void);
extern fx32 CountUnlockedSlotsFx_02051200(void);
extern fx32 FX_Sqrt_01ff9cfc(fx32 value);
extern fx32 FixedPointMultiply12(fx32 a, fx32 b);
extern BOOL ResolveRecordHandle_02029574(int slot, ProgressRecord *record, u32 *handle);
extern BOOL AddSlotLevelProgress_0202900c(int slot, u32 amount);
extern ProgressRecord *GetActiveRecordEntryOrNull_02029548(int index);
extern void FormatChoiceValueText_020724fc(int index, ...);

#pragma opt_propagation off

static inline ProgressRecord *FindCategoryRecord(int category)
{
    return GetActiveRecordEntryOrNull_02029548((u16)category);
}

#pragma opt_propagation on

void AwardSlotLevelProgress_0206dfbc(int amount)
{
    int slot;
    int progress;
    fx32 factor;
    ProgressRecord record;
    u32 handle;

    GetOverlaySelectionRecord(0);
    if (amount != 0) {
        int weighted = amount * HalveForEachFlag_0205122c();
        ProgressSave *save = gSaveIoStateDataTail_0205fe0c;
        save->experience += weighted >> 12;
        if (gSaveIoStateDataTail_0205fe0c->experience > 99999999) {
            gSaveIoStateDataTail_0205fe0c->experience = 99999999;
        }
        factor = FixedPointMultiply12(0x800, FX_Sqrt_01ff9cfc(amount << 12)) + 0x2000;
        factor = CountUnlockedSlotsFx_02051200() * (factor >> 12);
        slot = 0;
        progress = factor >> 12;
        for (; slot < 16; ++slot) {
            if (ResolveRecordHandle_02029574(slot, &record, &handle) &&
                AddSlotLevelProgress_0202900c(slot, progress)) {
                u16 category = (u8)record.category;
                ProgressRecord *entry = FindCategoryRecord(category);
                if (entry != NULL) {
                    FormatChoiceValueText_020724fc(category, (s8)entry->kind, (s8)entry->level);
                }
            }
        }
    }
}
