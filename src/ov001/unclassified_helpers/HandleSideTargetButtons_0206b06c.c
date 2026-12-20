#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct TaggedKey {
    u32 kind;
    union {
        s32 value;
        struct {
            s16 first;
            s16 second;
        } pair;
    } key;
} TaggedKey;

typedef struct CameraTargetSelection {
    TaggedKey target;
    u8 reserved08[12];
} CameraTargetSelection;

typedef struct CameraTargetStateView {
    u32 reserved00;
    CameraTargetSelection selected;
} CameraTargetStateView;

enum {
    TARGET_PAD_R = 0x100,
    TARGET_PAD_L = 0x200,
    TARGET_PAD_RIGHT = 0x10,
    TARGET_PAD_LEFT = 0x20
};

extern u16 gPadHeldAndPrevious_020604fc;
extern u16 gPadPressedStorage_02060500;
extern void *gFieldTargetSelectionWork_020a0484;
extern BOOL ResolveCameraTargetPosition_0206b0fc(VecFx32 *position);
extern BOOL FindSideTarget_0206b1ac(s32 direction, const VecFx32 *position, fx32 *limit);
extern BOOL MatchesTaggedKey_0206b9bc(TaggedKey *expected, TaggedKey *actual);

BOOL HandleSideTargetButtons_0206b06c(void)
{
    CameraTargetStateView *context;
    BOOL changed;
    s32 direction;
    u16 held;
    u16 pressed;
    VecFx32 position;
    CameraTargetSelection previous;

    held = gPadHeldAndPrevious_020604fc;
    changed = FALSE;
    direction = 0;
    pressed = gPadPressedStorage_02060500;

    if ((held & TARGET_PAD_R) && (held & TARGET_PAD_L)) {
        if (pressed & TARGET_PAD_RIGHT) {
            direction = TARGET_PAD_R;
        } else if (pressed & TARGET_PAD_LEFT) {
            direction = TARGET_PAD_L;
        }
    }
    if (direction == 0) {
        return FALSE;
    }

    if (ResolveCameraTargetPosition_0206b0fc(&position)) {
        return TRUE;
    }

    context = gFieldTargetSelectionWork_020a0484;
    previous = context->selected;
    if (FindSideTarget_0206b1ac(direction, &position, NULL)) {
        if (!MatchesTaggedKey_0206b9bc(&context->selected.target, &previous.target)) {
            changed = TRUE;
        }
    }
    return changed;
}
