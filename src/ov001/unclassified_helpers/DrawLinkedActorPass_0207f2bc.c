#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct LinkedFieldObject LinkedFieldObject;

typedef struct FieldObjectClass {
    u8 pad_00[0x3c];
    void (*draw)(LinkedFieldObject *object);
    u8 pad_40[0x26];
    s16 animIndex;
} FieldObjectClass;

struct LinkedFieldObject {
    u8 pad_00[8];
    FieldObjectClass *objectClass;
    u8 pad_0c[0x30];
    s16 probeRadius;
    u8 pad_3e[0x10];
    u16 flags;
};

typedef struct ShadowVolume {
    VecFx32 position;
    fx32 scale;
    void *modelRef;
    u8 alpha;
    u8 pad_15;
    u16 rotY;
} ShadowVolume;

typedef struct FieldLinkTarget {
    u8 kind;
    u8 group;
    u8 index;
} FieldLinkTarget;

typedef struct LinkedActor {
    u8 pad_00[0x14];
    u8 sceneNode[0xa4];
    VecFx32 position;
    u8 pad_c4[0xe0];
    FieldLinkTarget link;
    u8 pad_1a7;
    ShadowVolume shadow;
} LinkedActor;

typedef struct ShadowSceneNode {
    u8 pad_00[0xa4];
    VecFx32 translation;
    fx32 scaleX;
    fx32 scaleY;
    fx32 scaleZ;
} ShadowSceneNode;

enum { FIELD_OBJECT_VOLUME_SHADOW = 0x80 };

extern LinkedFieldObject *QueryLinkTarget_02080a78(LinkedActor *actor);
extern BOOL GetFieldObjectDrawBlockMask_0207ef68(void);
extern void DrawLodSceneObject_0207f258(LinkedFieldObject *object);
extern void SceneNode_Draw_01ffb12c(void *node);
extern void ShadowVolume_Draw_02036b80(ShadowVolume *shadow);
extern ShadowSceneNode *GetFieldObjectShadowModel_0207f098(void);

void DrawLinkedActorPass_0207f2bc(LinkedActor *actor, int pass)
{
    LinkedFieldObject *object = QueryLinkTarget_02080a78(actor);
    ShadowSceneNode *shadowNode;
    VecFx32 position;

    if (pass == 0) {
        if (GetFieldObjectDrawBlockMask_0207ef68()) {
            return;
        }
        if (object->objectClass->draw != NULL) {
            object->objectClass->draw(object);
        } else if (object->objectClass->animIndex >= 0) {
            DrawLodSceneObject_0207f258(object);
        } else {
            SceneNode_Draw_01ffb12c(actor->sceneNode);
        }
    } else if (object->flags & FIELD_OBJECT_VOLUME_SHADOW) {
        actor->shadow.position = actor->position;
        ShadowVolume_Draw_02036b80(&actor->shadow);
    } else {
        shadowNode = GetFieldObjectShadowModel_0207f098();
        if (shadowNode != NULL) {
            position = actor->position;
            position.y += 0x40;
            shadowNode->translation = position;
            shadowNode->scaleZ = object->probeRadius;
            shadowNode->scaleY = shadowNode->scaleZ;
            shadowNode->scaleX = shadowNode->scaleY;
            SceneNode_Draw_01ffb12c(shadowNode);
        }
    }
}
