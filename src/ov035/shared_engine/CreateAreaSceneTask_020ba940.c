extern int InstantiateClass(void *desc, int arg);
extern int func_020bc464;
extern int data_020bc460;

int CreateAreaSceneTask_020ba940(int arg) {
    return data_020bc460 = InstantiateClass(&func_020bc464, arg);
}
