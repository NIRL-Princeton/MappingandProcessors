//
// Created by Jeffrey Snyder on 7/9/24.
//


#include "ShaperPolyModule.h"

#include <assert.h>
#include "string.h"

void tShaperPolyModule_init(void** const c, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tShaperPolyModule_initToPool(c, params, id, &leaf->mempool, theTables);
}


void tShaperPolyModule_free(void** const c)
{
    _tShaperPolyModule* ShaperPolyModule = (_tShaperPolyModule*) (*c);
    mpool_free((char*)ShaperPolyModule, ShaperPolyModule->mempool);
}
//tick function
void tShaperPolyModule_tick (tShaperPolyModule const module)
{


    const float input = module->header.inputs[0];
    module->header.inputs[0] = 0.0f;

    float sample = LEAF_shaper(input *  module->inputGain + module->offset, 1.25f);
    sample = (tHighpass_tick(&module->highpass, sample) * module->outputGain * module->wet)
           + (input * module->dry);
    module->header.outputs[0] = sample;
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


        case ShaperPolyOutputGain:
        {
            c->outputGain = LEAF_interpolateTableLookupFunction(input, c->gainAmpTable);
            break;
        }
        case ShaperPolyMix:
            c->wet = input;
            c->dry = 1.0f - input;
            break;
        default:
            break;
    }
}


void tShaperPolyModule_initToPool(void** const c, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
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
    ShaperPolyModule->wet = 1.0f;
    ShaperPolyModule->dry = 0.0f;

    ShaperPolyModule->header.uniqueID = id;

    if (theTables->gainAmpTable == NULL)
    {
   	 tLookupTable_create(&ShaperPolyModule->mempool, &theTables->gainAmpTable);
   	 tLookupTable_init (ShaperPolyModule->mempool->leaf, theTables->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, GAIN_AMP_TABLE_SIZE);
    }
    ShaperPolyModule->gainAmpTable = theTables->gainAmpTable;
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
