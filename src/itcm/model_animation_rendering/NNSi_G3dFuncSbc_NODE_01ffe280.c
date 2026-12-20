#include "nitro/types.h"
#include "nitro/fx_types.h"

#pragma opt_common_subs off

typedef struct NNSG3dResMdl_ NNSG3dResMdl;

typedef struct NNSG3dResDataBlockHeader_ {
    union {
        u32 kind;
        char chr[4];
    };
    u32 size;
} NNSG3dResDataBlockHeader;

typedef struct NNSG3dResDictTreeNode_ {
    u8 refBit;
    u8 idxLeft;
    u8 idxRight;
    u8 idxEntry;
} NNSG3dResDictTreeNode;

typedef struct NNSG3dResDict_ {
    u8 revision;
    u8 numEntry;
    u16 sizeDictBlk;
    u16 dummy_;
    u16 ofsEntry;
    NNSG3dResDictTreeNode node[1];
} NNSG3dResDict;

typedef struct NNSG3dResTexInfo_ {
    u32 vramKey;
    u16 sizeTex;
    u16 ofsDict;
    u16 flag;
    u16 dummy_;
    u32 ofsTex;
} NNSG3dResTexInfo;

typedef struct NNSG3dResTex4x4Info_ {
    u32 vramKey;
    u16 sizeTex;
    u16 ofsDict;
    u16 flag;
    u16 dummy_;
    u32 ofsTex;
    u32 ofsTexPlttIdx;
} NNSG3dResTex4x4Info;

typedef struct NNSG3dResPlttInfo_ {
    u32 vramKey;
    u16 sizePltt;
    u16 flag;
    u16 ofsDict;
    u16 dummy_;
    u32 ofsPlttData;
} NNSG3dResPlttInfo;

typedef struct NNSG3dResTex_ {
    NNSG3dResDataBlockHeader header;
    NNSG3dResTexInfo texInfo;
    NNSG3dResTex4x4Info tex4x4Info;
    NNSG3dResPlttInfo plttInfo;
    NNSG3dResDict dict;
} NNSG3dResTex;

typedef struct NNSG3dResDictEntryHeader_ {
    u16 sizeUnit;
    u16 ofsName;
    u8 data[4];
} NNSG3dResDictEntryHeader;

typedef union NNSG3dResName_ {
    char name[16];
    u32 val[4];
} NNSG3dResName;

typedef struct NNSG3dResMdlInfo_ {
    u8 sbcType;
    u8 scalingRule;
    u8 texMtxMode;
    u8 numNode;
    u8 numMat;
    u8 numShp;
    u8 firstUnusedMtxStackID;
    u8 dummy_;
    fx32 posScale;
    fx32 invPosScale;
    u16 numVertex;
    u16 numPolygon;
    u16 numTriangle;
    u16 numQuad;
    fx16 boxX;
    fx16 boxY;
    fx16 boxZ;
    fx16 boxW;
    fx16 boxH;
    fx16 boxD;
    fx32 boxPosScale;
    fx32 boxInvPosScale;
} NNSG3dResMdlInfo;

typedef struct NNSG3dResNodeInfo_ {
    NNSG3dResDict dict;
} NNSG3dResNodeInfo;

struct NNSG3dResMdl_ {
    u32 size;
    u32 ofsSbc;
    u32 ofsMat;
    u32 ofsShp;
    u32 ofsEvpMtx;
    NNSG3dResMdlInfo info;
    NNSG3dResNodeInfo nodeInfo;
};

extern void *NNS_G3dGetResDataByName(
    const NNSG3dResDict *dict,
    const NNSG3dResName *name);

#ifndef G3D_KERNEL_CUSTOM_RESOURCE_INLINE

