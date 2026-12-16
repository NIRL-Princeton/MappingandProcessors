#include "TubeDistortionModule.h"

#include <assert.h>
#include "string.h"

void tTubeDistortionModule_init(void** const module, float* params, float id, LEAF* const leaf)
{
    tTubeDistortionModule_initToPool(module, params, id, &leaf->mempool);
}

void tTubeDistortionModule_free(void** const module)
{
    auto* distortion = (_tTubeDistortionModule*)*module;
    mpool_free((char*)distortion, distortion->mempool);
}

void tTubeDistortionModule_tick(tTubeDistortionModule const module)
{
    const float input = module->header.inputs[0];
    module->header.inputs[0] = 0.0f;

    float sample = tanhf(input * 5.0f * module->inputGain + module->offset);
    sample = (tHighpass_tick(&module->highpass, sample) * module->outputGain * module->mix)
           + (input * (1.0f - module->mix));
    module->header.outputs[0] = sample;
}

void tTubeDistortionModule_setParameter(tTubeDistortionModule const module, int parameter_id, float input)
{
    switch (parameter_id) {
        case TubeDistortionEventWatchFlag:
            break;
        case TubeDistortionInputGain:
            module->inputGain = LEAF_interpolateTableLookupFunction(input, module->gainAmpTable);
            break;
        case TubeDistortionOffset:
            module->offset = input * 2.0f - 1.0f;
            break;
        case TubeDistortionShape: {
            const float shape = input * 0.99f + 0.01f;
            module->shapeDivider = 1.0f / (shape - shape * shape * shape * 0.3333333f);
            break;
        }
        case TubeDistortionOutputGain:
            module->outputGain = LEAF_interpolateTableLookupFunction(input, module->gainAmpTable);
            break;
        case TubeDistortionMix:
            module->mix = input;
            break;
        default:
            break;
    }
}

void tTubeDistortionModule_initToPool(void** const module, float* const params, float id, tMempool** const mempool)
{
    tMempool* pool = *mempool;
    auto* distortion = (_tTubeDistortionModule*)(*module = (_tTubeDistortionModule*)mpool_alloc(sizeof(_tTubeDistortionModule), pool));
#ifndef __cplusplus
    memcpy(distortion->header.params, params, TubeDistortionNumParams * sizeof(float));
#endif
    distortion->mempool = pool;
    tHighpass_init(pool->leaf, &distortion->highpass, 20.0f);
    distortion->inputGain = 1.0f;
    distortion->outputGain = 1.0f;
    distortion->offset = 0.0f;
    distortion->shapeDivider = 1.0f;
    distortion->header.uniqueID = id;

    if (pool->leaf->gainAmpTable == NULL) {
        tLookupTable_create(&distortion->mempool, &pool->leaf->gainAmpTable);
        tLookupTable_init(pool->leaf, pool->leaf->gainAmpTable, 0.0f, TWELVE_DB_AMPLITUDE, 1.0f, 2048);
    }
    distortion->gainAmpTable = pool->leaf->gainAmpTable;
#ifndef __cplusplus
    for (int i = 0; i < TubeDistortionNumParams; ++i)
        tTubeDistortionModule_setParameter(distortion, i, distortion->header.params[i]);
#endif
    distortion->header.moduleType = ModuleTypeTubeDistortionModule;
}

void tTubeDistortionModule_setSampleRate(tTubeDistortionModule const module, float sr)
{
    (void)module;
    (void)sr;
}
