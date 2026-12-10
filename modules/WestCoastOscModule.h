//
// Created by Matthew McWeeney on 8/3/26.
//

#ifndef ELECTORSYNTH_WESTCOASTOSCMODULE_H
#define ELECTORSYNTH_WESTCOASTOSCMODULE_H

#include "leaf.h"
#include "defs.h"
// #include "processor.h"
#include "leaf-mempool.h"
#include "leaf-oscillators.h"
#include "leaf-envelopes.h"
typedef enum {
    WCOscEventWatchFlag,
    WCOscHarmonic,
    WCOscPitchFine,
    WCOscPitch,
    WCOscTimbre,
    WCOscAmp,
    WCOscGain,
    WCOscNumParams
} WCOscParams;

typedef struct _tWCOscModule {
    ModuleHeader header;

    tNonlinearShaperOscillator theOsc;

    // float fine;
    // float harmonicMultiplier;
    // float pitchOffset;
    // float freqOffset;
    // tRamp pitchSmooth;
    // float octaveOffset;
    // float inputNote;
    // float finalFreq;
    float note;
    float pitchFine;
    float harmonicMultiplier;
    float shaperIndex;
    float gain;
    float amp;
    tLookupTable* gainAmpTable;
    tLookupTable* mtofTable;
    tLookupTable* shaperTable;
    float sr;
    float invSr;
    float testCheb[128];
    // int hStepped;
    // int pStepped;
    // int syncMode;
    //int portaType;

    tMempool* mempool;
} _tWCOscModule;

typedef _tWCOscModule* tWCOscModule;

//init module
void tWCOscModule_init(void** const osc, float* const params, float id, LEAF* const leaf);
void tWCOscModule_initToPool(void** const osc, float* const params, float id, tMempool** const mempool);
void tWCOscModule_free(void** const osc);
void tWCOscModule_setParameter(tWCOscModule const osc, WCOscParams param_type, float input);
// Modulatable setters
//void tWCOscModule_setInputNote (tWCOscModule const osc, float inputNote);
void tWCOscModule_tick (tWCOscModule const osc);


// Non-modulatable setters
void tWCOscModule_setSampleRate (tWCOscModule const osc, float sr);
//void tWCOscModule_setGlideOrigin (tWCOscModule const osc, float originNote);


#endif // ELECTORSYNTH_WESTCOASTOSCMODULE_H
