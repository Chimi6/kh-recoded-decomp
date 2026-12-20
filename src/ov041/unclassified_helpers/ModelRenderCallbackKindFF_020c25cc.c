#include "nitro/types.h"

typedef struct ModelRenderState {
    u8 pad_000[8];
    u32 flags;
    u8 pad_00c[0xa2];
    u8 currentNode;
} ModelRenderState;

typedef struct CapturedNodeMatrix {
    u8 pad_000[0x1d4];
    int nodeId;
    u8 matrix[1];
} CapturedNodeMatrix;

typedef struct ModelRoot {
    u8 pad_000[0x2cc];
    int nodeId;
    u8 matrix[0x7c];
    CapturedNodeMatrix *secondaryCapture;
} ModelRoot;

typedef struct MovieContextState {
    u8 pad_000[0xb8];
    ModelRoot *modelRoot;
} MovieContextState;

extern MovieContextState *gMovieContextState_020bc4e0;
extern void CaptureGeometryMatrices_02019d00(void *matrix, int mode);

void ModelRenderCallbackKindFF_020c25cc(ModelRenderState *renderState)
{
    ModelRoot *modelRoot = gMovieContextState_020bc4e0->modelRoot;
    int nodeId = (renderState->flags & 0x10)
                     ? renderState->currentNode
                     : -1;
    CapturedNodeMatrix *secondaryCapture;

    if (nodeId == modelRoot->nodeId) {
        CaptureGeometryMatrices_02019d00(modelRoot->matrix, 0);
    }
    secondaryCapture = modelRoot->secondaryCapture;
    if (nodeId == secondaryCapture->nodeId) {
        CaptureGeometryMatrices_02019d00(secondaryCapture->matrix, 0);
    }
}
