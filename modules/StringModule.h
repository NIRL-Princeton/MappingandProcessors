//
// Created by Davis Polito on 4/29/25.
//

#ifndef STRINGMODULE_H
#define STRINGMODULE_H
#include "defs.h"
#include "leaf-mempool.h"
#include "leaf-physical.h"
#include "leaf.h"

typedef enum {
    StringEventWatchFlag,
    StringDampFreq,
    StringFreqOffset,
    StringDecay,
    StringTargetLevel,
    StringLevelSmooth,
    StringLevelStrength,
    StringPickupPoint,
    StringLevelMode,
    StringRippleGain,
    StringRippleDelay,
    StringPluckPosition,
    StringOctave,
    StringMIDIPitch,
    StringNumParams
} StringModuleParams;

typedef struct _tStringModule {
    ModuleHeader header;
    tSimpleLivingString3* theString;
    float octave;
    float freqOffset;
    uint8_t lsDecay;
    float decayIn;
    float slidePosition;
    float prevSlidePosition;
    float slideChange;
    float pluckPosition;
    float inputNote;
    float slideNoiseAmount;
    tExpSmooth barMovementSmoother;
    tExpSmooth barSlideSmoother;
    tEnvelopeFollower barNoiseSmoother;
    tVZFilter noiseFilter;
    tNoise noise;
    tPickupNonLinearity pu;
    tMempool* mempool;

} _tStringModule;

typedef _tStringModule* tStringModule;
void tStringModule_tick (tStringModule const filt);
//init module
void tStringModule_init(void** const module, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tStringModule_initToPool(void** const module, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tStringModule_free(void** const env);
//init processors
// Non-modulatable setters for tStringModule
void tStringModule_setParameter(tStringModule const s, StringModuleParams param, float input);
void tStringModule_setSlidePosition(tStringModule const s, float input);
void tStringModule_onNoteOn(tStringModule const s, float velocity);
void tStringModule_onNoteOn(tStringModule const env, float vel);
void tStringModule_setSampleRate (tStringModule const s, float sr);
#endif //STRINGMODULE_H
