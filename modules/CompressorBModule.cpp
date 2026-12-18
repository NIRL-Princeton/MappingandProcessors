//
// Created by Jeffrey Snyder on 7/9/24.
//


#include "CompressorBModule.h"

#include <assert.h>
#include "string.h"

void tCompressorBModule_init(void** const c, float* params, float id, LEAF* const leaf)
{
    tCompressorBModule_initToPool(c, params, id, &leaf->mempool);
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


    sample = sample * 5.0f * c->inputGain;
    sample = sample + c->offset;

    sample = tanhf(sample);

    /*
    if (sample <= -1.0f)
    {
        sample = -1.0f;
    } else if (sample >= 1.0f)
    {
        sample = 1.0f;
    }
    {
        sample = 1.5f * (sample) - (((sample * sample * sample))* 0.3333333f);
        sample = sample * c->shapeDivider;
    }
*/
    sample = (tHighpass_tick(&c->highpass, sample) * c->outputGain * c->mix) + (input * (1.0f-c->mix));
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

        case CompressorBOffset:
        {
            //c->offset = input;
            c->offset = input * 2.0f - 1.0f;
            break;
        }

        case CompressorBShape:
        {
            float shape = (input * .99f) + 0.01f;
            //c->shapeDivider = 1.0f / (shape - ((shape*shape*shape) * 0.3333333f));
            c->shapeDivider =  1.0f / (shape - ((shape*shape*shape) * 0.3333333f));
            break;
        }
        case CompressorBOutputGain:
        {
            c->outputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            break;
        }
        case CompressorBMix:
            c->mix = input;
            break;
        default:
            break;
    }
}


void tCompressorBModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool)
{
    tMempool* m = *mempool;


	_tCompressorBModule* CompressorBModule = (_tCompressorBModule*) (*c = (_tCompressorBModule*) mpool_alloc (sizeof (_tCompressorBModule), m));
#ifndef __cplusplus
	memcpy(CompressorBModule->header.params, params, CompressorBNumParams*sizeof(float));
#endif

    CompressorBModule->mempool = m;
    tHighpass_init   (CompressorBModule->mempool->leaf, &CompressorBModule->highpass, 20.0f);
    CompressorBModule->mempool = m;
    CompressorBModule->inputGain = 1.0f;
    CompressorBModule->outputGain = 1.0f;
    CompressorBModule->offset = 0.0f;
    CompressorBModule->shapeDivider = 1.0f;

    CompressorBModule->header.uniqueID = id;

    if (CompressorBModule->mempool->leaf->gainAmpTable == NULL)
    {
   	 tLookupTable_create(&CompressorBModule->mempool, &CompressorBModule->mempool->leaf->gainAmpTable);
   	 tLookupTable_init (CompressorBModule->mempool->leaf, CompressorBModule->mempool->leaf->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, 2048);
    }
    CompressorBModule->gainAmpTable = CompressorBModule->mempool->leaf->gainAmpTable;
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
    ;
}
