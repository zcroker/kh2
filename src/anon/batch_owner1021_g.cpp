#include "../common/types.h"
// 001e7470: DMA kick (replaces the earlier whole-body asm in batch_w220.cpp). Built with -g.
extern "C" {
void dma_wait_and_send(u32 a);  // 0x001e7470: definition moved into src/anon/unit_001e0cb8.cpp
}
