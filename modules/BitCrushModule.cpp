//
// Created by Jeffrey Snyder on 7/9/24.
//


#include "BitCrushModule.h"

#include <assert.h>
#include "string.h"

void tBitCrushModule_init(void** const c, float* params, float id, LEAF* const leaf)
{
    tBitCrushModule_initToPool(c, params, id, &leaf->mempool);
}


void tBitCrushModule_free(void** const c)
{
    _tBitCrushModule* BitCrushModule = (_tBitCrushModule*) (*c);
    mpool_free((char*)BitCrushModule, BitCrushModule->mempool);
}
//tick function
void tBitCrushModule_tick (tBitCrushModule const c)
{
    const float input = c->header.inputs[0];
    c->header.inputs[0] = 0.0f;

    float sample = input * c->inputGain;
    sample = sample + c->offset;

    sample = tCrusher_tick(&c->crusher, sample);

    sample = (sample * c->outputGain * c->wet) + (input * c->dry);
    c->header.outputs[0] = sample;

}

void tBitCrushModule_setParameter(tBitCrushModule const  c, int parameter_id, float input)
{
    switch (parameter_id)
    {
        case BitCrushEventWatchFlag:
        {
            // handled by onnoteon listener
            break;
        }

        case BitCrushInputGain:
        {

            c->inputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            //c->inputGain = input;

            break;
        }

        case BitCrushOffset:
        {
            //c->offset = input;
            c->offset = input * 2.0f - 1.0f;
            break;
        }

        case BitCrushQuality:
        {
            input = input * input * input * input * input;
            tCrusher_setQuality(&c->crusher, input);
            break;
        }
        case BitCrushSamplingRatio:
        {
            input = 1.0f - input;
            input = input * input * input * input;
            tCrusher_setSamplingRatio(&c->crusher, input);
            break;
        }
        case BitCrushRounding:
        {
            tCrusher_setRound(&c->crusher, input);
            break;
        }
        case BitCrushOperation:
        {
            tCrusher_setOperation(&c->crusher, input);
            break;
        }
        case BitCrushOutputGain:
        {
            c->outputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            break;
        }
        case BitCrushMix:
            c->wet = input;
            c->dry = 1.0f - input;
            break;
        default:
            break;
    }
}


void tBitCrushModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool)
{
    tMempool* m = *mempool;


	_tBitCrushModule* BitCrushModule = (_tBitCrushModule*) (*c = (_tBitCrushModule*) mpool_alloc (sizeof (_tBitCrushModule), m));
#ifndef __cplusplus
	memcpy(BitCrushModule->header.params, params, BitCrushNumParams*sizeof(float));
#endif

    BitCrushModule->mempool = m;
    tCrusher_init   (BitCrushModule->mempool->leaf, &BitCrushModule->crusher);
    BitCrushModule->mempool = m;
    BitCrushModule->inputGain = 1.0f;
    BitCrushModule->outputGain = 1.0f;
    BitCrushModule->offset = 0.0f;
    BitCrushModule->header.uniqueID = id;

    if (BitCrushModule->mempool->leaf->gainAmpTable == NULL)
    {
   	 tLookupTable_create(&BitCrushModule->mempool, &BitCrushModule->mempool->leaf->gainAmpTable);
   	 tLookupTable_init (BitCrushModule->mempool->leaf, BitCrushModule->mempool->leaf->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, 2048);
    }
    BitCrushModule->gainAmpTable = BitCrushModule->mempool->leaf->gainAmpTable;
#ifndef __cplusplus
    for (int i = 0; i < BitCrushNumParams; i++)
    {
    	tBitCrushModule_setParameter(BitCrushModule, i, BitCrushModule->header.params[i]);

    }
#endif

    BitCrushModule->header.moduleType = ModuleTypeBitCrushModule;
}


void tBitCrushModule_setSampleRate(tBitCrushModule const c, float sr)
{
    tCrusher_setSampleRate(&c->crusher, sr);
}
