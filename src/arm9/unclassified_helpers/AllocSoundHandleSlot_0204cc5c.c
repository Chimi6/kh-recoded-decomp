#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct SoundHandleSlot {
    struct SoundHandleSlot *next;
    struct SoundHandleSlot *previous;
    VecFx32 position;
    u16 flags;
    s16 playerIndex;
    unsigned int id;
    void *player;
} SoundHandleSlot;

typedef struct SoundWorkView {
    u8 reserved00000[0xb4718];
    SoundHandleSlot *freeSlots;
    SoundHandleSlot *activeSlots;
    u8 reservedb4720[0xb47d4 - 0xb4720];
    u8 muted;
} SoundWorkView;

enum {
    SOUND_SLOT_ACTIVE = 1,
    SOUND_SLOT_MUTED = 4,
    SOUND_SLOT_ID_MASK = 0x00ffffff
};

extern SoundWorkView *gSoundWork_0206084c;
extern unsigned int gSoundRequestSerial_02056130;

int AllocSoundHandleSlot_0204cc5c(void)
{
    SoundWorkView *work = gSoundWork_0206084c;
    SoundHandleSlot *slot = work->freeSlots;
    unsigned int flags;

    if (slot == NULL) {
        return 0;
    }
    work->freeSlots = slot->next;
    if (slot->next != NULL) {
        slot->next->previous = NULL;
    }
    slot->next = work->activeSlots;
    slot->previous = NULL;
    if (work->activeSlots != NULL) {
        work->activeSlots->previous = slot;
    }
    work->activeSlots = slot;
    flags = SOUND_SLOT_ACTIVE | SOUND_SLOT_MUTED;
    if (!work->muted) {
        flags = SOUND_SLOT_ACTIVE;
    }
    slot->flags = flags;
    {

        unsigned long id = slot->id = gSoundRequestSerial_02056130++ & SOUND_SLOT_ID_MASK;
        slot->id = id;
    }
    return (int)slot;
}
