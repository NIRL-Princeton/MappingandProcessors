//
// Created by Jeffrey Snyder on 7/9/24.
//


#include "MackieModule.h"

#include <assert.h>
#include "string.h"

void tMackieModule_init(void** const c, float* params, float id, LEAF* const leaf)
{
    tMackieModule_initToPool(c, params, id, &leaf->mempool);
}


void tMackieModule_free(void** const c)
{
    _tMackieModule* MackieModule = (_tMackieModule*) (*c);
    mpool_free((char*)MackieModule, MackieModule->mempool);
}
//tick function
void tMackieModule_tick (tMackieModule const c)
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

void tMackieModule_setParameter(tMackieModule const  c, int parameter_id, float input)
{
    switch (parameter_id)
    {
        case MackieEventWatchFlag:
        {
            // handled by onnoteon listener
            break;
        }

        case MackieInputGain:
        {

            c->inputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            //c->inputGain = input;

            break;
        }

        case MackieOffset:
        {
            //c->offset = input;
            c->offset = input * 2.0f - 1.0f;
            break;
        }

        case MackieShape:
        {
            float shape = (input * .99f) + 0.01f;
            //c->shapeDivider = 1.0f / (shape - ((shape*shape*shape) * 0.3333333f));
            c->shapeDivider =  1.0f / (shape - ((shape*shape*shape) * 0.3333333f));
            break;
        }
        case MackieOutputGain:
        {
            c->outputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            break;
        }
        case MackieMix:
            c->mix = input;
            break;
        default:
            break;
    }
}


void tMackieModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool)
{
    tMempool* m = *mempool;


	_tMackieModule* MackieModule = (_tMackieModule*) (*c = (_tMackieModule*) mpool_alloc (sizeof (_tMackieModule), m));
#ifndef __cplusplus
	memcpy(MackieModule->header.params, params, MackieNumParams*sizeof(float));
#endif

    MackieModule->mempool = m;
    tHighpass_init   (MackieModule->mempool->leaf, &MackieModule->highpass, 20.0f);
    MackieModule->mempool = m;
    MackieModule->inputGain = 1.0f;
    MackieModule->outputGain = 1.0f;
    MackieModule->offset = 0.0f;
    MackieModule->shapeDivider = 1.0f;

    MackieModule->header.uniqueID = id;

    if (MackieModule->mempool->leaf->gainAmpTable == NULL)
    {
   	 tLookupTable_create(&MackieModule->mempool, &MackieModule->mempool->leaf->gainAmpTable);
   	 tLookupTable_init (MackieModule->mempool->leaf, MackieModule->mempool->leaf->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, 2048);
    }
    MackieModule->gainAmpTable = MackieModule->mempool->leaf->gainAmpTable;
#ifndef __cplusplus
    for (int i = 0; i < MackieNumParams; i++)
    {
    	tMackieModule_setParameter(MackieModule, i, MackieModule->header.params[i]);

    }
#endif

    MackieModule->header.moduleType = ModuleTypeMackieModule;
}


void tMackieModule_setSampleRate(tMackieModule const c, float sr)
{
    ;
}
