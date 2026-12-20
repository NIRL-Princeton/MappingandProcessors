//
// Created by Jeff Snyder on 1/7/26.
//

#ifndef DCBLOCKERMODULE_H
#define DCBLOCKERMODULE_H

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
    DCBlockerEventWatchFlag,
    DCBlockerInputGain,
    DCBlockerOutputGain,
    DCBlockerMix,
    DCBlockerNumParams
} DCBlockerModuleParams;



typedef struct _tDCBlockerModule {
    ModuleHeader header;
    float inputGain;
    float outputGain;
    float dry;
    float wet;
    tHighpass highpass;
    tLookupTable* gainAmpTable;
    tMempool* mempool;
} _tDCBlockerModule;

typedef _tDCBlockerModule* tDCBlockerModule;

//init module
void tDCBlockerModule_init(void** const c, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tDCBlockerModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tDCBlockerModule_free(void** const c);

void tDCBlockerModule_tick (tDCBlockerModule const c);

// Modulatable setters
// void tEnvModule_setRate (tEnvModule const env, float rate);
void tDCBlockerModule_setParameter(tDCBlockerModule const c, int parameter_id, float input);
// Non-modulatable setters

void tDCBlockerModule_setSampleRate(tDCBlockerModule const c, float sr);

#endif //DCBLOCKERMODULE_H
