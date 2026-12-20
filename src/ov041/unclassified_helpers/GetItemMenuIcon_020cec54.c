#include "nitro/types.h"

int GetItemMenuIcon_020cec54(int itemId)
{
    switch (itemId) {
    case 0xe7:
        return 0xe1;
    case 0xe8:
        return 0xe2;
    case 0xe9:
    case 0xea:
        return 0xe3;
    }
    return itemId;
}
