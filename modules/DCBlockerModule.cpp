//
// Created by Jeffrey Snyder on 7/9/24.
//


#include "DCBlockerModule.h"

#include <assert.h>
#include "string.h"

void tDCBlockerModule_init(void** const c, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tDCBlockerModule_initToPool(c, params, id, &leaf->mempool, theTables);
}


void tDCBlockerModule_free(void** const c)
{
    _tDCBlockerModule* DCBlockerModule = (_tDCBlockerModule*) (*c);
    mpool_free((char*)DCBlockerModule, DCBlockerModule->mempool);
}
//tick function
void tDCBlockerModule_tick (tDCBlockerModule const c)
{


    const float input = c->header.inputs[0];
    c->header.inputs[0] = 0.0f;

    float sample = input;
    sample = sample * c->inputGain;
    sample = (tHighpass_tick(&c->highpass, sample) * c->outputGain * c->wet) + (input * c->dry);
    c->header.outputs[0] = sample;

}

void tDCBlockerModule_setParameter(tDCBlockerModule const  c, int parameter_id, float input)
{
    switch (parameter_id)
    {
        case DCBlockerEventWatchFlag:
        {
            break;
        }

        case DCBlockerInputGain:
        {

            c->inputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);

            break;
        }
        case DCBlockerOutputGain:
        {
            c->outputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            break;
        }
        case DCBlockerMix:
            c->wet= input;
            c->dry = 1.0f - input;
            break;
        default:
            break;
    }
}


void tDCBlockerModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* m = *mempool;


	_tDCBlockerModule* DCBlockerModule = (_tDCBlockerModule*) (*c = (_tDCBlockerModule*) mpool_alloc (sizeof (_tDCBlockerModule), m));
#ifndef __cplusplus
	memcpy(DCBlockerModule->header.params, params, DCBlockerNumParams*sizeof(float));
#endif

    DCBlockerModule->mempool = m;
    tHighpass_init   (DCBlockerModule->mempool->leaf, &DCBlockerModule->highpass, 10.0f);
    DCBlockerModule->mempool = m;
    DCBlockerModule->inputGain = 1.0f;
    DCBlockerModule->outputGain = 1.0f;
    DCBlockerModule->dry = 0.0f;
    DCBlockerModule->wet = 1.0f;

    DCBlockerModule->header.uniqueID = id;

    if (theTables->gainAmpTable == NULL)
    {
   	 tLookupTable_create(&DCBlockerModule->mempool, &theTables->gainAmpTable);
   	 tLookupTable_init (DCBlockerModule->mempool->leaf, theTables->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, GAIN_AMP_TABLE_SIZE);
    }
    DCBlockerModule->gainAmpTable = theTables->gainAmpTable;
#ifndef __cplusplus
    for (int i = 0; i < DCBlockerNumParams; i++)
    {
    	tDCBlockerModule_setParameter(DCBlockerModule, i, DCBlockerModule->header.params[i]);

    }
#endif

    DCBlockerModule->header.moduleType = ModuleTypeDCBlockerModule;
}


void tDCBlockerModule_setSampleRate(tDCBlockerModule const c, float sr)
{
    tHighpass_setSampleRate(&c->highpass, sr);
}
