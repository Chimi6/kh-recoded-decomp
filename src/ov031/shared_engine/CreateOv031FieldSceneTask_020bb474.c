extern int InstantiateClass(void *desc, int arg);
extern int func_020bc784;
extern int data_020bc780;

int CreateOv031FieldSceneTask_020bb474(int arg) {
    return data_020bc780 = InstantiateClass(&func_020bc784, arg);
}
