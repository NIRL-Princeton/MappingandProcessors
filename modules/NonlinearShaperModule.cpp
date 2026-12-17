#include "NonlinearShaperModule.h"

#include <assert.h>
#include "string.h"

void tNonlinearShaperModule_init(void** const module, float* params, float id, LEAF* const leaf)
{
    tNonlinearShaperModule_initToPool(module, params, id, &leaf->mempool);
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

    float sample = tanhf(input * 5.0f * module->inputGain + module->offset);
    sample = (tHighpass_tick(&module->highpass, sample) * module->outputGain * module->mix)
           + (input * (1.0f - module->mix));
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
        case NonlinearShaperShape: {
            const float shape = input * 0.99f + 0.01f;
            module->shapeDivider = 1.0f / (shape - shape * shape * shape * 0.3333333f);
            break;
        }
        case NonlinearShaperOutputGain:
            module->outputGain = LEAF_interpolateTableLookupFunction(input, module->gainAmpTable);
            break;
        case NonlinearShaperMix:
            module->mix = input;
            break;
        default:
            break;
    }
}

void tNonlinearShaperModule_initToPool(void** const module, float* const params, float id, tMempool** const mempool)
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
    shaper->shapeDivider = 1.0f;
    shaper->header.uniqueID = id;

    if (pool->leaf->gainAmpTable == NULL) {
        tLookupTable_create(&shaper->mempool, &pool->leaf->gainAmpTable);
        tLookupTable_init(pool->leaf, pool->leaf->gainAmpTable, 0.0f, TWELVE_DB_AMPLITUDE, 1.0f, 2048);
    }
    shaper->gainAmpTable = pool->leaf->gainAmpTable;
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
