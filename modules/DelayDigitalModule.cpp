//
// Created by Myra Norton on 1/22/26.
//

#include "DelayDigitalModule.h"
#include <assert.h>
#include "string.h"
// lagrange and tape delay

void tDelayDigitalModule_init(void** const delay, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables){
    tDelayDigitalModule_initToPool(delay, params, id, &leaf->mempool, theTables);
}

// float dbToATableLookupFunction(float const in, float const sizeMinusOne, float* const tableAddress)
// {
//     uint32_t inDBIndex = (uint32_t) in;
//     uint32_t inDBIndexPlusOne = inDBIndex + 1;
//     if (inDBIndexPlusOne > sizeMinusOne)
//     {
//         inDBIndexPlusOne = sizeMinusOne;
//     }
//     float alpha = in - (float)inDBIndex;
//     return ((tableAddress[inDBIndex] * (1.0f - alpha)) + (tableAddress[inDBIndexPlusOne] * alpha));
// }

void tDelayDigitalModule_setDelay(tDelayDigitalModule const delay, float const time)
{
	delay->time = time;
    tLagrangeDelay_setDelay(delay->theDelay, LEAF_interpolateTableLookupFunction (time, delay->delayTimeTable) * delay->srMS);

}

void tDelayDigitalModule_setGain(tDelayDigitalModule const delay, float const gain)
{
    delay->amp = LEAF_interpolateTableLookupFunction(gain, delay->gainAmpTable);;
    //tLagrangeDelay_setGain((tDelay*)delay->theDelay, gain);

}

void tDelayDigitalModule_initToPool(void** const delay, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* m = *mempool;
    _tDelayDigitalModule* DelayDigitalModule =(_tDelayDigitalModule *) ( *delay = (_tDelayDigitalModule*) mpool_alloc(sizeof(_tDelayDigitalModule), m));
#ifndef __cplusplus
    memcpy(DelayDigitalModule->header.params, params, DelayDigitalNumParams*sizeof(float));

#endif
    DelayDigitalModule->header.uniqueID = id;

    DelayDigitalModule->mempool = m;
    DelayDigitalModule->invSr = m->leaf->invSampleRate;
    DelayDigitalModule->sr = m->leaf->sampleRate;
    DelayDigitalModule->srMS = m->leaf->sampleRate * 0.001f;
    tLagrangeDelay_create(mempool,&DelayDigitalModule->theDelay);
    tLagrangeDelay_init(m->leaf,DelayDigitalModule->theDelay,2000, 96000);

    if (theTables->gainAmpTable == NULL)
    {
   	 tLookupTable_create(&DelayDigitalModule->mempool, &theTables->gainAmpTable);
   	 tLookupTable_init (DelayDigitalModule->mempool->leaf, theTables->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, GAIN_AMP_TABLE_SIZE);
    }
    DelayDigitalModule->gainAmpTable = theTables->gainAmpTable;

    DelayDigitalModule->header.moduleType = ModuleTypeDelayDigitalModule;

    if(theTables->delayTimeTable == NULL)
    {
        tLookupTable_create(&m->leaf->mempool, &theTables->delayTimeTable);
        tLookupTable_init(m->leaf, theTables->delayTimeTable,  0.0f, 1000.0f, 200.0f, DELAY_TIME_TABLE_SIZE);
    }
    DelayDigitalModule->delayTimeTable = theTables->delayTimeTable;
#ifndef __cplusplus
    for (int i = 0; i < DelayDigitalNumParams; i++)
    {
    	tDelayDigitalModule_setParameter(DelayDigitalModule, i, DelayDigitalModule->header.params[i]);

    }
#endif

}

void tDelayDigitalModule_free(void** const delay)
{

    _tDelayDigitalModule* DelayDigitalModule = (_tDelayDigitalModule*) (*delay);
    tLagrangeDelay_free(&DelayDigitalModule->theDelay);
    mpool_free ((char*) DelayDigitalModule, DelayDigitalModule->mempool);
}

// tick function
void tDelayDigitalModule_tick (tDelayDigitalModule const delay)
{
    const float input = delay->header.inputs[0];
    delay->header.inputs[0] = 0.0f;
    float output = tLagrangeDelay_tick(delay->theDelay, input);
    delay->header.outputs[0] = ((output * delay->amp)*delay->wet) + (delay->dry*input);

}

// Modulatable setters

void tDelayDigitalModule_setParameter(tDelayDigitalModule const delay, DelDigitalParams param_type,float input)
{
    switch (param_type) {
        case DelayDigitalTime:
            tDelayDigitalModule_setDelay(delay, input);
            break;
        case DelayDigitalGain:
            tDelayDigitalModule_setGain(delay, input);
            break;
        case DelayDigitalMix:
            delay->wet= input;
            delay->dry= 1.0f - input;
            break;
        default:
            break;
    }
}


void tDelayDigitalModule_setSampleRate (tDelayDigitalModule const delay, float const sr)
{
    //tLagrangeDelay_setSampleRate(delay->theDelay,sr);
    delay->sr = sr;
    delay->invSr = 1.0f/sr;
    delay->srMS = sr * 0.001f;
    tDelayDigitalModule_setDelay(delay, delay->time);
}
