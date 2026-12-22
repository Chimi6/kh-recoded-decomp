extern int InstantiateClass(void *desc, int arg);
extern int data_020be934;
extern int data_020be920;

int CreateResultsScreenTask_020bddf0(int arg) {
    return data_020be920 = InstantiateClass(&data_020be934, arg);
}
