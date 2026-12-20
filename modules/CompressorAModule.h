//
// Created by Jeff Snyder on 1/7/26.
//

#ifndef COMPRESSORAMODULE_H
#define COMPRESSORAMODULE_H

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
    CompressorAEventWatchFlag,
    CompressorAInputGain,
    CompressorAThreshold,
    CompressorARatio,
    CompressorAAttack,
    CompressorARelease,
    CompressorAOutputGain,
    CompressorAMix,
    CompressorANumParams
} CompressorAModuleParams;



typedef struct _tCompressorAModule {
    ModuleHeader header;
    tCompressorFast compressor;
    float inputGain;
    float outputGain;
    float wet;
    float dry;
    tLookupTable* gainAmpTable;
    tMempool* mempool;
} _tCompressorAModule;

typedef _tCompressorAModule* tCompressorAModule;

//init module
void tCompressorAModule_init(void** const c, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tCompressorAModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tCompressorAModule_free(void** const c);

void tCompressorAModule_tick (tCompressorAModule const c);

// Modulatable setters
// void tEnvModule_setRate (tEnvModule const env, float rate);
void tCompressorAModule_setParameter(tCompressorAModule const c, int parameter_id, float input);
// Non-modulatable setters

void tCompressorAModule_setSampleRate(tCompressorAModule const c, float sr);

#endif //COMPRESSORAMODULE_H
