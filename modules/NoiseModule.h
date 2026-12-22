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
    NoiseTilt,
    NoiseAmp,
    NoiseGain,
	NoiseNumParams,

} NosParams;

typedef struct _tNoiseModule
{
    ModuleHeader header;

    tNoise theNoise;
    float amp;
    float gain;
    float tilt;

    float sr;
    float invSr;
    tTiltFilter theTilter;

    tMempool* mempool;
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

// Non-modulatable setters
void tNoiseModule_setSampleRate (tNoiseModule const noise, float sr);


// void tNoiseModule_setMTOFTableLocation (tNoiseModule const noise, float* tableAddress);
// void tNoiseModule_setDBtoATableLocation (tNoiseModule const noise, float* tableAddress, uint32_t tableSize);
// float dbToATableLookupFunctionNos(float const in, float const sizeMinusOne, float* const tableAddress);

#endif // ELECTORSYNTH_NOISEMODULE_H
