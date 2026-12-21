#include "nitro/types.h"

extern u32 data_ov039_020bea00;
extern u32 func_ov039_020bae84(BOOL enable);

void func_ov039_020bc018(u32 value) {
  func_ov039_020bae84(value);
  *(u32 *)(data_ov039_020bea00 + 0xca10) = value;
}
