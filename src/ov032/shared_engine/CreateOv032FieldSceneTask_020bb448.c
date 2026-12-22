extern int InstantiateClass(void *desc, int arg);
extern int data_020bffc4;
extern int data_020bffc0;

int CreateOv032FieldSceneTask_020bb448(int arg) {
    return data_020bffc0 = InstantiateClass(&data_020bffc4, arg);
}
