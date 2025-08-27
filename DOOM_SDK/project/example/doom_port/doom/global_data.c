#include <stdlib.h>
#include "global_data.h"
#include "stdio.h"
#include "stdint.h"

#include "z_zone.h"

#include "driver/chip/psram/psram.h"
#include "sys/dma_heap.h"

globals_t* _g = NULL;

void InitGlobals()
{
    _g = dma_malloc(sizeof(globals_t), DMAHEAP_PSRAM);

    memset(_g, 0, sizeof(globals_t));

    #include "global_init.h"
}
