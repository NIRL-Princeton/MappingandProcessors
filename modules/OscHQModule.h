//
// Created by Joshua Warner on 6/13/24.
//

#ifndef OSCWITHSYNCMODULE_H
#define OSCWITHSYNCMODULE_H
#include "leaf.h"
#include "defs.h"
// #include "processor.h"
#include "leaf-mempool.h"
#include "leaf-oscillators.h"
#include "leaf-envelopes.h"

typedef enum {
    OscHQEventWatchFlag,
    OscHQMidiPitch,
    OscHQHarmonic,
    OscHQPitchOffset,
    OscHQPitchFine,
    OscHQFreqOffset,
    OscHQShapeParam,
    OscHQType,
    OscHQGainParam,
    OscHQSyncMode,
    OscHQAmp,
    OscHQOctave,
    OscHQNumParams
} OscHQParamID;



typedef enum {
    OscHQTypeSawSquare = 1,
    OscHQTypeSineTri = 2,
    OscHQTypeSaw = 4,
    OscHQTypePulse = 8,
    OscHQTypeSine = 16,
    OscHQTypeTri = 32
} FlagOscHQTypes;

typedef struct _tOscHQModule {
    ModuleHeader header;

    tMBSawPulse sawSquareOsc;
    tMBSineTri sineTriangleOsc;
    tMBSaw sawOsc;
    tMBPulse squareOsc;
    tCycle sineOsc;
    tMBTriangle triOsc;
    uint8_t oscType;

    float fine;
    float harmonicMultiplier;
    float pitchOffset;
    float freqOffset;
    float octaveOffset;
    float inputNote;
    float finalFreq;
    float amp;
    float gain;
    float sr;
    float invSr;
    float octave;
    int syncMode;
    float oscShape;
    uint8_t portaType;
    uint8_t counter;
    tMempool* mempool;
    tLookupTable* mtofTable;
    tLookupTable* gainAmpTable;
} _tOscHQModule;

typedef _tOscHQModule* tOscHQModule;

//init module
void tOscHQModule_init(void** const osc, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tOscHQModule_initToPool(void** const osc, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tOscHQModule_free(void** const osc);
void tOscHQModule_setParameter(tOscHQModule const osc, OscHQParamID param_type, float input);
// Modulatable setters
void tOscHQModule_setInputNote (tOscHQModule const osc, float inputNote);
void tOscHQModule_tick (tOscHQModule const osc);


// Non-modulatable setters
void tOscHQModule_setType (tOscHQModule const osc, int type);
void tOscHQModule_setShape (tOscHQModule const osc, float shape);
void tOscHQModule_setGlideOrigin (tOscHQModule const osc, float originNote);
void tOscHQModule_setGain (tOscHQModule const osc, float inputGain);
void tOscHQModule_onNoteOn (tOscHQModule const osc, float vel);
void tOscHQModule_setSampleRate (tOscHQModule const osc, float sr);


#endif //OSCWITHSYNCMODULE_H
