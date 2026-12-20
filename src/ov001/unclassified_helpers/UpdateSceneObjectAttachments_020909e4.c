#include "nitro/types.h"
#include "nitro/fx_types.h"

#define FX32_ONE 0x1000

typedef struct SceneMatrix {
    VecFx32 xAxis;
    VecFx32 yAxis;
    VecFx32 zAxis;
    VecFx32 translation;
} SceneMatrix;

typedef struct SceneNodeView {
    u16 flags;
    u8 reserved02[0x20 - 2];
    u32 renderFlags;
    u8 reserved24[0x78 - 0x24];
    void *model;
    u16 yaw;
    u16 pitch;
    SceneMatrix matrix;
    VecFx32 scale;
    u8 reservedbc[0x40];
    u16 colorScale;
} SceneNodeView;

typedef struct ScenePart {
    u32 flags;
    SceneNodeView node;
} ScenePart;

typedef struct FieldSceneActor {
    u8 reserved000[0x10];
    ScenePart part;
    u8 reserved114[0x27c - 0x114];
    u16 drawableId;
    u8 reserved27e[0x284 - 0x27e];
    u16 firstCollisionId;
    u16 firstAttachmentId;
    u16 attachmentMode : 2;
    u16 reservedMode2 : 2;
    u16 showMarker : 1;
    u16 reservedMode5 : 5;
    u16 positionOnly : 1;
    u16 reservedMode11 : 5;
    u8 reserved28a[0x290 - 0x28a];
    fx32 floorHeight;
    u8 reserved294[0x2b0 - 0x294];
    void *marker;
    u8 reserved2b4[0x2c0 - 0x2b4];
    VecFx32 position;
    u8 reserved2cc[0x2e5 - 0x2cc];
    u8 polygonId;
    u16 yaw;
    u8 reserved2e8[0x320 - 0x2e8];
    u8 alpha;
    u8 reserved321[0x3ac - 0x321];
    u16 ownerId;
    u16 jointId;
    u8 reserved3b0[0x3c8 - 0x3b0];
} FieldSceneActor;

typedef struct AttachedSceneMatrix {
    SceneMatrix matrix;
    u16 nodeId;
    u16 nextAttachmentId : 12;
    u16 applyCorrection : 1;
    u16 keepScale : 1;
    u16 reservedFlags14 : 2;
} AttachedSceneMatrix;

typedef struct CollisionBounds {
    fx32 values[6];
} CollisionBounds;

typedef struct SceneCollisionShape {
    void *data;
    CollisionBounds bounds;
    int kind;
} SceneCollisionShape;

typedef struct SceneCollisionObject {
    u8 reserved00[0x24];
    SceneCollisionShape shape;
    u8 reserved44[0x90 - 0x44];
    VecFx32 offset;
    u8 reserved9c[4];
    u16 nodeId;
    u16 nextCollisionId;
} SceneCollisionObject;

typedef struct SegmentShapeData {
    VecFx32 position;
    VecFx32 endpoint;
    VecFx32 axis;
    fx32 length;
} SegmentShapeData;

typedef struct StageRenderManager {
    u32 flags;
} StageRenderManager;

typedef struct SceneTreeRoot {
    void *root;
} SceneTreeRoot;

typedef struct CollisionRegistry {
    u32 reserved00;
    SceneTreeRoot *tree;
} CollisionRegistry;

