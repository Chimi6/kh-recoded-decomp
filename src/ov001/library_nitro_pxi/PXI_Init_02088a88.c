extern void *PXI_InitFifo(const void *pWorld, int *px, int *py);

void *PXI_Init_02088a88(const void *pWorld, int *px, int *py) {
    return PXI_InitFifo(pWorld, px, py);
}
