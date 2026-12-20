#include "TubeDistortion2Module.h"

#include <assert.h>
#include "string.h"

void tTubeDistortion2Module_init(void** const module, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tTubeDistortion2Module_initToPool(module, params, id, &leaf->mempool, theTables);
}

void tTubeDistortion2Module_free(void** const module)
{
	_tTubeDistortion2Module* distortion = (_tTubeDistortion2Module*)*module;
    mpool_free((char*)distortion, distortion->mempool);
}

void tTubeDistortion2Module_tick(tTubeDistortion2Module const module)
{
    const float input = module->header.inputs[0];
    module->header.inputs[0] = 0.0f;
    int NANCheck1 = isnan(input);
    if (NANCheck1 == 1)
    {
        module->header.outputs[0] = 0.0f;
        module->nanCheck = 1;
        return;
    }
    float sample = input + module->offset;

    sample = tTubeDistortion2_tick(&module->distortion, sample);
    int NANCheck2 = isnan(sample);
    if (NANCheck2 == 1)
    {
        module->header.outputs[0] = 0.0f;
        module->nanCheck = 2;
        return;
    }
    module->header.outputs[0] = sample;
}

void tTubeDistortion2Module_setParameter(tTubeDistortion2Module const module, int parameter_id, float input)
{
    switch (parameter_id) {
        case TubeDistortion2EventWatchFlag:
            break;
        case TubeDistortion2InputGain:
            tTubeDistortion2_setInputGain(&module->distortion, input);
            break;
        case TubeDistortion2Offset:
            module->offset = input * 2.0f - 1.0f;
            break;
        case TubeDistortion2Tube:
            tTubeDistortion2_setTube(&module->distortion, input);
            break;
        case TubeDistortion2OutputGain:
            tTubeDistortion2_setOutputGain(&module->distortion, input);
                                    LEAF_interpolateTableLookupFunction(input, module->gainAmpTable);
            break;
        case TubeDistortion2Mix:
            tTubeDistortion2_setWet(&module->distortion, input);
            break;
        default:
            break;
    }
}

void tTubeDistortion2Module_initToPool(void** const module, float* const params, float id,
                                      tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* pool = *mempool;
    _tTubeDistortion2Module* distortion = (_tTubeDistortion2Module*)(*module =
        (_tTubeDistortion2Module*)mpool_alloc(sizeof(_tTubeDistortion2Module), pool));
#ifndef __cplusplus
    memcpy(distortion->header.params, params, TubeDistortion2NumParams * sizeof(float));
#endif
    distortion->mempool = pool;
    tTubeDistortion2_init(pool->leaf, &distortion->distortion);
    distortion->header.uniqueID = id;
    distortion->header.inputs[0] = 0.0f;
    distortion->nanCheck = 0;
    if (theTables->gainAmpTable == NULL) {
        tLookupTable_create(&distortion->mempool, &theTables->gainAmpTable);
        tLookupTable_init(pool->leaf, theTables->gainAmpTable, 0.0f, TWELVE_DB_AMPLITUDE, 1.0f, GAIN_AMP_TABLE_SIZE);
    }
    distortion->gainAmpTable = theTables->gainAmpTable;
#ifndef __cplusplus
    for (int i = 0; i < TubeDistortion2NumParams; ++i)
        tTubeDistortion2Module_setParameter(distortion, i, distortion->header.params[i]);
#endif
    distortion->header.moduleType = ModuleTypeTubeDistortion2Module;
}

void tTubeDistortion2Module_setSampleRate(tTubeDistortion2Module const module, float sr)
{
    tTubeDistortion2_setSampleRate(&module->distortion, sr);
}