extern const s16 gSinFx12Table_0205356c[4096];
extern const VecFx32 gZeroVecFx32_02053438;
extern void (*const gCollisionBoundsDispatch_020559c0[])(SceneCollisionShape *shape, CollisionBounds *bounds);
extern StageRenderManager *GetStageManager_0209c3c0(void);
extern FieldSceneActor *GetStageActor_0209c040(int id);
extern void MTX_RotY33__01ff923c(void *matrix, fx32 sine, fx32 cosine);
extern void GetNodeMatrix_020915ac(FieldSceneActor *actor, u32 nodeId, SceneMatrix *matrix);
extern void GetNodePosition_02091600(FieldSceneActor *actor, u32 nodeId, VecFx32 *position);
extern void Obj_SetPosition_0203569c(ScenePart *part, const VecFx32 *position);
extern fx32 FX_Div_01ff9c84(fx32 first, fx32 second);
extern fx32 FixedPointMultiply12(fx32 first, fx32 second);
extern void MTX_ScaleApply43_01ff94dc(const SceneMatrix *source, SceneMatrix *out, fx32 x, fx32 y, fx32 z);
extern BOOL Session_Exists_02063a24(void);
extern int GetFieldSessionState_02063a38(void);
extern void DrawProximityMarker_0208f760(FieldSceneActor *actor);
extern void SetPolygonAttr_0201934c(int lights, int polygonMode, int cull, int polygonId, int alpha, int misc);
extern void Model_SetAllMaterialAlpha_0201a900(void *model, int alpha);
extern void Model_SetAllPolygonIds_0201a8c0(void *model, int id);
extern void SceneNode_DrawImmediate_0208f4f4(SceneNodeView *node);
extern AttachedSceneMatrix *GetAttachedObject_0208f724(FieldSceneActor *actor);
extern BOOL RestoreNodeMatrixWithRotationCorrection_0208f2b4(SceneNodeView *node, SceneMatrix *matrix, u32 nodeId, BOOL correct);
extern fx32 VEC_Normalize_01ffaff4(const VecFx32 *source, VecFx32 *out);
extern AttachedSceneMatrix *GetObjectAttachment_0208f744(AttachedSceneMatrix *attached);
extern CollisionRegistry *GetActorRegistry_02036230(void);
extern SceneCollisionObject *GetFirstLinkedActor_0208f6e8(FieldSceneActor *actor);
extern SceneCollisionObject *GetNextLinkedActor_0208f708(SceneCollisionObject *object);
extern void SetCollisionObjectPosition_02033f48(SceneCollisionObject *object, const VecFx32 *position);
extern void MI_Copy36B_01ff87c4(const void *source, void *out);
extern void UpdateSegmentEndpoint_0203b264(SegmentShapeData *shape);
extern void VEC_Add_01ff9e0c(const VecFx32 *first, const VecFx32 *second, VecFx32 *out);
extern void UpdateBoxAxisAlignedFlag_0203b1c0(void *shape);
extern void QuadTree_ReinsertNodeIfFlagSet_02033f10(void *tree, SceneCollisionObject *object);

