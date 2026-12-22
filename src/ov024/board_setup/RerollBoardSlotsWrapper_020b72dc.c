typedef struct Ov024Board Ov024Board;

extern void RerollBoardSlots_020b5f0c(Ov024Board *board);

void RerollBoardSlotsWrapper_020b72dc(Ov024Board *board)
{
    RerollBoardSlots_020b5f0c(board);
}
