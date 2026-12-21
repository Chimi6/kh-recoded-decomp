extern int OS_LockMutex(void *p);
extern int data_00003700;

int SNDi_LockMutex_020baf94(void) {
    return OS_LockMutex(&data_00003700);
}
