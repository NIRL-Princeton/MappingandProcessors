//
// Created by Matthew McWeeney on 8/3/26.
//

#include "WestCoast2Module.h"
#include "defs.h"

#include <assert.h>
#include "string.h"

void tWCOsc2Module_init(void** const osc, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tWCOsc2Module_initToPool(osc, params, id, &leaf->mempool, theTables);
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

void tWCOsc2Module_initToPool(void** const osc, float* const param, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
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


    if (theTables->WCShaperTableO == NULL) {
        tLookupTable_create(&module->mempool, &theTables->WCShaperTableO);
        tLookupTable_init(module->mempool->leaf, theTables->WCShaperTableO, 0.f, 1.0f, 1.f, WC_SHAPER_TABLE_O_SIZE);

        float theAmps[24];
        theAmps[0] = 0.0f;
        for (int i = 2; i < 24; i+=2)
        {
            theAmps[i] = 1.0f;
        }
        chebyFill(theTables->WCShaperTableO->tableSize,
                  theTables->WCShaperTableO->table, 12, theAmps, 1, 1, 1);
    }

    if (theTables->WCShaperTableE == NULL) {
        tLookupTable_create(&module->mempool, &theTables->WCShaperTableE);
        tLookupTable_init(module->mempool->leaf, theTables->WCShaperTableE, 0.f, 1.0f, 1.f, WC_SHAPER_TABLE_E_SIZE);

        float theAmps[24];
        theAmps[0] = 0.0f;
        for (int i = 1; i < 24; i+=2)
        {
            theAmps[i] = 1.0f;
        }
        chebyFill(theTables->WCShaperTableE->tableSize,
                  theTables->WCShaperTableE->table, 12, theAmps, 1, 1, 1);
    }

    module->shaperTableO = theTables->WCShaperTableO;
    module->shaperTableE = theTables->WCShaperTableE;
    tNonlinearShaperOscillator_init(module->mempool->leaf, &module->theOscO, 1, module->shaperTableO);
    tNonlinearShaperOscillator_init(module->mempool->leaf, &module->theOscE, 1, module->shaperTableE);

    if (theTables->mtofTable == NULL) {
        tLookupTable_create(&module->mempool, &theTables->mtofTable);
        tLookupTable_init(module->mempool->leaf, theTables->mtofTable, 0.f, 0.f, 0.f, MTOF_TABLE_SIZE);
        LEAF_generate_mtof(theTables->mtofTable->table, 0, LEAF_MODULE_MAX_MIDI_NOTE, MTOF_TABLE_SIZE);
    }
    module->mtofTable = theTables->mtofTable;

    if (theTables->gainAmpTable == NULL) {
        tLookupTable_create(&module->mempool, &theTables->gainAmpTable);
        tLookupTable_init(module->mempool->leaf, theTables->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, GAIN_AMP_TABLE_SIZE);
    }
    module->gainAmpTable = theTables->gainAmpTable;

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