static inline void *NNS_G3dGetResDataByIdx(
    const NNSG3dResDict *dict,
    u32 index)
{
    NNSG3dResDictEntryHeader *header;

    if (dict != NULL && index < dict->numEntry) {
        header = (NNSG3dResDictEntryHeader *)((u8 *)dict + dict->ofsEntry);
        return &header->data[0] + header->sizeUnit * index;
    }
    return NULL;
}

static inline const NNSG3dResName *NNS_G3dGetResNameByIdx(
    const NNSG3dResDict *dict,
    u32 index)
{
    NNSG3dResDictEntryHeader *header;

    if (dict != NULL && index < dict->numEntry) {
        header = (NNSG3dResDictEntryHeader *)((u8 *)dict + dict->ofsEntry);
        return (NNSG3dResName *)((u8 *)header + header->ofsName +
                                 sizeof(NNSG3dResName) * index);
    }
    return NULL;
}

#endif

typedef struct NNSG3dAnmObj_ {
    fx32 frame;
    fx32 ratio;
    void *resAnm;
    void *funcAnm;
    struct NNSG3dAnmObj_ *next;
    const NNSG3dResTex *resTex;
    u8 priority;
    u8 numMapData;
    u16 mapData[1];
} NNSG3dAnmObj;

struct NNSG3dMatAnmResult_;

struct NNSG3dJntAnmResult_;

struct NNSG3dVisAnmResult_;

struct NNSG3dRS_;

typedef BOOL (*NNSG3dFuncAnmBlendMat)(
    struct NNSG3dMatAnmResult_ *,
    const NNSG3dAnmObj *,
    u32);

typedef BOOL (*NNSG3dFuncAnmBlendJnt)(
    struct NNSG3dJntAnmResult_ *,
    const NNSG3dAnmObj *,
    u32);

typedef BOOL (*NNSG3dFuncAnmBlendVis)(
    struct NNSG3dVisAnmResult_ *,
    const NNSG3dAnmObj *,
    u32);

typedef void (*NNSG3dSbcCallBackFunc)(struct NNSG3dRS_ *);

typedef struct NNSG3dRenderObj_ {
    u32 flag;
    NNSG3dResMdl *resMdl;
    NNSG3dAnmObj *anmMat;
    NNSG3dFuncAnmBlendMat funcBlendMat;
    NNSG3dAnmObj *anmJnt;
    NNSG3dFuncAnmBlendJnt funcBlendJnt;
    NNSG3dAnmObj *anmVis;
    NNSG3dFuncAnmBlendVis funcBlendVis;
    NNSG3dSbcCallBackFunc cbFunc;
    u8 cbCmd;
    u8 cbTiming;
    u16 dummy_;
    NNSG3dSbcCallBackFunc cbInitFunc;
    void *ptrUser;
    u8 *ptrUserSbc;
    struct NNSG3dJntAnmResult_ *recJntAnm;
    struct NNSG3dMatAnmResult_ *recMatAnm;
    u32 hintMatAnmExist[2];
    u32 hintJntAnmExist[2];
    u32 hintVisAnmExist[2];
} NNSG3dRenderObj;

static inline void NNS_G3dRenderObjSetFlag(
    NNSG3dRenderObj *pRenderObj,
    u32 flag)
{
    pRenderObj->flag |= flag;
}

typedef union MtxFx33_ {
    struct {
        fx32 _00, _01, _02;
        fx32 _10, _11, _12;
        fx32 _20, _21, _22;
    };
    fx32 m[3][3];
    fx32 a[9];
} MtxFx33;

typedef struct NNSG3dResDictNodeData_ {
    u32 offset;
} NNSG3dResDictNodeData;

typedef struct NNSG3dResNodeData_ {
    u16 flag;
    fx16 _00;
} NNSG3dResNodeData;

typedef struct NNSG3dJntAnmResult_ {
    u32 flag;
    VecFx32 scale;
    VecFx32 scaleEx0;
    VecFx32 scaleEx1;
    MtxFx33 rot;
    VecFx32 trans;
} NNSG3dJntAnmResult;

