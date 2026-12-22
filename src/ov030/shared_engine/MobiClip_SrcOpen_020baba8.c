extern int InstantiateClass(void *desc, int arg);
extern int data_020bcf84;
extern int data_020bcf80;

int MobiClip_SrcOpen_020baba8(int arg) {
    return data_020bcf80 = InstantiateClass(&data_020bcf84, arg);
}
