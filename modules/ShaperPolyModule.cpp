//
// Created by Jeffrey Snyder on 7/9/24.
//


#include "ShaperPolyModule.h"

#include <assert.h>
#include "string.h"

void tShaperPolyModule_init(void** const c, float* params, float id, LEAF* const leaf)
{
    tShaperPolyModule_initToPool(c, params, id, &leaf->mempool);
}


void tShaperPolyModule_free(void** const c)
{
    _tShaperPolyModule* ShaperPolyModule = (_tShaperPolyModule*) (*c);
    mpool_free((char*)ShaperPolyModule, ShaperPolyModule->mempool);
}
//tick function
void tShaperPolyModule_tick (tShaperPolyModule const c)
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

void tShaperPolyModule_setParameter(tShaperPolyModule const  c, int parameter_id, float input)
{
    switch (parameter_id)
    {
        case ShaperPolyEventWatchFlag:
        {
            // handled by onnoteon listener
            break;
        }

        case ShaperPolyInputGain:
        {

            c->inputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            //c->inputGain = input;

            break;
        }

        case ShaperPolyOffset:
        {
            //c->offset = input;
            c->offset = input * 2.0f - 1.0f;
            break;
        }

        case ShaperPolyShape:
        {
            float shape = (input * .99f) + 0.01f;
            //c->shapeDivider = 1.0f / (shape - ((shape*shape*shape) * 0.3333333f));
            c->shapeDivider =  1.0f / (shape - ((shape*shape*shape) * 0.3333333f));
            break;
        }
        case ShaperPolyOutputGain:
        {
            c->outputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            break;
        }
        case ShaperPolyMix:
            c->mix = input;
            break;
        default:
            break;
    }
}


void tShaperPolyModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool)
{
    tMempool* m = *mempool;


	_tShaperPolyModule* ShaperPolyModule = (_tShaperPolyModule*) (*c = (_tShaperPolyModule*) mpool_alloc (sizeof (_tShaperPolyModule), m));
#ifndef __cplusplus
	memcpy(ShaperPolyModule->header.params, params, ShaperPolyNumParams*sizeof(float));
#endif

    ShaperPolyModule->mempool = m;
    tHighpass_init   (ShaperPolyModule->mempool->leaf, &ShaperPolyModule->highpass, 20.0f);
    ShaperPolyModule->mempool = m;
    ShaperPolyModule->inputGain = 1.0f;
    ShaperPolyModule->outputGain = 1.0f;
    ShaperPolyModule->offset = 0.0f;
    ShaperPolyModule->shapeDivider = 1.0f;

    ShaperPolyModule->header.uniqueID = id;

    if (ShaperPolyModule->mempool->leaf->gainAmpTable == NULL)
    {
   	 tLookupTable_create(&ShaperPolyModule->mempool, &ShaperPolyModule->mempool->leaf->gainAmpTable);
   	 tLookupTable_init (ShaperPolyModule->mempool->leaf, ShaperPolyModule->mempool->leaf->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, 2048);
    }
    ShaperPolyModule->gainAmpTable = ShaperPolyModule->mempool->leaf->gainAmpTable;
#ifndef __cplusplus
    for (int i = 0; i < ShaperPolyNumParams; i++)
    {
    	tShaperPolyModule_setParameter(ShaperPolyModule, i, ShaperPolyModule->header.params[i]);

    }
#endif

    ShaperPolyModule->header.moduleType = ModuleTypeShaperPolyModule;
}


void tShaperPolyModule_setSampleRate(tShaperPolyModule const c, float sr)
{
    ;
}
