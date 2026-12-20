//
// Created by Jeff Snyder on 1/7/26.
//

#ifndef MACKIEMODULE_H
#define MACKIEMODULE_H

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
    MackieEventWatchFlag,
    MackieInputGain,
    MackieOffset,
    MackieHigh,
    MackieLow,
    MackieOutputGain,
    MackieMix,
    MackieNumParams
} MackieModuleParams;



typedef struct _tMackieModule {
    ModuleHeader header;
    tMackieEQ mackie;
    float offset;
    float outputGain;
    float wet;
    float dry;

    tLookupTable* gainAmpTable;

    tMempool* mempool;
} _tMackieModule;

typedef _tMackieModule* tMackieModule;

//init module
void tMackieModule_init(void** const c, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tMackieModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tMackieModule_free(void** const c);

void tMackieModule_tick (tMackieModule const c);

// Modulatable setters
// void tEnvModule_setRate (tEnvModule const env, float rate);
void tMackieModule_setParameter(tMackieModule const c, int parameter_id, float input);
// Non-modulatable setters

void tMackieModule_setSampleRate(tMackieModule const c, float sr);

#endif //MACKIEMODULE_H
