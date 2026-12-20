//
// Created by Jeffrey Snyder on 7/9/24.
//


#include "CompressorAModule.h"

#include <assert.h>
#include "string.h"

void tCompressorAModule_init(void** const c, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tCompressorAModule_initToPool(c, params, id, &leaf->mempool, theTables);
}


void tCompressorAModule_free(void** const c)
{
    _tCompressorAModule* CompressorAModule = (_tCompressorAModule*) (*c);
    mpool_free((char*)CompressorAModule, CompressorAModule->mempool);
}
//tick function
void tCompressorAModule_tick (tCompressorAModule const c)
{
    const float input = c->header.inputs[0];
    c->header.inputs[0] = 0.0f;
    float sample = input * c->inputGain;
    sample = (tCompressorFast_tick(&c->compressor, sample) * c->outputGain * c->wet) + (input * (c->dry));
    c->header.outputs[0] = sample;

}

void tCompressorAModule_setParameter(tCompressorAModule const  c, int parameter_id, float input)
{
    switch (parameter_id)
    {
        case CompressorAEventWatchFlag:
        {
            // handled by onnoteon listener
            break;
        }

        case CompressorAInputGain:
        {
            c->inputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            break;
        }

        case CompressorAThreshold:
        {
            tCompressorFast_setThresh(&c->compressor,(1.0f - input) * -24.0f);
            break;
        }

        case CompressorARatio:
        {
            tCompressorFast_setRatio(&c->compressor, input * 12.0f + 1.0f);
            break;
        }

        case CompressorAAttack:
        {
            tCompressorFast_setAttack(&c->compressor, input * 1000.0f);
            break;
        }

        case CompressorARelease:
        {
            tCompressorFast_setRelease(&c->compressor, input * 1000.0f);
            break;
        }

        case CompressorAOutputGain:
        {
            c->outputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            break;
        }
        case CompressorAMix:
            c->wet = input;
            c->dry = 1.0f - input;
            break;
        default:
            break;
    }
}


void tCompressorAModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* m = *mempool;
	_tCompressorAModule* CompressorAModule = (_tCompressorAModule*) (*c = (_tCompressorAModule*) mpool_alloc (sizeof (_tCompressorAModule), m));
#ifndef __cplusplus
	memcpy(CompressorAModule->header.params, params, CompressorANumParams*sizeof(float));
#endif

    CompressorAModule->mempool = m;
    tCompressorFast_init   (CompressorAModule->mempool->leaf, &CompressorAModule->compressor);
    CompressorAModule->mempool = m;
    CompressorAModule->inputGain = 1.0f;
    CompressorAModule->outputGain = 1.0f;
    CompressorAModule->wet = 1.0f;
    CompressorAModule->dry = 0.0f;
    CompressorAModule->header.uniqueID = id;
    if (theTables->gainAmpTable == NULL)
    {
   	 tLookupTable_create(&CompressorAModule->mempool, &theTables->gainAmpTable);
   	 tLookupTable_init (CompressorAModule->mempool->leaf, theTables->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, GAIN_AMP_TABLE_SIZE);
    }
    CompressorAModule->gainAmpTable = theTables->gainAmpTable;
#ifndef __cplusplus
    for (int i = 0; i < CompressorANumParams; i++)
    {
    	tCompressorAModule_setParameter(CompressorAModule, i, CompressorAModule->header.params[i]);

    }
#endif

    CompressorAModule->header.moduleType = ModuleTypeCompressorAModule;
}


void tCompressorAModule_setSampleRate(tCompressorAModule const c, float sr)
{
    tCompressorFast_setSampleRate (&c->compressor, sr);
}
