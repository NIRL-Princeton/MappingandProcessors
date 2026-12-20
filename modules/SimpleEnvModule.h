//
// Created by Matthew McWeeney on 9/3/26.
//

#ifndef ELECTORSYNTH_SIMPLEENVMODULE_H
#define ELECTORSYNTH_SIMPLEENVMODULE_H

#pragma once
#include "leaf.h"
#include "defs.h"
// #include "processor.h"
#include "leaf-mempool.h"
#include "leaf-envelopes.h"


typedef enum {
    SimpEnvEventWatchFlag, //all of them need this
    SimpEnvVelocitySense,
    SimpEnvAttack,
    SimpEnvDecay,
    SimpEnvSustain,
    SimpEnvRelease,
    SimpEnvLeak,
    SimpEnvAttackShape,
    SimpEnvDecayShape,
    SimpEnvNumParams //all of them need this
} SimpEnvParams;



typedef struct _tSimpleEnvModule {
    ModuleHeader header;
    tADSRE theEnv;
    float velSense;
    tLookupTable* envTimeTable;
    tMempool* mempool;
} _tSimpleEnvModule;

typedef _tSimpleEnvModule* tSimpleEnvModule;

//init module
void tSimpleEnvModule_init(void** const env, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tSimpleEnvModule_initToPool(void** const env, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tSimpleEnvModule_free(void** const env);
void tSimpleEnvModule_tick (tSimpleEnvModule const env);

//note on action
void tSimpleEnvModule_onNoteOn(tSimpleEnvModule const env, float vel);

// Modulatable setters
void tSimpleEnvModule_setParameter(tSimpleEnvModule const env, int parameter_id, float input);

// Non-modulatable setters
void tSimpleEnvModule_setSampleRate (tSimpleEnvModule const env, float sr);

#endif // ELECTORSYNTH_SIMPLEENVMODULE_H
