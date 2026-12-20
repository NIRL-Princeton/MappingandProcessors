//
// Created by Jeffrey Snyder on 7/9/24.
//


#include "MackieModule.h"

#include <assert.h>
#include "string.h"

void tMackieModule_init(void** const c, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tMackieModule_initToPool(c, params, id, &leaf->mempool, theTables);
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
    sample = sample + c->offset;
    sample = tMackieEQ_tick (&c->mackie, sample);

    sample = (sample * c->outputGain * c->wet) + (input * c->dry);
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
            tMackieEQ_setInputGain (&c->mackie, input);
            break;
        }

        case MackieOffset:
        {
            c->offset = input * 2.0f - 1.0f;
            break;
        }
        case MackieHigh:
        {
            tMackieEQ_setHigh (&c->mackie, input);
            break;
        }
        case MackieLow:
        {
            tMackieEQ_setLow (&c->mackie, input);
            break;
        }
        case MackieOutputGain:
        {
            c->outputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            break;
        }
        case MackieMix:
            c->wet = input;
            c->dry = 1.0f - input;
            break;
        default:
            break;
    }
}


void tMackieModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* m = *mempool;


	_tMackieModule* MackieModule = (_tMackieModule*) (*c = (_tMackieModule*) mpool_alloc (sizeof (_tMackieModule), m));
#ifndef __cplusplus
	memcpy(MackieModule->header.params, params, MackieNumParams*sizeof(float));
#endif

    MackieModule->mempool = m;
    tMackieEQ_init   (MackieModule->mempool->leaf, &MackieModule->mackie);
    MackieModule->mempool = m;
    MackieModule->outputGain = 1.0f;
    MackieModule->offset = 0.0f;
    MackieModule->wet = 1.0f;
    MackieModule->dry = 0.0f;

    MackieModule->header.uniqueID = id;

    if (theTables->gainAmpTable == NULL)
    {
   	 tLookupTable_create(&MackieModule->mempool, &theTables->gainAmpTable);
   	 tLookupTable_init (MackieModule->mempool->leaf, theTables->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, GAIN_AMP_TABLE_SIZE);
    }
    MackieModule->gainAmpTable = theTables->gainAmpTable;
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
    tMackieEQ_setSampleRate (&c->mackie, sr);
}
