//
// Created by Jeff Snyder on 1/7/26.
//

#ifndef COMPRESSORBMODULE_H
#define COMPRESSORBMODULE_H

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
    CompressorBEventWatchFlag,
    CompressorBInputGain,
    CompressorBIntensity,
    CompressorBSpeed,
    CompressorBOutputGain,
    CompressorBMix,
    CompressorBNumParams
} CompressorBModuleParams;



typedef struct _tCompressorBModule {
    ModuleHeader header;
    tCompressorVariMu compressor;
    float inputGain;
    float outputGain;
    float wet;
    float dry;
    tLookupTable* gainAmpTable;
    tMempool* mempool;
} _tCompressorBModule;

typedef _tCompressorBModule* tCompressorBModule;

//init module
void tCompressorBModule_init(void** const c, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tCompressorBModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tCompressorBModule_free(void** const c);

void tCompressorBModule_tick (tCompressorBModule const c);

// Modulatable setters
// void tEnvModule_setRate (tEnvModule const env, float rate);
void tCompressorBModule_setParameter(tCompressorBModule const c, int parameter_id, float input);
// Non-modulatable setters

void tCompressorBModule_setSampleRate(tCompressorBModule const c, float sr);

#endif //COMPRESSORBMODULE_H