typedef void (*NNSG3dGetJointScale)(
    NNSG3dJntAnmResult *,
    const fx32 *,
    const u8 *,
    u32);

typedef struct NNSG3dRS_ {
    u8 *c;
    NNSG3dRenderObj *pRenderObj;
    u32 flag;
    NNSG3dSbcCallBackFunc cbVecFunc[32];
    u8 cbVecTiming[32];
    u8 currentNode;
    u8 currentMat;
    u8 currentNodeDesc;
    u8 dummy_;
    void *pMatAnmResult;
    NNSG3dJntAnmResult *pJntAnmResult;
    void *pVisAnmResult;
    u32 isMatCached[2];
    u32 isScaleCacheOne[2];
    u32 isEvpCached[2];
    const NNSG3dResNodeInfo *pResNodeInfo;
    const void *pResMat;
    const void *pResShp;
    fx32 posScale;
    fx32 invPosScale;
    NNSG3dGetJointScale funcJntScale;
} NNSG3dRS;

static inline NNSG3dResNodeData *NNS_G3dGetNodeDataByIdx(
    const NNSG3dResNodeInfo *nodeInfo,
    u32 index)
{
    NNSG3dResDictNodeData *data;

    if (nodeInfo != NULL) {
        data = NNS_G3dGetResDataByIdx(&nodeInfo->dict, index);
        if (data != NULL) {
            return (NNSG3dResNodeData *)((u8 *)nodeInfo + data->offset);
        }
    }
    return NULL;
}

typedef struct NNSG3dVisAnmResult_ {
    BOOL isVisible;
} NNSG3dVisAnmResult;

typedef struct NodeVisibilityState {
    NNSG3dRS rs;
    u8 reserved[0x184 - sizeof(NNSG3dRS)];
    NNSG3dVisAnmResult visResult;
} NodeVisibilityState;

typedef struct VisibilityAnimation {
    u8 reserved00[4];
    u16 numFrame;
    u16 numNode;
    u32 reserved08;
    u32 visData[1];
} VisibilityAnimation;

static inline BOOL BlendNodeVisibility(NNSG3dVisAnmResult *result,
    const NNSG3dAnmObj *animation, u32 nodeId)
{
    const NNSG3dAnmObj *current = animation;
    BOOL found = FALSE;

    result->isVisible = FALSE;
    do {
        if (nodeId < current->numMapData) {
            u32 map = current->mapData[nodeId];
            if (map & 0x100) {
                const VisibilityAnimation *visibility = current->resAnm;
                u32 index = (current->frame >> 12) * visibility->numNode + (map & 0xff);
                result->isVisible |= visibility->visData[index >> 5] & (1U << (index & 0x1f));
                found = TRUE;
            }
        }
        current = current->next;
    } while (current != NULL);
    return found;
}

void NNSi_G3dFuncSbc_NODE_01ffe280(NodeVisibilityState *state)
{
    if (!(state->rs.flag & 0x200)) {
        u32 nodeId = state->rs.c[1];
        NNSG3dRenderObj *object = state->rs.pRenderObj;
        u32 flags = state->rs.flag | 4;
        state->rs.currentNode = nodeId;
        state->rs.pVisAnmResult = &state->visResult;
        state->rs.flag = flags;
        if (object->anmVis == NULL ||
            !(object->hintVisAnmExist[nodeId >> 5] & (1U << (nodeId & 0x1f))) ||
            !BlendNodeVisibility((NNSG3dVisAnmResult *)state->rs.pVisAnmResult, object->anmVis, nodeId)) {
            ((NNSG3dVisAnmResult *)state->rs.pVisAnmResult)->isVisible = state->rs.c[2] & 1;
        }
        if (((NNSG3dVisAnmResult *)state->rs.pVisAnmResult)->isVisible) {
            state->rs.flag |= 1;
        } else {
            state->rs.flag &= ~1;
        }
    }
    state->rs.c += 3;
}
