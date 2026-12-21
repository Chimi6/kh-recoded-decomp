extern void func_020737c4(int state);
extern int func_02011738(void *fn, void *arg);
extern void func_020737d4(int result);
extern void func_02073830(void);
extern int data_0207ea20;

int advance_wireless_task_step_020737f0(void) {
    int result;

    func_020737c4(3);
    result = func_02011738((void *)&func_02073830, &data_0207ea20);
    if (result == 2) {
        return 1;
    }
    func_020737d4(result);
    func_020737c4(9);
    return 0;
}
