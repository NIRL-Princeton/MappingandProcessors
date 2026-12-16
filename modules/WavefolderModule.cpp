#include "WavefolderModule.h"

#include <assert.h>
#include "string.h"

void tWavefolderModule_init(void** const module, float* params, float id, LEAF* const leaf)
{
    tWavefolderModule_initToPool(module, params, id, &leaf->mempool);
}

void tWavefolderModule_free(void** const module)
{
    auto* folder = (_tWavefolderModule*)*module;
    mpool_free((char*)folder, folder->mempool);
}

void tWavefolderModule_tick(tWavefolderModule const module)
{
    const float input = module->header.inputs[0];
    module->header.inputs[0] = 0.0f;

    float sample = tanhf(input * 5.0f * module->inputGain + module->offset);
    sample = (tHighpass_tick(&module->highpass, sample) * module->outputGain * module->mix)
           + (input * (1.0f - module->mix));
    module->header.outputs[0] = sample;
}

void tWavefolderModule_setParameter(tWavefolderModule const module, int parameter_id, float input)
{
    switch (parameter_id) {
        case WavefolderEventWatchFlag:
            break;
        case WavefolderInputGain:
            module->inputGain = LEAF_interpolateTableLookupFunction(input, module->gainAmpTable);
            break;
        case WavefolderOffset:
            module->offset = input * 2.0f - 1.0f;
            break;
        case WavefolderShape: {
            const float shape = input * 0.99f + 0.01f;
            module->shapeDivider = 1.0f / (shape - shape * shape * shape * 0.3333333f);
            break;
        }
        case WavefolderOutputGain:
            module->outputGain = LEAF_interpolateTableLookupFunction(input, module->gainAmpTable);
            break;
        case WavefolderMix:
            module->mix = input;
            break;
        default:
            break;
    }
}

void tWavefolderModule_initToPool(void** const module, float* const params, float id, tMempool** const mempool)
{
    tMempool* pool = *mempool;
    auto* folder = (_tWavefolderModule*)(*module = (_tWavefolderModule*)mpool_alloc(sizeof(_tWavefolderModule), pool));
#ifndef __cplusplus
    memcpy(folder->header.params, params, WavefolderNumParams * sizeof(float));
#endif
    folder->mempool = pool;
    tHighpass_init(pool->leaf, &folder->highpass, 20.0f);
    folder->inputGain = 1.0f;
    folder->outputGain = 1.0f;
    folder->offset = 0.0f;
    folder->shapeDivider = 1.0f;
    folder->header.uniqueID = id;

    if (pool->leaf->gainAmpTable == NULL) {
        tLookupTable_create(&folder->mempool, &pool->leaf->gainAmpTable);
        tLookupTable_init(pool->leaf, pool->leaf->gainAmpTable, 0.0f, TWELVE_DB_AMPLITUDE, 1.0f, 2048);
    }
    folder->gainAmpTable = pool->leaf->gainAmpTable;
#ifndef __cplusplus
    for (int i = 0; i < WavefolderNumParams; ++i)
        tWavefolderModule_setParameter(folder, i, folder->header.params[i]);
#endif
    folder->header.moduleType = ModuleTypeWavefolderModule;
}

void tWavefolderModule_setSampleRate(tWavefolderModule const module, float sr)
{
    (void)module;
    (void)sr;
}
