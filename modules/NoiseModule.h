//
// Created by Matthew McWeeney on 7/9/26.
//

#ifndef ELECTORSYNTH_NOISEMODULE_H
#define ELECTORSYNTH_NOISEMODULE_H
#include "leaf.h"
#include "defs.h"
#include "leaf-mempool.h"
#include "leaf-oscillators.h"
#include "leaf-filters.h"
#include "leaf-envelopes.h"

typedef enum
{
    NoiseEventWatchFlag,
    NoiseGain,
    NoiseTilt,
    NoisePeakGain,
    NoiseFreqKnob,
    NoisePeakBandwidth,
    NoiseKeyFollow,
    NoiseGlide,
    NoisePortaType,
    NoiseMIDIPitch,
	NoiseNumParams,

} NosParams;

typedef struct _tNoiseModule
{
    ModuleHeader header;

    tNoise theNoise;

    // float* dbTableAddress;
    // uint32_t dbTableScalar;
    // float dbTableOffset;
    // float dbTableSizeMinusOne;

    //float* mtofTable;

    float gain;
    float tilt;
    float peakGain;
    float peakBandwidth;

    float inputMIDINote; // raw MIDI input from keyboard
    float inputFreq; // inputMIDINote converted to frequency (hz)
    float keyFollow;
    float freqKnob; // raw input 0->1 from cutoff knob
    float cutoffFreq; // freqKnob converted to frequency (hz)
    float peakFreq; // final frequency sent to tVZFilterBell (hz)
    float glide;
    float portaType;
    tRamp pitchSmoother;

    float sr;
    float invSr;
    tTiltFilter theTilter;
    tVZFilterBell theBellter;

    tMempool* mempool;

    tLookupTable* mtofTable;
    tLookupTable* filtFreqTable;
    tLookupTable* gainAmpTable;
} _tNoiseModule;

typedef _tNoiseModule* tNoiseModule;

//init module
void tNoiseModule_init(void** const noise, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tNoiseModule_initToPool(void** const noise, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tNoiseModule_free(void** const noise);
void tNoiseModule_setParameter(tNoiseModule const noise, NosParams param_type,float input);
// Modulatable setters
void tNoiseModule_tick (tNoiseModule const noise);
void tNoiseModule_setPeakFreq(tNoiseModule const noise, float inputFreq);

// Non-modulatable setters
void tNoiseModule_setSampleRate (tNoiseModule const noise, float sr);
void tNoiseModule_setGlideOrigin (tNoiseModule const noise, float originNote);
void tNoiseModule_setInputNote (tNoiseModule const noise, float inputNote);


// void tNoiseModule_setMTOFTableLocation (tNoiseModule const noise, float* tableAddress);
// void tNoiseModule_setDBtoATableLocation (tNoiseModule const noise, float* tableAddress, uint32_t tableSize);
// float dbToATableLookupFunctionNos(float const in, float const sizeMinusOne, float* const tableAddress);

#endif // ELECTORSYNTH_NOISEMODULE_H