void UpdateSceneObjectAttachments_020909e4(FieldSceneActor *actor, int mode)
{
    VecFx32 center;
    VecFx32 basis[3];
    SceneMatrix jointMatrix;
    FieldSceneActor *owner;
    ScenePart *part;
    AttachedSceneMatrix *attached;
    CollisionRegistry *registry;
    SceneCollisionObject *collision;
    BOOL skipRootCollision;
    StageRenderManager *manager = GetStageManager_0209c3c0();
    u32 temporaryFlags = 0;
    fx32 floorHeight;
    fx32 heightChange;
    fx32 scale;
    int fieldMode;

    if (actor == NULL || actor->drawableId == 0) {
        return;
    }
    part = &actor->part;
    if (actor->ownerId != 0) {
        owner = GetStageActor_0209c040((s16)actor->ownerId);
        if (owner != NULL) {
            if (actor->attachmentMode == 2) {
                u32 ownerFlags = part->flags;
                u16 ownerYaw = owner->yaw;
                if (!(ownerFlags & 0x20)) {
                    part->node.yaw = ownerYaw;
                    part->node.flags |= 0x20;
                }
                MTX_RotY33__01ff923c(&part->node.matrix,
                    gSinFx12Table_0205356c[part->node.yaw >> 4],
                    gSinFx12Table_0205356c[(1024 - (part->node.yaw >> 4)) & 4095]);
                Obj_SetPosition_0203569c(part, &gZeroVecFx32_02053438);
            } else {
                if (!actor->positionOnly) {
                    GetNodeMatrix_020915ac(owner, actor->jointId, &part->node.matrix);
                } else {
                    u32 ownerFlags = part->flags;
                    u16 ownerYaw = owner->yaw;
                    if (!(ownerFlags & 0x20)) {
                        part->node.yaw = ownerYaw;
                        part->node.flags |= 0x20;
                    }
                    MTX_RotY33__01ff923c(&part->node.matrix,
                        gSinFx12Table_0205356c[part->node.yaw >> 4],
                        gSinFx12Table_0205356c[(1024 - (part->node.yaw >> 4)) & 4095]);
                    GetNodePosition_02091600(owner, actor->jointId, &part->node.matrix.translation);
                }
                Obj_SetPosition_0203569c(part, &part->node.matrix.translation);
            }
            part->node.flags &= 0xffdf;
            actor->position = part->node.matrix.translation;
        }
    } else if (!(manager->flags & 1)) {
        part->node.flags &= 0xffdf;
    }
    if (mode == 0 && actor->attachmentMode == 1) {
        ScenePart *floorPart = &actor->part;
        floorHeight = actor->floorHeight;
        if (floorHeight < 0x333) {
            floorHeight = 0x333;
        }
        heightChange = floorPart->node.matrix.translation.y - floorHeight;
        if (heightChange < 0) {
            heightChange = -heightChange;
        }
        floorPart->node.matrix.translation.y = floorHeight;
        Obj_SetPosition_0203569c(floorPart, &floorPart->node.matrix.translation);
        if (heightChange > 0x4000) {
            heightChange = 0x4000;
        }
        scale = FX_Div_01ff9c84(heightChange, 0x4000);
        scale = FX32_ONE - scale;
        scale = FixedPointMultiply12(0x99a, scale) + 0x666;
        MTX_ScaleApply43_01ff94dc(&floorPart->node.matrix, &floorPart->node.matrix,
                         scale, FX32_ONE, scale);
    }
    if (mode == 0 && actor->showMarker) {
        fieldMode = Session_Exists_02063a24() ? GetFieldSessionState_02063a38() : 0;
        if (fieldMode != 4 && actor->marker != NULL &&
            actor->attachmentMode == 0 && mode == 0) {
            DrawProximityMarker_0208f760(actor);
        }
    }
    if (mode != 0 || !actor->showMarker) {
        temporaryFlags |= 4;
    }
    part->node.renderFlags |= temporaryFlags;
    SetPolygonAttr_0201934c(0, 0, 0, 0, actor->alpha, 0);
    Model_SetAllMaterialAlpha_0201a900(part->node.model, actor->alpha);
    if (actor->polygonId != 0) {
        Model_SetAllPolygonIds_0201a8c0(actor->part.node.model, actor->polygonId);
    }
    SceneNode_DrawImmediate_0208f4f4(&part->node);

    {
        ScenePart *parentPart = &actor->part;
        for (attached = GetAttachedObject_0208f724(actor); attached != NULL;
             attached = GetObjectAttachment_0208f744(attached)) {
            attached->matrix = parentPart->node.matrix;
            if (attached->nodeId != 0xffff &&
                RestoreNodeMatrixWithRotationCorrection_0208f2b4(&parentPart->node,
                    &attached->matrix, attached->nodeId, attached->applyCorrection)) {
                if (!attached->keepScale) {
                    VEC_Normalize_01ffaff4(&attached->matrix.xAxis, &attached->matrix.xAxis);
                    VEC_Normalize_01ffaff4(&attached->matrix.yAxis, &attached->matrix.yAxis);
                    VEC_Normalize_01ffaff4(&attached->matrix.zAxis, &attached->matrix.zAxis);
                }
            }
        }
    }

    registry = GetActorRegistry_02036230();
    if (registry != NULL) {
        collision = GetFirstLinkedActor_0208f6e8(actor);
        skipRootCollision = TRUE;
        for (; collision != NULL;
             collision = GetNextLinkedActor_0208f708(collision)) {
            if (!skipRootCollision) {
                GetNodeMatrix_020915ac(actor, collision->nodeId, &jointMatrix);
                switch (collision->shape.kind) {
                case 0:
                default:
                    SetCollisionObjectPosition_02033f48(collision, &jointMatrix.translation);
                    QuadTree_ReinsertNodeIfFlagSet_02033f10(registry->tree->root, collision);
                    break;
                case 3:
                    SetCollisionObjectPosition_02033f48(collision, &jointMatrix.translation);
                    MI_Copy36B_01ff87c4(&jointMatrix, basis);
                    VEC_Normalize_01ffaff4(&basis[1], &basis[1]);
                    ((SegmentShapeData *)collision->shape.data)->axis.x = basis[1].x;
                    ((SegmentShapeData *)collision->shape.data)->axis.y = basis[1].y;
                    ((SegmentShapeData *)collision->shape.data)->axis.z = basis[1].z;
                    UpdateSegmentEndpoint_0203b264(collision->shape.data);
                    gCollisionBoundsDispatch_020559c0[collision->shape.kind](&collision->shape, &collision->shape.bounds);
                    QuadTree_ReinsertNodeIfFlagSet_02033f10(registry->tree->root, collision);
                    break;
                case 1:

                    MI_Copy36B_01ff87c4(&jointMatrix, basis);
                    center = jointMatrix.translation;
                    VEC_Add_01ff9e0c(&center, &collision->offset, &center);
                    center.z = 0;
                    *(VecFx32 *)collision->shape.data = center;
                    UpdateBoxAxisAlignedFlag_0203b1c0(collision->shape.data);
                    gCollisionBoundsDispatch_020559c0[collision->shape.kind](&collision->shape, &collision->shape.bounds);
                    QuadTree_ReinsertNodeIfFlagSet_02033f10(registry->tree->root, collision);
                    break;
                }
            }
            skipRootCollision = FALSE;
        }
    }
    part->node.renderFlags &= ~temporaryFlags;
}
