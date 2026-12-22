extern void NNS_FndDestroyExpHeap_02013128(void *heap);

void DestroyHeapRecord_0202a168(void **record)
{
    NNS_FndDestroyExpHeap_02013128(*record);
}
