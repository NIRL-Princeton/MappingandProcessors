#include "NonlinearShaperModule.h"

#include <assert.h>
#include "string.h"

void tNonlinearShaperModule_init(void** const module, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tNonlinearShaperModule_initToPool(module, params, id, &leaf->mempool, theTables);
}

void tNonlinearShaperModule_free(void** const module)
{
	_tNonlinearShaperModule* shaper = (_tNonlinearShaperModule*)*module;
    mpool_free((char*)shaper, shaper->mempool);
}

void tNonlinearShaperModule_tick(tNonlinearShaperModule const module)
{
    const float input = module->header.inputs[0];
    module->header.inputs[0] = 0.0f;

    float sample = LEAF_shaper(input *  module->inputGain + module->offset, module->drive);
    sample = (tHighpass_tick(&module->highpass, sample) * module->outputGain * module->wet)
           + (input * module->dry);
    module->header.outputs[0] = sample;
}

void tNonlinearShaperModule_setParameter(tNonlinearShaperModule const module, int parameter_id, float input)
{
    switch (parameter_id) {
        case NonlinearShaperEventWatchFlag:
            break;
        case NonlinearShaperInputGain:
            module->inputGain = LEAF_interpolateTableLookupFunction(input, module->gainAmpTable);
            break;
        case NonlinearShaperOffset:
            module->offset = input * 2.0f - 1.0f;
            break;
        case NonlinearShaperDrive: {
            module->drive = input * 1.5f + 0.5f;
            break;
        }
        case NonlinearShaperOutputGain:
            module->outputGain = LEAF_interpolateTableLookupFunction(input, module->gainAmpTable);
            break;
        case NonlinearShaperMix:
            module->wet = input;
            module->dry = 1.0f - input;
            break;
        default:
            break;
    }
}

void tNonlinearShaperModule_initToPool(void** const module, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* pool = *mempool;
    _tNonlinearShaperModule* shaper = (_tNonlinearShaperModule*)(*module = (_tNonlinearShaperModule*)mpool_alloc(sizeof(_tNonlinearShaperModule), pool));
#ifndef __cplusplus
    memcpy(shaper->header.params, params, NonlinearShaperNumParams * sizeof(float));
#endif
    shaper->mempool = pool;
    tHighpass_init(pool->leaf, &shaper->highpass, 20.0f);
    shaper->inputGain = 1.0f;
    shaper->outputGain = 1.0f;
    shaper->offset = 0.0f;
    shaper->drive = 1.0f;
    shaper->header.uniqueID = id;

    if (theTables->gainAmpTable == NULL) {
        tLookupTable_create(&shaper->mempool, &theTables->gainAmpTable);
        tLookupTable_init(pool->leaf, theTables->gainAmpTable, 0.0f, TWELVE_DB_AMPLITUDE, 1.0f, GAIN_AMP_TABLE_SIZE);
    }
    shaper->gainAmpTable = theTables->gainAmpTable;
#ifndef __cplusplus
    for (int i = 0; i < NonlinearShaperNumParams; ++i)
        tNonlinearShaperModule_setParameter(shaper, i, shaper->header.params[i]);
#endif
    shaper->header.moduleType = ModuleTypeNonlinearShaperModule;
}

void tNonlinearShaperModule_setSampleRate(tNonlinearShaperModule const module, float sr)
{
    (void)module;
    (void)sr;
}
