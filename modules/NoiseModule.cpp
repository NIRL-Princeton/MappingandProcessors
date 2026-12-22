//
// Created by Matthew McWeeney on 7/9/26.
//

#include "NoiseModule.h"
#include "leaf-envelopes.h"
//#include <iostream>
#include "string.h"

void tNoiseModule_init(void** const noise, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{

    tNoiseModule_initToPool(noise, params, id, &leaf->mempool, theTables);
}

void tNoiseModule_setParameter(tNoiseModule const noise, const NosParams param_type, float input)
{
    switch (param_type) {


        case NoiseTilt:
            noise->tilt = (20.f * input) - 10.f;
            tTiltFilter_setTilt(&noise->theTilter, noise->tilt);
            break;
        case NoiseAmp:
            noise->amp = input;
            break;
        case NoiseGain:
            noise->gain = LEAF_interpolateTableLookupFunction(input,noise->gainAmpTable);;
            break;

        default:
            break;
    }
}

void tNoiseModule_initToPool(void** const noise, float* const param, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* m = *mempool;
    _tNoiseModule* NoiseModule = (_tNoiseModule*) (*noise = (_tNoiseModule*) mpool_alloc (sizeof (_tNoiseModule), m));

#ifndef __cplusplus
    memcpy(NoiseModule->header.params, param, NoiseNumParams*sizeof(float));
#endif __cplusplus
    NoiseModule->header.uniqueID = id;
    NoiseModule->mempool = m;
    NoiseModule->header.moduleType = ModuleTypeNoiseModule;


    tNoise_init(NoiseModule->mempool->leaf, &NoiseModule->theNoise, WhiteNoise);

    tTiltFilter_init(NoiseModule->mempool->leaf, &NoiseModule->theTilter, 1000.f);

    if (theTables->gainAmpTable == NULL)
       {
      	 tLookupTable_create(&NoiseModule->mempool, &theTables->gainAmpTable);
      	 tLookupTable_init (NoiseModule->mempool->leaf, theTables->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, GAIN_AMP_TABLE_SIZE);
       }
    NoiseModule->gainAmpTable = theTables->gainAmpTable;


#ifndef __cplusplus
    for (int i = 0; i < NoiseNumParams; i++)
    {
    	tNoiseModule_setParameter(NoiseModule, i, NoiseModule->header.params[i]);
    }
#endif
}

void tNoiseModule_free(void** const noise)
{
    _tNoiseModule* NoiseModule = (_tNoiseModule*) (*noise);

    mpool_free((char*)NoiseModule, NoiseModule->mempool);
}


// tick function
void tNoiseModule_tick (tNoiseModule const noise)
{
    //const float input = noise->header.summedInput + buffer[0];
    noise->header.inputs[0] = 0.0f;

   float out = tNoise_tick(&noise->theNoise);
    out = tTiltFilter_tick(&noise->theTilter, out) * noise->gain * noise->amp;
    noise->header.outputs[0] = out;
}

void tNoiseModule_setSampleRate (tNoiseModule const noise, float sr)
{
    tTiltFilter_setSampleRate(&noise->theTilter, sr);
}