#include "nitro/types.h"

typedef struct ViewerModel {
    u16 flags;
    u8 unknown002[0x104 - 2];
} ViewerModel;

typedef struct ModelViewer {
    void *modelData;
    int *modelRecords[40];
    void *sourceFile;
    ViewerModel models[5];
    int selectedEnemy;
} ModelViewer;

extern void attach_child_object_0202f500(ViewerModel *child, ViewerModel *parent, const char *jointName);
extern const char sOv099_Bip01Head_020c2884[];
extern const char sOv099_Bip01Spine1_020c2890[];
extern const char sOv099_LLink_020c28a0[];
extern const char sOv099_RLink_020c28a8[];
extern const char sOv099_Sword_020c28b0[];
extern const char sOv099_WeaponTg00_020c28b8[];
extern const char sOv099_RoHL_020c28c4[];
extern const char sOv099_RoHR_020c28cc[];
extern const char sOv099_Root_020c28d4[];

void AttachEnemyViewerModels_020c1b4c(ModelViewer *viewer, int selectedEnemy)
{
    switch (selectedEnemy) {
    case 11:
    case 32:
        break;
    case 1:
        attach_child_object_0202f500(&viewer->models[1], &viewer->models[0], sOv099_Bip01Head_020c2884);
        attach_child_object_0202f500(&viewer->models[2], &viewer->models[0], sOv099_Bip01Spine1_020c2890);
        break;
    case 6:
        attach_child_object_0202f500(&viewer->models[1], &viewer->models[0], sOv099_LLink_020c28a0);
        attach_child_object_0202f500(&viewer->models[2], &viewer->models[0], sOv099_RLink_020c28a8);
        break;
    case 35:
        attach_child_object_0202f500(&viewer->models[1], &viewer->models[0], sOv099_Sword_020c28b0);
        break;
    case 33:
        attach_child_object_0202f500(&viewer->models[1], &viewer->models[0], sOv099_Bip01Head_020c2884);
        attach_child_object_0202f500(&viewer->models[2], &viewer->models[0], sOv099_Bip01Spine1_020c2890);
        break;
    case 34:
        attach_child_object_0202f500(&viewer->models[1], &viewer->models[0], sOv099_WeaponTg00_020c28b8);
        break;
    case 37:
        attach_child_object_0202f500(&viewer->models[1], &viewer->models[0], sOv099_RoHL_020c28c4);
        attach_child_object_0202f500(&viewer->models[2], &viewer->models[0], sOv099_RoHR_020c28cc);
        break;
    case 12:
        attach_child_object_0202f500(&viewer->models[1], &viewer->models[0], sOv099_Root_020c28d4);
        break;
    case 13:
        attach_child_object_0202f500(&viewer->models[1], &viewer->models[0], sOv099_Bip01Head_020c2884);
        {
            ViewerModel *models = viewer->models;
            models[1].flags |= 8;
        }
        break;
    }
}
