//
// Created by Jeffrey Snyder on 7/9/24.
//


#include "CompressorBModule.h"

#include <assert.h>
#include "string.h"

void tCompressorBModule_init(void** const c, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tCompressorBModule_initToPool(c, params, id, &leaf->mempool, theTables);
}


void tCompressorBModule_free(void** const c)
{
    _tCompressorBModule* CompressorBModule = (_tCompressorBModule*) (*c);
    mpool_free((char*)CompressorBModule, CompressorBModule->mempool);
}
//tick function
void tCompressorBModule_tick (tCompressorBModule const c)
{
    const float input = c->header.inputs[0];
    c->header.inputs[0] = 0.0f;
    float sample = input;
    sample = sample * c->inputGain;
    sample = tCompressorVariMu_tick(&c->compressor, sample);
    sample = (sample * c->outputGain * c->wet) + (input * c->dry);
    c->header.outputs[0] = sample;

}

void tCompressorBModule_setParameter(tCompressorBModule const  c, int parameter_id, float input)
{
    switch (parameter_id)
    {
        case CompressorBEventWatchFlag:
        {
            // handled by onnoteon listener
            break;
        }

        case CompressorBInputGain:
        {

            c->inputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            //c->inputGain = input;

            break;
        }

        case CompressorBIntensity:
        {
            tCompressorVariMu_setIntensity(&c->compressor, input);
            break;
        }

        case CompressorBSpeed:
        {
            tCompressorVariMu_setSpeed(&c->compressor, input);
            break;
        }
        case CompressorBOutputGain:
        {
            c->outputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            break;
        }
        case CompressorBMix:
            c->wet = input;
            c->dry = 1.0f - input;
            break;
        default:
            break;
    }
}


void tCompressorBModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* m = *mempool;


	_tCompressorBModule* CompressorBModule = (_tCompressorBModule*) (*c = (_tCompressorBModule*) mpool_alloc (sizeof (_tCompressorBModule), m));
#ifndef __cplusplus
	memcpy(CompressorBModule->header.params, params, CompressorBNumParams*sizeof(float));
#endif

    CompressorBModule->mempool = m;
    tCompressorVariMu_init(CompressorBModule->mempool->leaf, &CompressorBModule->compressor);
    CompressorBModule->inputGain = 1.0f;
    CompressorBModule->outputGain = 1.0f;
    CompressorBModule->wet = 1.0f;
    CompressorBModule->dry = 0.0f;

    CompressorBModule->header.uniqueID = id;

    if (theTables->gainAmpTable == NULL)
    {
   	 tLookupTable_create(&CompressorBModule->mempool, &theTables->gainAmpTable);
   	 tLookupTable_init (CompressorBModule->mempool->leaf, theTables->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, GAIN_AMP_TABLE_SIZE);
    }
    CompressorBModule->gainAmpTable = theTables->gainAmpTable;
#ifndef __cplusplus
    for (int i = 0; i < CompressorBNumParams; i++)
    {
    	tCompressorBModule_setParameter(CompressorBModule, i, CompressorBModule->header.params[i]);

    }
#endif

    CompressorBModule->header.moduleType = ModuleTypeCompressorBModule;
}


void tCompressorBModule_setSampleRate(tCompressorBModule const c, float sr)
{
    tCompressorVariMu_setSampleRate(&c->compressor, sr);
}
