//
// Created by Joshua Warner on 6/13/24.
//

#ifndef LFOMODULE_H
#define LFOMODULE_H

#include "leaf.h"
#include "defs.h"
// #include "processor.h"
#include "leaf-mempool.h"
#include "leaf-oscillators.h"
#include "leaf-envelopes.h"

//typedef void (*tFreqSetFunc)(void*, float);
typedef enum {
    LFOEventWatchFlag,
    LFORateParam,
    LFOShapeParam,
    LFOPhaseParam,
    LFOType,//non modulatable
    LFOLowOrHighParam,
    LFOSyncNoteOnParam,
    LFONumParams
} LFOParams;

typedef enum {
    LFOTypeSineTri,
    LFOTypeSawSquare,
    LFOTypeSine,
    LFOTypeTri,
    LFOTypeSawUp,
    LFOTypeSawDown,
    LFOTypeSquare,
    LFONumTypes
} LFOTypes;

typedef struct _tLFOModule {
    ModuleHeader header;
    tSineTriLFO sineTriLFO;
    tSawSquareLFO sawSquareLFO;
    tCycle sineLFO;
    tTriLFO triLFO;
    tIntPhasor sawLFO;
    tSquareLFO squareLFO;
    float lowOrHigh;
    uint32_t lfo_type;

    //tSetter setterFunctions[MAX_NUM_PARAMS]; // Array containing setter functions

    tLookupTable* table;

    float inputRate;
    float rate;
    //tSetter freqSetter;
    //tTickFuncReturningFloat lfoTicker;

    float phase;
    //tSetter phaseSetter;
    uint8_t counter;

    float shape;
    tSlopeRamp shapeSmoother;
    //tSetter shapeSetter;

    uint8_t syncNoteOn;

   tMempool* mempool;
} _tLFOModule;

typedef _tLFOModule* tLFOModule;

//init module
void tLFOModule_init(void** const lfo, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tLFOModule_initToPool(void** const lfo, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tLFOModule_free(void** const lfo);

//note on action
//void tLFOModule_onNoteOn(tLFOModule const lfo, float pitch, float velocity);
void tLFOModule_onNoteOn(tLFOModule const lfo, float vel);

// Modulatable setters
void tLFOModule_setRate (tLFOModule const lfo, float rate);
void tLFOModule_setType(tLFOModule const lfo, int type);
void tLFOModule_setShape(tLFOModule const lfo, float shape);
void tLFOModule_setPhase(tLFOModule const lfo, float phase);

void tLFOModule_setParameter(tLFOModule const, int param_type, float input);

// Non-modulatable setters
//void tLFOModule_setRateTableLocationAndSize (tLFOModule const lfo, float* tableAddress, uint32_t size);
void tLFOModule_setSampleRate (tLFOModule const lfo, float sr);

void tLFOModule_tick (tLFOModule const lfo);
#endif //LFOMODULE_H
