extern void *PXI_InitFifo(void *manager, int fileId);

void *PXI_Init_0204f00c(void *manager, int fileId) {
    return PXI_InitFifo(manager, fileId);
}
