#include "TubeDistortionModule.h"

#include <assert.h>
#include "string.h"

void tTubeDistortionModule_init(void** const module, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tTubeDistortionModule_initToPool(module, params, id, &leaf->mempool, theTables);
}

void tTubeDistortionModule_free(void** const module)
{
	_tTubeDistortionModule* distortion = (_tTubeDistortionModule*)*module;
    mpool_free((char*)distortion, distortion->mempool);
}

void tTubeDistortionModule_tick(tTubeDistortionModule const module)
{
    const float input = module->header.inputs[0];
    module->header.inputs[0] = 0.0f;
    float sample = input * 5.0f * module->inputGain + module->offset;
    sample = tTubeDistortion_tick(&module->distortion, sample);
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
        case TubeDistortionDrive:
            tTubeDistortion_setMultistage(&module->distortion, input * 2.0f);
            break;
        case TubeDistortionWarmth:
            tTubeDistortion_setWarmth(&module->distortion, input);
            break;
        case TubeDistortionAura:
            tTubeDistortion_setAura(&module->distortion, input);
            break;
        case TubeDistortionOutputGain:
            tTubeDistortion_setGain(&module->distortion, LEAF_interpolateTableLookupFunction(input, module->gainAmpTable));
            break;
        case TubeDistortionMix:
            tTubeDistortion_setWet(&module->distortion, input);
            break;
        default:
            break;
    }
}

void tTubeDistortionModule_initToPool(void** const module, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* pool = *mempool;
    _tTubeDistortionModule* distortion = (_tTubeDistortionModule*)(*module = (_tTubeDistortionModule*)mpool_alloc(sizeof(_tTubeDistortionModule), pool));
#ifndef __cplusplus
    memcpy(distortion->header.params, params, TubeDistortionNumParams * sizeof(float));
#endif
    distortion->mempool = pool;
    tTubeDistortion_init(pool->leaf, &distortion->distortion);
    distortion->header.uniqueID = id;

    if (theTables->gainAmpTable == NULL) {
        tLookupTable_create(&distortion->mempool, &theTables->gainAmpTable);
        tLookupTable_init(pool->leaf, theTables->gainAmpTable, 0.0f, TWELVE_DB_AMPLITUDE, 1.0f, GAIN_AMP_TABLE_SIZE);
    }
    distortion->gainAmpTable = theTables->gainAmpTable;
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
