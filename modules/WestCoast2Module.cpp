//
// Created by Matthew McWeeney on 8/3/26.
//

#include "WestCoast2Module.h"
#include "defs.h"

#include <assert.h>
#include "string.h"

void tWCOsc2Module_init(void** const osc, float* params, float id, LEAF* const leaf)
{
    tWCOsc2Module_initToPool(osc, params, id, &leaf->mempool);
}

void tWCOsc2Module_setParameter(tWCOsc2Module osc, WCOsc2Params param_type, float input)
{
    switch (param_type) {
        case WCOsc2EventWatchFlag:
            break;
        case WCOsc2Harmonic:
            input = (input - .5f) * 30.f;
            input = roundf(input);
            if (input >= 0.0f)
                osc->harmonicMultiplier = (input + 1.0f);
            else
                osc->harmonicMultiplier = (1.0f / fabsf((input - 1.0f)));
            break;
        case WCOsc2PitchFine:
            osc->pitchFine = input * 2.0f - 1.0f;
            break;
        case WCOsc2Pitch:
            osc->note = (input * 127.0f) + osc->pitchFine;
            input = LEAF_interpolateTableLookupFunction(osc->note * INV_LEAF_MODULE_MAX_MIDI_NOTE, osc->mtofTable);
            tNonlinearShaperOscillator_setFreq(&osc->theOscO, input * osc->harmonicMultiplier);
            tNonlinearShaperOscillator_setFreq(&osc->theOscE, input * osc->harmonicMultiplier);
            break;
        case WCOsc2Odd:
            osc->shaperIndexO = input;
            tNonlinearShaperOscillator_setDistortionIndex(&osc->theOscO, input);
            break;
        case WCOsc2Even:
            osc->shaperIndexE = input;
            tNonlinearShaperOscillator_setDistortionIndex(&osc->theOscE, input);
            break;
        case WCOsc2Amp:
            osc->amp = input;
            break;
        case WCOsc2Gain:
            osc->gain = LEAF_interpolateTableLookupFunction(input, osc->gainAmpTable);
            break;
        default:
            break;
    }
}

void tWCOsc2Module_initToPool(void** const osc, float* const param, float id, tMempool** const mempool)
{
    tMempool* m = *mempool;
    _tWCOsc2Module* module = (_tWCOsc2Module*)(*osc = (_tWCOsc2Module*)mpool_alloc(sizeof(_tWCOsc2Module), m));
#ifndef __cplusplus
    memcpy(module->header.params, param, WCOsc2NumParams * sizeof(float));
#endif
    module->header.uniqueID = id;

    module->mempool = m;
    module->invSr = m->leaf->invSampleRate;
    module->sr = m->leaf->sampleRate;


    if (module->mempool->leaf->WCShaperTableO == NULL) {
        tLookupTable_create(&module->mempool, &module->mempool->leaf->WCShaperTableO);
        tLookupTable_init(module->mempool->leaf, module->mempool->leaf->WCShaperTableO, 0.f, 1.0f, 1.f, 4096);

        float theAmps[24];
        theAmps[0] = 0.0f;
        for (int i = 2; i < 24; i+=2)
        {
            theAmps[i] = 1.0f;
        }
        chebyFill(module->mempool->leaf->WCShaperTableO->tableSize,
                  module->mempool->leaf->WCShaperTableO->table, 21, theAmps, 1, 1, 1);
    }

    if (module->mempool->leaf->WCShaperTableE == NULL) {
        tLookupTable_create(&module->mempool, &module->mempool->leaf->WCShaperTableE);
        tLookupTable_init(module->mempool->leaf, module->mempool->leaf->WCShaperTableE, 0.f, 1.0f, 1.f, 4096);

        float theAmps[24];
        theAmps[0] = 0.0f;
        for (int i = 1; i < 24; i+=2)
        {
            theAmps[i] = 1.0f;
        }
        chebyFill(module->mempool->leaf->WCShaperTableE->tableSize,
                  module->mempool->leaf->WCShaperTableE->table, 21, theAmps, 1, 1, 1);
    }

    module->shaperTableO = module->mempool->leaf->WCShaperTableO;
    module->shaperTableE = module->mempool->leaf->WCShaperTableE;
    tNonlinearShaperOscillator_init(module->mempool->leaf, &module->theOscO, 1, module->shaperTableO);
    tNonlinearShaperOscillator_init(module->mempool->leaf, &module->theOscE, 1, module->shaperTableE);

    if (module->mempool->leaf->mtofTable == NULL) {
        tLookupTable_create(&module->mempool, &module->mempool->leaf->mtofTable);
        tLookupTable_init(module->mempool->leaf, module->mempool->leaf->mtofTable, 0.f, 0.f, 0.f, 16384);
        LEAF_generate_mtof(module->mempool->leaf->mtofTable->table, 0, LEAF_MODULE_MAX_MIDI_NOTE, 16384);
    }
    module->mtofTable = module->mempool->leaf->mtofTable;

    if (module->mempool->leaf->gainAmpTable == NULL) {
        tLookupTable_create(&module->mempool, &module->mempool->leaf->gainAmpTable);
        tLookupTable_init(module->mempool->leaf, module->mempool->leaf->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, 2048);
    }
    module->gainAmpTable = module->mempool->leaf->gainAmpTable;

    module->header.moduleType = ModuleTypeWCOsc2Module;
#ifndef __cplusplus
    for (int i = 0; i < WCOsc2NumParams; i++)
        tWCOsc2Module_setParameter(module, (WCOsc2Params)i, module->header.params[i]);
#endif
}

void tWCOsc2Module_free(void** const osc)
{
    _tWCOsc2Module* module = (_tWCOsc2Module*)(*osc);
    mpool_free((char*)module, module->mempool);
}

void tWCOsc2Module_tick(tWCOsc2Module const osc)
{
    osc->header.inputs[0] = 0.0f;
    float theOut = tNonlinearShaperOscillator_tick(&osc->theOscO) + tNonlinearShaperOscillator_tick(&osc->theOscE);
    osc->header.outputs[0] = theOut * osc->amp * 0.5f* osc->gain;
}

void tWCOsc2Module_setSampleRate(tWCOsc2Module const osc, float sr)
{
    osc->sr = sr;
    osc->invSr = 1.0f / sr;
    tNonlinearShaperOscillator_setSampleRate(&osc->theOscO, sr);
    tNonlinearShaperOscillator_setSampleRate(&osc->theOscE, sr);
}
