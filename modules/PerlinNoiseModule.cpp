//
// Created by Matthew McWeeney on 7/15/26.
//

#include "PerlinNoiseModule.h"
//#include <cstdio>
#include "string.h"

void tPerlNoiseModule_init(void** const perlNoise, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tPerlNoiseModule_initToPool(perlNoise, params, id, &leaf->mempool, theTables);
}

void tPerlNoiseModule_setParameter(tPerlNoiseModule const perlNoise, const PerlNosParams param_type, float input)
{
    switch (param_type) {
        case PerlNoiseAmp:
            tSlopeRamp_setDest(&perlNoise->gainSmoother, input * 5.f);
            break;
        case PerlNoiseRate:
            perlNoise->inputRateHz = input;
            tPerlNoiseModule_setRate (perlNoise, perlNoise->lfoRateTable->table[(int)roundf(input * (LFO_RATE_TABLE_SIZE-1))]);
            break;
        case PerlNoiseEnergy:
            tPerlNoiseModule_setEnergy(perlNoise, input);
            break;
        default:
            break;
    }
}

void tPerlNoiseModule_initToPool(void** const perlNoise, float* const param, float id, tMempool** const mempool, LeafModuleTableCollection* theTables   )
{
    tMempool* m = *mempool;
    _tPerlNoiseModule* PerlNoiseModule = (_tPerlNoiseModule*) (*perlNoise = (_tPerlNoiseModule*) mpool_alloc (sizeof (_tPerlNoiseModule), m));

    #ifndef __cplusplus
    memcpy(PerlNoiseModule->header.params, param, PerlNoiseNumParams*sizeof(float));
    #endif __cplusplus
    PerlNoiseModule->header.uniqueID = id;
    PerlNoiseModule->mempool = m;
    if (theTables->lfoRateTable == NULL)
    {
        tLookupTable_create(&PerlNoiseModule->mempool, &theTables->lfoRateTable);
        tLookupTable_init(PerlNoiseModule->mempool->leaf,theTables->lfoRateTable, 0.f, 30.f, 2.f,LFO_RATE_TABLE_SIZE);
    }
    PerlNoiseModule->lfoRateTable = theTables->lfoRateTable;



    //tPerlinNoise_create (&PerlNoiseModule->mempool, &PerlNoiseModule->thePerlNoise);
    tPerlinNoise_init (PerlNoiseModule->mempool->leaf, &PerlNoiseModule->thePerlNoise, 4.f, .5f);
    //tSlopeRamp_create(&PerlNoiseModule->mempool, &PerlNoiseModule->gainSmoother);
    tSlopeRamp_init (PerlNoiseModule->mempool->leaf, &PerlNoiseModule->gainSmoother, SMOOTH_SLOPE_MULTIPLIER, 0.5f);

    PerlNoiseModule->header.moduleType = ModuleTypePerlNoiseModule;

    #ifndef __cplusplus
    for (int i = 0; i < PerlNoiseNumParams; i++)
    {
        tPerlNoiseModule_setParameter(PerlNoiseModule, i, PerlNoiseModule->header.params[i]);

    }
    #endif

}

void tPerlNoiseModule_free(void** const perlNoise)
{
    _tPerlNoiseModule* PerlNoiseModule = (_tPerlNoiseModule*) (*perlNoise);
    // tSlopeRamp_free(&PerlNoiseModule->gainSmoother);
    // tPerlinNoise_free(&PerlNoiseModule->thePerlNoise);
    mpool_free((char*)PerlNoiseModule, PerlNoiseModule->mempool);
}

// tick function
void tPerlNoiseModule_tick (tPerlNoiseModule const perlNoise)
{
    //const float input = noise->header.summedInput + buffer[0];
    perlNoise->header.inputs[0] = 0.0f;
    tPerlNoiseModule_setAmp(perlNoise, tSlopeRamp_tick(&perlNoise->gainSmoother));

    perlNoise->header.outputs[0] = tPerlinNoise_tick(&perlNoise->thePerlNoise) * perlNoise->amp;
    //float output = tPerlinNoise_tick(perlNoise->thePerlNoise) * perlNoise->gain;
    //perlNoise->header.outputs[0] = output;
    //printf("%f,", output);
}

void tPerlNoiseModule_setRate(tPerlNoiseModule const perlNoise, float rate)
{
    perlNoise->rateHz = rate;
    tPerlinNoise_setRate(&perlNoise->thePerlNoise, 1000.f/rate);
}

void tPerlNoiseModule_setEnergy(tPerlNoiseModule const perlNoise, float energy)
{
    perlNoise->energy = energy;
    tPerlinNoise_setEnergy(&perlNoise->thePerlNoise, energy);
}

void tPerlNoiseModule_setAmp (tPerlNoiseModule const perlNoise, float amp)
{
    perlNoise->amp = amp;
}

void tPerlinNoiseModule_setSampleRate (tPerlNoiseModule const perlNoise, float sr)
{
    tSlopeRamp_setSampleRate(&perlNoise->gainSmoother, sr);
    tPerlinNoise_setSampleRate(&perlNoise->thePerlNoise, sr);
}