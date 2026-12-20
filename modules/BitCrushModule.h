//
// Created by Jeff Snyder on 1/7/26.
//

#ifndef BITCRUSHMODULE_H
#define BITCRUSHMODULE_H

//
// Created by Jeffrey Snyder on 7/9/24.
//

#include "leaf.h"
#include "defs.h"
// #include "processor.h"
#include "leaf-mempool.h"
#include "leaf-filters.h"
#include "leaf-envelopes.h"




typedef enum {
    BitCrushEventWatchFlag,
    BitCrushInputGain,
    BitCrushOffset,
    BitCrushQuality,
    BitCrushSamplingRatio,
    BitCrushRounding,
    BitCrushOperation,
    BitCrushOutputGain,
    BitCrushMix,
    BitCrushNumParams
} BitCrushModuleParams;



typedef struct _tBitCrushModule {
    ModuleHeader header;
    tCrusher crusher;
    float wet;
    float dry;
    float inputGain;
    float outputGain;
    float offset;

    tLookupTable* gainAmpTable;

    tMempool* mempool;
} _tBitCrushModule;

typedef _tBitCrushModule* tBitCrushModule;

//init module
void tBitCrushModule_init(void** const c, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tBitCrushModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tBitCrushModule_free(void** const c);

void tBitCrushModule_tick (tBitCrushModule const c);

// Modulatable setters
// void tEnvModule_setRate (tEnvModule const env, float rate);
void tBitCrushModule_setParameter(tBitCrushModule const c, int parameter_id, float input);
// Non-modulatable setters

void tBitCrushModule_setSampleRate(tBitCrushModule const c, float sr);

#endif //BITCRUSHMODULE_H
