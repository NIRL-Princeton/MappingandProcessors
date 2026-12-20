//
// Created by Matthew McWeeney on 8/3/26.
//

#ifndef ELECTORSYNTH_SINEMODULE_H
#define ELECTORSYNTH_SINEMODULE_H

#include "leaf.h"
#include "defs.h"
// #include "processor.h"
#include "leaf-mempool.h"
#include "leaf-oscillators.h"
#include "leaf-envelopes.h"
typedef enum {
    SineEventWatchFlag,
    SineHarmonic,
    SinePitchFine,
    SinePitch,
    SineFreqOffset,
    SineAmp,
    SineGain,
    SineNumParams
} SineParams;

typedef struct _tSineModule {
    ModuleHeader header;

    tCycle theSine;
    float note;
    float pitchFine;
    float harmonicMultiplier;
    float gain;
    float freqOffset;
    float finalFreq;
    float amp;
    tLookupTable* gainAmpTable;
    tLookupTable* mtofTable;
    float sr;
    float invSr;

    tMempool* mempool;
} _tSineModule;

typedef _tSineModule* tSineModule;

//init module
void tSineModule_init(void** const osc, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tSineModule_initToPool(void** const osc, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tSineModule_free(void** const osc);
void tSineModule_setParameter(tSineModule const osc, SineParams param_type, float input);
// Modulatable setters
//void tSineModule_setInputNote (tSineModule const osc, float inputNote);
void tSineModule_tick (tSineModule const osc);


// Non-modulatable setters
void tSineModule_setMTOFTableLocation (tSineModule const osc, float* tableAddress);
void tSineModule_setSampleRate (tSineModule const osc, float sr);
//void tSineModule_setGlideOrigin (tSineModule const osc, float originNote);


#endif // ELECTORSYNTH_SINEMODULE_H
