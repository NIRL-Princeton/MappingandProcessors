//
// Created by Jeff Snyder on 1/7/26.
//

#ifndef SHAPERPOLYMODULE_H
#define SHAPERPOLYMODULE_H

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
    ShaperPolyEventWatchFlag,
    ShaperPolyInputGain,
    ShaperPolyOffset,
    ShaperPolyOutputGain,
    ShaperPolyMix,
    ShaperPolyNumParams
} ShaperPolyModuleParams;



typedef struct _tShaperPolyModule {
    ModuleHeader header;
    float inputGain;
    float outputGain;
    float offset;
    float wet;
    float dry;
    tHighpass highpass;

    tLookupTable* gainAmpTable;

    tMempool* mempool;
} _tShaperPolyModule;

typedef _tShaperPolyModule* tShaperPolyModule;

//init module
void tShaperPolyModule_init(void** const c, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tShaperPolyModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tShaperPolyModule_free(void** const c);

void tShaperPolyModule_tick (tShaperPolyModule const c);

// Modulatable setters
// void tEnvModule_setRate (tEnvModule const env, float rate);
void tShaperPolyModule_setParameter(tShaperPolyModule const c, int parameter_id, float input);
// Non-modulatable setters

void tShaperPolyModule_setSampleRate(tShaperPolyModule const c, float sr);

#endif //SHAPERPOLYMODULE_H
