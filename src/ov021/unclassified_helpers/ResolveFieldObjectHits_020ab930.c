#include "nitro/types.h"
#include "nitro/fx_types.h"
#include "nitro/fx.h"

typedef struct FieldObject FieldObject;

typedef struct FieldObjectHitContact {
    fx32 distance;
    VecFx32 direction;
    u32 reserved10[2];
} FieldObjectHitContact;

typedef struct FieldObjectHitMessage {
    VecFx32 direction;
    u8 element;
    u8 reserved0d;
    u16 reserved0e;
    s32 damage;
    s32 unknown14;
    s32 unknown18;
} FieldObjectHitMessage;

typedef struct FieldObjectCallbacks {
    void (*reserved00[10])(void);
    VecFx32 *(*getPosition)(FieldObject *object);
    u32 (*applyHit)(FieldObject *object, const FieldObjectHitMessage *message);
    BOOL (*queryHit)(FieldObject *object, const void *shape,
                     FieldObjectHitContact *contact);
} FieldObjectCallbacks;

struct FieldObject {
    u32 reserved00;
    FieldObject *next;
    const FieldObjectCallbacks *callbacks;
    u8 reserved0c[0x50 - 0x0c];
    u16 id;
    u8 kind;
};

VecFx32 *FieldObject_GetPosition_0207f810(FieldObject *object);

BOOL FieldObject_QueryHit_0207f824(FieldObject *object, const void *shape,
                         FieldObjectHitContact *contact);

u32 FieldObject_ApplyHit_0207f84c(FieldObject *object,
                       const FieldObjectHitMessage *message);

typedef struct HitFacingRecord {
    u8 pad00[0x48];
    VecFx32 direction;
    fx32 facingLimit;
    u16 yaw;
    u8 pad5a[2];
    const VecFx32 *referencePosition;
} HitFacingRecord;

typedef struct HitFacingSample {
    fx32 distance;
    VecFx32 direction;
} HitFacingSample;

BOOL IsHitWithinFacingCone(HitFacingRecord *record, HitFacingSample *sample);

BOOL IsHitWithinFacingAndHeight_020ac028(HitFacingRecord *record, HitFacingSample *sample,
                               const VecFx32 *position);

typedef struct FieldHitOptions {
    u8 unknown00[0x10];
    u8 unknown10;
    u8 unknown11;
    u8 unknown12[2];
    VecFx32 velocity;
    s32 mode;
    u16 flags;
    u8 damage;
} FieldHitOptions;

typedef struct FieldHitScan {
    u32 flags;
    u32 unknown04;
    s32 kind;
    VecFx32 point;
    u8 unknown18[0xd4 - 0x18];
    s32 state;
    FieldObject *pending;
} FieldHitScan;

extern VecFx32 ComputeKnockbackVector_020abebc(HitFacingRecord *attack,
                                     FieldHitOptions *options,
                                     VecFx32 *position);
extern void ScaleVecFx32_01ffafb4(fx32 scale, const VecFx32 *source, VecFx32 *destination);
extern VecFx32 GetShapeCenter_0203b43c(const void *shape);
extern void VEC_Add_01ff9e0c(const VecFx32 *a, const VecFx32 *b, VecFx32 *destination);
extern BOOL IsObjectIdle_020ac7f0(FieldHitOptions *options);

static inline BOOL ResolveFieldObjectHitList(u8 element, HitFacingRecord *attack,
                                              FieldHitOptions *options,
                                              FieldHitScan *scan)
{
    FieldObject *object = scan->pending;
    BOOL done = FALSE;
    VecFx32 center;
    VecFx32 centerCopy;
    VecFx32 offset;
    FieldObjectHitMessage message;
    FieldObjectHitContact contact;

    for (; object != NULL && done != TRUE; object = object->next) {
        BOOL hit = FieldObject_QueryHit_0207f824(object, attack, &contact);
        if (hit) {
            hit = IsHitWithinFacingAndHeight_020ac028(attack, (HitFacingSample *)&contact,
                                             FieldObject_GetPosition_0207f810(object));
        }
        if (hit) {
            if (options != NULL) {
                message.direction = ComputeKnockbackVector_020abebc(
                    attack, options, FieldObject_GetPosition_0207f810(object));
                message.element = element;
                message.reserved0d = 0;
                message.damage = options->damage;
                message.unknown14 = options->unknown10;
                message.unknown18 = options->unknown11;
                scan->flags = FieldObject_ApplyHit_0207f84c(object, &message);
            }
            scan->kind = 2;
            ScaleVecFx32_01ffafb4(contact.distance, &contact.direction, &offset);
            center = GetShapeCenter_0203b43c(attack);
            centerCopy = center;
            VEC_Add_01ff9e0c(&centerCopy, &offset, &scan->point);
            if (options != NULL && !IsObjectIdle_020ac7f0(options)) {
                scan->flags &= ~1;
            }
            done = TRUE;
        }
    }
    scan->pending = object;
    return object == NULL;
}

BOOL ResolveFieldObjectHits_020ab930(int element, HitFacingRecord *attack,
                            FieldHitOptions *options, FieldHitScan *scan)
{
    return ResolveFieldObjectHitList((u8)element, attack, options, scan);
}
