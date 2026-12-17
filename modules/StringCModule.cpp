//
// Created by Davis Polito on 4/29/25.
//
#include "StringCModule.h"
#include "string.h"

void tStringCModule_init(void** const module, float* params, float id, LEAF* const leaf)
{
    tStringCModule_initToPool(module, params, id, &leaf->mempool);
}

void tStringCModule_free(void** const mod)
{
    _tStringCModule* module =(tStringCModule )(*mod);
    mpool_free((char*)module, module->mempool);
}
void tStringCModule_initToPool(void** const s, float* const params, float id, tMempool** const mempool)
{
    tMempool* m = *mempool;
    _tStringCModule* module = (_tStringCModule *)(*s = (_tStringCModule*) mpool_alloc(sizeof(_tStringCModule), m));
    #ifndef __cplusplus
    memcpy(module->header.params, params, StringCNumParams);
    #endif
    module->mempool = m;
    module->header.moduleType = ModuleTypeStringCModule;
   //can't figure out how to get this module to add itself as a listener of the event emitter... -JS
    tSimpleLivingString3_create (mempool, &module->theString);
    tSimpleLivingString3_init   (m->leaf,
                                 module->theString,
                                 4,
                                 440.f,
                                 440.0,
                                 1.0,
                                 1.0,
                                 1.0,
                                 1.0,
                                 0);
    //module->header.setterFunctions[StringEventWatchFlag] =(tSetter) &tStringCModule_onNoteOn;
    //CPPDEREF module->header.params[StringEventWatchFlag] = 1.0f;
}


void tStringCModule_tick(tStringCModule const s)
{
    const float input = s->header.inputs[0];
    s->header.inputs[0] = 0.0f;
    float inputFreq = mtof(s->inputNote);
    tSimpleLivingString3_setFreq(s->theString, inputFreq);
    s->header.outputs[0] = tSimpleLivingString3_tick(s->theString, input);
}


void tStringCModule_onNoteOn(tStringCModule const s, float velocity)
{
    float Vel = velocity;
    if (velocity > 0.0001f)
    {

        tSimpleLivingString3_pluck(s->theString, Vel, s->pluckPosition);
    }
    else
    {
        ;
    }
}
void tStringCModule_setParameter(tStringCModule const s, StringCModuleParams param, float input)
{
    switch (param)
    {
        case StringCEventWatchFlag:
            //CPPDEREF s->header.params[StringEventWatchFlag] = input; // store directly or implement oversample logic
            break;

        case StringCOversample:
            //CPPDEREF s->header.params[StringOversample] = input; // store directly or implement oversample logic
            break;


        case StringCMIDIPitch:
            s->inputNote = input * 127.0f;
            break;

        case StringCFreq:

            break;

        case StringCWaveLength:
            //tSimpleLivingString3_setWaveLength(s->theString, input * 95.f + 5.f);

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
            // s->theString->pluckPosition = input;
            break;

        default:
            // unknown param, do nothing
            break;
    }
}
