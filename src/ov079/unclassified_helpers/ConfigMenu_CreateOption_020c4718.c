#include "nitro/types.h"

typedef struct ConfigChoice {
    const void *name;
    const void *description;
} ConfigChoice;

typedef struct ConfigOption {
    u8 count;
    u8 value;
    u16 bitWidth : 2;
    u16 locked : 1;
    u16 bitIndex : 13;
    const void *label;
    ConfigChoice choices[1];
} ConfigOption;

extern ConfigOption *ConfigMenu_CreateOption_020c4718(void *messages, u16 labelIndex, s8 count, u16 spec);
extern void *NNSi_FndAllocFromDefaultHeap_0202a178(u32 size);
extern u32 ReadPackedBitField_0202d4c4(u32 *words, u32 bitOffset, u32 bitCount);
extern const void *GetPackedFileEntry_020ba2a8(void *messages, int index);
extern u8 *gSaveIoStateDataTail_0205fe0c;

ConfigOption *ConfigMenu_CreateOption_020c4718(void *messages, u16 labelIndex, s8 count, u16 spec)
{
    ConfigOption *option = NNSi_FndAllocFromDefaultHeap_0202a178(
        sizeof(ConfigOption) + (count - 1) * sizeof(ConfigChoice));
    int bitWidth;
    int bitIndex;
    u16 choice;

    option->count = count;
    bitIndex = spec & 0x1fff;
    bitWidth = spec >> 14;
    option->value = ReadPackedBitField_0202d4c4((u32 *)(gSaveIoStateDataTail_0205fe0c + 0x2878),
        (bitIndex / 32) * 32 + 32 - (bitIndex + bitWidth), bitWidth);
    option->bitWidth = bitWidth;
    option->locked = (spec >> 13) & 1;
    option->bitIndex = bitIndex;
    option->label = GetPackedFileEntry_020ba2a8(messages, labelIndex);
    choice = 0;
    if (count > 0) {
        int firstName = (u16)(labelIndex + 1);
        int firstDescription = firstName + count;
        do {
            option->choices[choice].name = GetPackedFileEntry_020ba2a8(messages, firstName + choice);
            option->choices[choice].description = GetPackedFileEntry_020ba2a8(messages, choice + firstDescription);
            choice++;
        } while (choice < count);
    }
    return option;
}
