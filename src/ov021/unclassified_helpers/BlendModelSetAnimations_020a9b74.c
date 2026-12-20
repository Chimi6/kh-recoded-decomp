#include "nitro/types.h"

typedef struct AnimationTrackOrder {
    u32 tracks[5];
} AnimationTrackOrder;

extern const AnimationTrackOrder kPrimaryModelTrackOrder_020b4f94;
extern const AnimationTrackOrder kSecondaryModelTrackOrder_020b4f80;

typedef struct AnimationFadeState AnimationFadeState;

typedef struct AnimationBlendTable AnimationBlendTable;

typedef struct AnimatedModelSet {
    u32 flags;
    s32 hasSub;
    u8 animationState[0x10c - 8];
    AnimationBlendTable *selectedTable;
    u8 unknown110[0x228 - 0x110];
    AnimationFadeState *sub;
} AnimatedModelSet;

extern void BlendToAnimationTrack_0202f374(AnimationFadeState *state, u16 track,
                                  AnimationBlendTable *table, s16 index,
                                  int frameCount);

static inline void BlendPrimaryAnimations(AnimatedModelSet *model,
                                          AnimationBlendTable *table,
                                          int index, int frameCount)
{
    if (table != NULL) {
        int i = 0;
        AnimationTrackOrder order = kPrimaryModelTrackOrder_020b4f94;
        for (; i < 5; ++i) {
            if ((model->flags & 4) || model->hasSub != 0) {
                BlendToAnimationTrack_0202f374((AnimationFadeState *)model->animationState,
                                      order.tracks[i], model->selectedTable,
                                      index, frameCount);
            }
        }
    }
}

static inline void BlendSecondaryAnimations(AnimatedModelSet *model,
                                            AnimationFadeState *state,
                                            AnimationBlendTable *table,
                                            int frameCount)
{
    if (table != NULL) {
        int i = 0;
        AnimationTrackOrder order = kSecondaryModelTrackOrder_020b4f80;
        for (; i < 5; ++i) {
            if ((model->flags & 4) || model->hasSub != 0) {
                BlendToAnimationTrack_0202f374(state, order.tracks[i], table, 0, frameCount);
            }
        }
        model->flags |= 0x400;
    }
}

void BlendModelSetAnimations_020a9b74(AnimatedModelSet *model, AnimationBlendTable *table,
                              int index, AnimationBlendTable *subTable,
                              int frameCount)
{
    if (!(model->flags & 1)) {
        return;
    }
    model->selectedTable = table;
    BlendPrimaryAnimations(model, table, index, frameCount);
    AnimationFadeState *sub = model->sub;
    if (sub != NULL && model->hasSub != 0 && subTable != NULL) {
        BlendSecondaryAnimations(model, sub, subTable, frameCount);
    }
}
