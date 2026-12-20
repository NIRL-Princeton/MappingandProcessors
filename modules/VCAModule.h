//
// Created by Joshua Warner on 6/13/24.
//
#ifndef VCAMODULE_H
#define VCAMODULE_H

#include "leaf.h"
#include "defs.h"
#include "leaf-mempool.h"
#include "leaf-envelopes.h"


typedef enum {
    VCAEventWatchFlag,
    VCAOffset,
    VCAAmp,
    VCAGain,
    VCARouting,
    VCAAudioInput,
    VCANumParams
} VCAParams;


typedef struct _tVCAModule {
    ModuleHeader header;
    float gain;
    float amp;
    float external_offset;
    float audioInput;
    tLookupTable* gainAmpTable;

    tMempool* mempool;
} _tVCAModule;

typedef _tVCAModule* tVCAModule;

//init module
void tVCAModule_init(void** const VCA, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tVCAModule_initToPool(void** const VCA, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tVCAModule_free(void** const VCA);

// tick
void tVCAModule_tick (tVCAModule const VCA);

void tVCAModule_setParameter(tVCAModule const VCA, VCAParams param_type, float input);
void tVCAModule_setSampleRate (tVCAModule const osc, float sr);

// Non-modulatable setters



#endif //VCAMODULE_H
