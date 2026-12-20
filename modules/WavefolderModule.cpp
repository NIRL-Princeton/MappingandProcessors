#include "WavefolderModule.h"

#include <assert.h>
#include "string.h"

void tWavefolderModule_init(void** const module, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tWavefolderModule_initToPool(module, params, id, &leaf->mempool, theTables);
}

void tWavefolderModule_free(void** const module)
{
	_tWavefolderModule* folder = (_tWavefolderModule*)*module;
    mpool_free((char*)folder, folder->mempool);
}

void tWavefolderModule_tick(tWavefolderModule const module)
{
    const float input = module->header.inputs[0];
    module->header.inputs[0] = 0.0f;

    float drySample = input;
    float inputSample = input * module->inputGain + module->offset;

    float bridgerectifier = fabsf(inputSample)*module->shape;;
    if (bridgerectifier > module->shape) bridgerectifier = module->shape;
    //max value for sine function
    //the secret here is that it can wrap around the sin() function to zero again
    //a simple trick, but useful for frequency doubling etc.

    bridgerectifier = sinf(bridgerectifier); //TODO: JS - should make this an approximation or lookup
    if (inputSample > 0.0f) inputSample = bridgerectifier;
    else inputSample = -bridgerectifier;
    inputSample = tHighpass_tick(&module->highpass, inputSample);
    //blend according to density control
    inputSample *= module->outputGain;
    inputSample = (drySample * module->dry)+(inputSample*module->mix);

    module->header.outputs[0] = inputSample;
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
            module->shape = (input * 2.0f + 1.0f) * 3.14159265358979323846f;
            break;
        }
        case WavefolderOutputGain:
            module->outputGain = LEAF_interpolateTableLookupFunction(input, module->gainAmpTable);
            break;
        case WavefolderMix:
            module->mix = input;
            module->dry = 1.0f - input;
            break;
        default:
            break;
    }
}

void tWavefolderModule_initToPool(void** const module, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* pool = *mempool;
    _tWavefolderModule* folder = (_tWavefolderModule*)(*module = (_tWavefolderModule*)mpool_alloc(sizeof(_tWavefolderModule), pool));
#ifndef __cplusplus
    memcpy(folder->header.params, params, WavefolderNumParams * sizeof(float));
#endif
    folder->mempool = pool;
    tHighpass_init(pool->leaf, &folder->highpass, 20.0f);
    folder->inputGain = 1.0f;
    folder->outputGain = 1.0f;
    folder->offset = 0.0f;
    folder->shape = 1.0f;
    folder->header.uniqueID = id;

    if (theTables->gainAmpTable == NULL) {
        tLookupTable_create(&folder->mempool, &theTables->gainAmpTable);
        tLookupTable_init(pool->leaf, theTables->gainAmpTable, 0.0f, TWELVE_DB_AMPLITUDE, 1.0f, GAIN_AMP_TABLE_SIZE);
    }
    folder->gainAmpTable = theTables->gainAmpTable;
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
