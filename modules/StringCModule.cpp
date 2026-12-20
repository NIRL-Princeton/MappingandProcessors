#include "StringCModule.h"

void tStringCModule_init(void** const module, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tStringCModule_initToPool(module, params, id, &leaf->mempool, theTables);
}

void tStringCModule_free(void** const mod)
{
	_tStringCModule* module = (_tStringCModule*)*mod;
    tSimpleLivingString3_free(&module->theString);
    mpool_free((char*)module, module->mempool);
}

void tStringCModule_initToPool(void** const s, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* m = *mempool;
    _tStringCModule* module = (_tStringCModule*)(*s = (_tStringCModule*)mpool_alloc(sizeof(_tStringCModule), m));
#ifndef __cplusplus
    for (int i = 0; i < StringCNumParams; ++i)
        module->header.params[i] = params[i];
#endif
    module->mempool = m;
    module->header.uniqueID = id;
    module->header.moduleType = ModuleTypeStringCModule;
    module->inputNote = 40.0f;
    module->pluckPosition = 0.8f;

    tSimpleLivingString3_create(mempool, &module->theString);
    tSimpleLivingString3_init(m->leaf, module->theString, 4, 440.0f, 440.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0);

#ifndef __cplusplus
    for (int i = 0; i < StringCNumParams; ++i)
        tStringCModule_setParameter(module, (StringCModuleParams)i, module->header.params[i]);
#endif
}

void tStringCModule_tick(tStringCModule const s)
{
    const float input = s->header.inputs[0];
    s->header.inputs[0] = 0.0f;
    const float inputFreq = mtof(s->inputNote);
    tSimpleLivingString3_setFreq(s->theString, inputFreq);
    s->header.outputs[0] = tSimpleLivingString3_tick(s->theString, input);
}

void tStringCModule_onNoteOn(tStringCModule const s, float velocity)
{
    if (velocity > 0.0001f)
        tSimpleLivingString3_pluck(s->theString, velocity, s->pluckPosition);
}

void tStringCModule_setParameter(tStringCModule const s, StringCModuleParams param, float input)
{
    switch (param)
    {
        case StringCEventWatchFlag:
        case StringCOversample:
        case StringCFreq:
        case StringCWaveLength:
            break;
        case StringCMIDIPitch:
            s->inputNote = input * 127.0f;
            break;
        case StringCDampFreq:
            tSimpleLivingString3_setDampFreq(s->theString, mtof(input * 127.0f));
            break;
        case StringCDecay:
            tSimpleLivingString3_setDecay(s->theString, input * 400.0f);
            break;
        case StringCTargetLevel:
            tSimpleLivingString3_setTargetLev(s->theString, input);
            break;
        case StringCLevelSmooth:
            tSimpleLivingString3_setLevSmoothFactor(s->theString, input);
            break;
        case StringCLevelStrength:
            tSimpleLivingString3_setLevStrength(s->theString, input);
            break;
        case StringCPickupPoint:
            tSimpleLivingString3_setPickupPoint(s->theString, input);
            break;
        case StringCLevelMode:
            tSimpleLivingString3_setLevMode(s->theString, (int)input);
            break;
        case StringCRippleGain:
            s->theString->rippleGain = input * -0.03f;
            s->theString->invOnePlusr = 1.0f / (1.0f + s->theString->rippleGain);
            break;
        case StringCRippleDelay:
            s->theString->rippleDelay = input;
            break;
        case StringCPluckPosition:
            s->pluckPosition = input;
            break;
        case StringCNumParams:
            break;
    }
}

void tStringCModule_setSampleRate(tStringCModule const s, float sr)
{
    tSimpleLivingString3_setSampleRate(s->theString, sr);
}
