#include "nitro/types.h"
#include "nitro/fx.h"

typedef struct StageModelResource {
    u8 reserved00[0x1c];
    fx32 positionScale;
} StageModelResource;

typedef struct StageModelRenderObject {
    u32 flags;
    StageModelResource *model;
    u8 reserved08[0x50];
    StageModelResource *drawModel;
} StageModelRenderObject;

#define STAGE_ITEM_VISIBLE 1
#define STAGE_ITEM_OWN_MATRIX 0x10
#define STAGE_MODEL_COLOR_SCALE 0x40

typedef struct StageMotion {
    fx32 elapsed;
    fx32 duration;
    VecFx32 start;
    VecFx32 end;
    fx32 speed;
    fx32 accel;
} StageMotion;

typedef struct StageItemModel {
    u16 flags;
    u8 reserved02[0x1e];
    StageModelRenderObject renderObject;
    u16 yaw;
    u8 reserved07e[2];
    MtxFx33 rotation;
    VecFx32 position;
    VecFx32 scale;
    u8 reserved0bc[0x1c];
    u8 blend[0x24];
    u16 colorScale;
    u8 reserved0fe[6];
    StageMotion motion;
    u8 reserved12c[0xc];
} StageItemModel;

typedef struct StageResourceItem {
    u8 flags;
    u8 variant;
    u8 reserved02[2];
    StageItemModel model;
} StageResourceItem;

extern void QueueOrSendGeometryCommand_01ffa37c(u32 command, const void *data, u32 words);
extern void NNS_G3dGlbFlushP_02019188(void);
extern void setMaterialColorScale_01fff67c(int colorScale);
extern void NNS_G3dDraw_01ffe1bc(StageModelRenderObject *renderObject);
extern void SceneNode_Draw_01ffb12c(void *node);

BOOL DrawStageItem_020be000(StageResourceItem *item)
{
    if (!(item->flags & STAGE_ITEM_VISIBLE)) {
        item->flags = 0;
        return FALSE;
    }
    if (item->flags & STAGE_ITEM_OWN_MATRIX) {
        fx32 scale = item->model.renderObject.model->positionScale;
        VecFx32 scaling = {scale, scale, scale};

        QueueOrSendGeometryCommand_01ffa37c(0x1b, &scaling, 3);
        NNS_G3dGlbFlushP_02019188();
        if (item->model.flags & STAGE_MODEL_COLOR_SCALE) {
            setMaterialColorScale_01fff67c(item->model.colorScale);
        }
        QueueOrSendGeometryCommand_01ffa37c(0x17, &item->model.rotation, 12);
        NNS_G3dDraw_01ffe1bc(&item->model.renderObject);
    } else {
        SceneNode_Draw_01ffb12c(&item->model);
    }
    return TRUE;
}
