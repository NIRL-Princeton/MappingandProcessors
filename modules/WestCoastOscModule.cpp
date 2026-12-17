//
// Created by Matthew McWeeney on 8/3/26.
//

#include "WestCoastOscModule.h"
//#include <iostream>
#include "defs.h"

#include <assert.h>
#include "string.h"

void tWCOscModule_init(void** const osc, float* params, float id, LEAF* const leaf)
{
    tWCOscModule_initToPool(osc, params, id, &leaf->mempool);
}

void tWCOscModule_setParameter(tWCOscModule osc, WCOscParams param_type, float input)
{
	switch (param_type) {
	    case WCOscEventWatchFlag:
		    break;
	    case WCOscHarmonic:
	        //tOscModule_setInputNote (osc, input * 127.f);
	        input = (input - .5f) * 30.f;
	        input = roundf(input);
	        if (input >= 0.0f) {
	            osc->harmonicMultiplier = (input + 1.0f);
	        } else {
	            osc->harmonicMultiplier = (1.0f / fabsf((input - 1.0f)));
	        }
	        break;
	    case WCOscPitchFine:
	        //tOscModule_setInputNote (osc, input * 127.f);
	        osc->pitchFine = input * 2.0f - 1.0f;
	        break;
	    case WCOscPitch:
	        //tOscModule_setInputNote (osc, input * 127.f);
	        osc->note = (input * 127.0f) + osc->pitchFine;
	        //input = osc->mtofTable->table[(int)(input*16383)];
	        input = (LEAF_interpolateTableLookupFunction(osc->note * INV_LEAF_MODULE_MAX_MIDI_NOTE, osc->mtofTable));
	        tNonlinearShaperOscillator_setFreq(&osc->theOsc, input * osc->harmonicMultiplier);
	        break;
		case WCOscTimbre:
			osc->shaperIndex = input;
	        tNonlinearShaperOscillator_setDistortionIndex(&osc->theOsc, input);
			break;
	    case WCOscAmp:
	        osc->amp = input;
	        break;
	    case WCOscGain:
	    	osc->gain = LEAF_interpolateTableLookupFunction(input, osc->gainAmpTable);
		    break;
	    default:
		    break;
	}
}

void tWCOscModule_initToPool(void** const osc, float* const param, float id, tMempool** const mempool)
{
    tMempool* m = *mempool;
    _tWCOscModule* WCOscModule = (_tWCOscModule*) (*osc = (_tWCOscModule*) mpool_alloc (sizeof (_tWCOscModule), m));
#ifndef __cplusplus
     memcpy(WCOscModule->header.params, param, WCOscNumParams*sizeof(float));
#endif __cplusplus
    WCOscModule->header.uniqueID = id;

    WCOscModule->mempool = m;
    WCOscModule->invSr = m->leaf->invSampleRate;
    WCOscModule->sr = m->leaf->sampleRate;

	if (WCOscModule->mempool->leaf->WCShaperTable == NULL)
    {
   	 tLookupTable_create(&WCOscModule->mempool, &WCOscModule->mempool->leaf->WCShaperTable);
 	 tLookupTable_init (WCOscModule->mempool->leaf, WCOscModule->mempool->leaf->WCShaperTable, 0.f, 1.0f, 1.f, 4096);
	 //create the shaper table
 	 float theAmps[24];
	    theAmps[0] = 0.0f;
	    //theAmps[1] = 1.0f;
	    for (int i = 1; i < 24; i++)
        {
            theAmps[i] = 1.0f;// / (float)(i+1);
        }

 	 chebyFill(WCOscModule->mempool->leaf->WCShaperTable->tableSize, WCOscModule->mempool->leaf->WCShaperTable->table, 12, theAmps, 1, 1, 1);
	    /*
	    for (int i = 0; i < 64; i++)
        {
            float input = (i/63.f) * 2.0f - 1.0f;
	        WCOscModule->mempool->leaf->WCShaperTable->table[i] = 2.0f * input * input - 1.0f;
        }
        */
    }

    for (int i = 0; i < 64; i++)
    {
        WCOscModule->testCheb[i] = WCOscModule->mempool->leaf->WCShaperTable->table[i];
    }

    WCOscModule->shaperTable = WCOscModule->mempool->leaf->WCShaperTable;

    tNonlinearShaperOscillator_init   (WCOscModule->mempool->leaf, &WCOscModule->theOsc, 1, WCOscModule->shaperTable);

    if (WCOscModule->mempool->leaf->mtofTable == NULL)
    {
   	 tLookupTable_create(&WCOscModule->mempool, &WCOscModule->mempool->leaf->mtofTable);
   	 tLookupTable_init (WCOscModule->mempool->leaf, WCOscModule->mempool->leaf->mtofTable, 0.f, 0.f, 0.f, 16384);
   	 LEAF_generate_mtof (WCOscModule->mempool->leaf->mtofTable->table, 0, LEAF_MODULE_MAX_MIDI_NOTE, 16384);
    }
    WCOscModule->mtofTable = WCOscModule->mempool->leaf->mtofTable;

    if (WCOscModule->mempool->leaf->gainAmpTable == NULL)
    {
   	 tLookupTable_create(&WCOscModule->mempool, &WCOscModule->mempool->leaf->gainAmpTable);
 	 tLookupTable_init (WCOscModule->mempool->leaf, WCOscModule->mempool->leaf->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, 2048);
    }

    WCOscModule->gainAmpTable = WCOscModule->mempool->leaf->gainAmpTable;





    WCOscModule->header.moduleType = ModuleTypeWCOscModule;
#ifndef __cplusplus
    for (int i = 0; i < WCOscNumParams; i++)
    {
    	tWCOscModule_setParameter(WCOscModule, i, WCOscModule->header.params[i]);
    }
#endif

}


void tWCOscModule_free(void** const osc)
{
    _tWCOscModule* WCOscModule = (_tWCOscModule*) (*osc);
    mpool_free((char*)WCOscModule, WCOscModule->mempool);
}

// tick function
void tWCOscModule_tick (tWCOscModule const osc)
{
    osc->header.inputs[0] = 0.0f;
    osc->header.outputs[0] = tNonlinearShaperOscillator_tick(&osc->theOsc)* osc->amp * osc->gain;
}

// void tOscModule_setGlideOrigin(tWCOscModule const osc, float originNote)
// {
//     tRamp_setVal(&osc->pitchSmooth, originNote);
// }

// Non-modulatable setters
// void tOscModule_setMTOFTableLocation (tWCOscModule const osc, float* const tableAddress)
// {
//     osc->mtofTable = tableAddress;
// }

void tWCOscModule_setSampleRate (tWCOscModule const osc, float sr)
{
    osc->sr = sr;
    osc->invSr = 1.0f / sr;
    tNonlinearShaperOscillator_setSampleRate(&osc->theOsc, sr);
}
