//
// Created by Joshua Warner on 6/13/24.
//

#include "OscHQModule.h"
//#include "../../../source/synthesis/framework/utils.h"
#include "defs.h"
//#include <iostream>

#include <assert.h>
#include "string.h"

void tOscHQModule_init(void** const osc, float* params, float id, LEAF* const leaf)
{
    tOscHQModule_initToPool(osc, params, id, &leaf->mempool);
}

void tOscHQModule_setType (tOscHQModule const osc, int type)
{
    osc->oscType = type;
}

void tOscHQModule_setParameter(tOscHQModule const osc, OscHQParamID param_type,float input)
{
	switch (param_type) {
	    case OscHQEventWatchFlag:
		    break;
	    case OscHQMidiPitch:
	        tOscHQModule_setInputNote (osc, 127.0f * input);
	        //printf("note: %f\n", input);
		    break;
	    case OscHQHarmonic:
	    {
	        input = (input - .5f) * 30.f;
	        input = roundf(input);
	        if (input >= 0.0f) {
	            osc->harmonicMultiplier = (input + 1.0f);
	        } else {
	            osc->harmonicMultiplier = (1.0f / fabsf((input - 1.0f)));
	        }
	        break;
	    }
	    case OscHQPitchOffset:
	    {
	        input = (input - .5f) * 127.f;

	        //input = roundf(input);

	        osc->pitchOffset = input;
	        break;
	    }
	    case OscHQPitchFine:
	    {
	        osc->fine = (input - 0.5f) * 2.f;
	        //printf("FINE\n");
	        break;
	    }
	    case OscHQFreqOffset:
	    {
	        osc->freqOffset = (input * 4000.f - 2000.f);
	        //printf("input: %f.  ", input);
	        //printf("Output: %f\n", osc->freqOffset);
	        break;
	    }
	    case OscHQShapeParam:
	    {
	        osc->oscShape = input;
	        tOscHQModule_setShape(osc, input);
	        //tSlopeRamp_setDest(&osc->shapeSmoother, input);
	        break;
	    }
	    case OscHQGainParam:
	    {
	    	tOscHQModule_setGain(osc, input);
	    	//tSlopeRamp_setDest(&osc->gainSmoother, input); // * TEN_DB_AMPLITUDE
	        break;
	    }
	    case OscHQSyncMode:
	        osc->syncMode = roundf(input);
	        //tRamp_setSampleRate(&osc->pitchSmooth, sr);
	        tMBSawPulse_setSyncMode   (&osc->sawSquareOsc, osc->syncMode);
	        tMBSineTri_setSyncMode   (&osc->sineTriangleOsc, osc->syncMode);
	        tMBSaw_setSyncMode  (&osc->sawOsc, osc->syncMode);
	        tMBPulse_setSyncMode   (&osc->squareOsc, osc->syncMode);
	        tMBTriangle_setSyncMode   (&osc->triOsc, osc->syncMode);

		    break;
	    case OscHQType:
	    {
	        static const uint8_t oscillatorTypes[] = {
	            OscHQTypeSawSquare, OscHQTypeSineTri, OscHQTypeSaw,
	            OscHQTypePulse, OscHQTypeSine, OscHQTypeTri
	        };
	        const uint8_t typeIndex = (uint8_t)roundf(fminf(1.0f, fmaxf(0.0f, input)) * 5.0f);
	        tOscHQModule_setType(osc, oscillatorTypes[typeIndex]);
	        break;
	    }
        case OscHQAmp:
	    {
	        osc->amp = input;
	        break;
	    }

        case OscHQOctave:
	    {
	        osc->octave = powf(2.0f, roundf((4.0f * input) - 2.0f));
	        break;
	    }
	    default:
		    break;
	}
}

void tOscHQModule_initToPool(void** const osc, float* const param, float id, tMempool** const mempool)
{
    tMempool* m = *mempool;
    _tOscHQModule* OscModule = (_tOscHQModule*) (*osc = (_tOscHQModule*) mpool_alloc (sizeof (_tOscHQModule), m));
#ifndef __cplusplus
    memcpy(OscModule->header.params, param, OscHQNumParams*sizeof(float));
#endif __cplusplus
    OscModule->header.uniqueID = id;

    OscModule->oscType = OscHQTypeSawSquare;
    OscModule->harmonicMultiplier = 0;
    OscModule->oscShape = 0;
    OscModule->fine = 0;
    OscModule->freqOffset = 0;
    //OscModule->inputGlideTime = 0;
    OscModule->gain = 1.f;
    OscModule->pitchOffset = 0;
    OscModule->octave = 1.0f;
    OscModule->amp = 1.0f;
    OscModule->mempool = m;
    OscModule->invSr = m->leaf->invSampleRate;
    OscModule->sr = m->leaf->sampleRate;
    OscModule->counter = 0;

    //tRamp_create(mempool, &OscModule->pitchSmooth);
    //tRamp_init(OscModule->mempool->leaf, &OscModule->pitchSmooth, 1.0f, 1);
    //tPBSawSquare_create (&OscModule->mempool, &OscModule->sawSquareOsc);
    tMBSawPulse_init   (OscModule->mempool->leaf, &OscModule->sawSquareOsc);
    //tPBSineTriangle_create (&OscModule->mempool, &OscModule->sineTriangleOsc);
    tMBSineTri_init   (OscModule->mempool->leaf, &OscModule->sineTriangleOsc);
    //tPBSaw_create (&OscModule->mempool, &OscModule->sawOsc);
    tMBSaw_init   (OscModule->mempool->leaf, &OscModule->sawOsc);
    //tPBPulse_create (&OscModule->mempool, &OscModule->squareOsc);
    tMBPulse_init  (OscModule->mempool->leaf, &OscModule->squareOsc);
    //tCycle_create (&OscModule->mempool, &OscModule->sineOsc);
    tCycle_init   (OscModule->mempool->leaf, &OscModule->sineOsc);
    //tPBTriangle_create (&OscModule->mempool, &OscModule->triOsc);
    tMBTriangle_init   (OscModule->mempool->leaf, &OscModule->triOsc);

    OscModule->header.moduleType = ModuleTypeOscHQModule;

     if (OscModule->mempool->leaf->gainAmpTable == NULL)
     {
    	 tLookupTable_create(&OscModule->mempool, &OscModule->mempool->leaf->gainAmpTable);
    	 tLookupTable_init (OscModule->mempool->leaf, OscModule->mempool->leaf->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, 2048);
     }
     OscModule->gainAmpTable = OscModule->mempool->leaf->gainAmpTable;

     if (OscModule->mempool->leaf->mtofTable == NULL)
     {
    	 tLookupTable_create(&OscModule->mempool, &OscModule->mempool->leaf->mtofTable);
    	 tLookupTable_init (OscModule->mempool->leaf, OscModule->mempool->leaf->mtofTable, 0.f, 0.f, 0.f, 16384);
    	 LEAF_generate_mtof (OscModule->mempool->leaf->mtofTable->table, 0, LEAF_MODULE_MAX_MIDI_NOTE, 16384);
     }
     OscModule->mtofTable = OscModule->mempool->leaf->mtofTable;



#ifndef __cplusplus
    for (int i = 0; i < OscHQNumParams; i++)
    {
    	tOscHQModule_setParameter(OscModule, i, OscModule->header.params[i]);

    }
#endif

}

void tOscHQModule_free(void** const osc)
{
    _tOscHQModule* OscModule = (_tOscHQModule*) (*osc);
    mpool_free((char*)OscModule, OscModule->mempool);
}

void tOscHQModule_setInputNote (tOscHQModule const osc, float inputNote)
{
    osc->inputNote = inputNote;
    //tRamp_setDest(&osc->pitchSmooth, osc->inputNote);
}

void tOscHQModule_setGain (tOscHQModule const osc, float inputGain)
{
    //osc->gain = osc->gainAmpTable->table[(int)(inputGain * 2047)];
	osc->gain = LEAF_interpolateTableLookupFunction(inputGain, osc->gainAmpTable);
    //printf("Set gain %f\n", osc->gain);
}

// tick function
void tOscHQModule_tick (tOscHQModule const osc)
{
    const float syncIn = osc->header.inputs[0];
    osc->header.inputs[0] = 0.0f;


    /*
    if (osc->oscShape != osc->shapeSmoother.dest)
    {
        //tOscHQModule_setShape(osc, tSlopeRamp_tick(&osc->shapeSmoother));
        osc->oscShape = tSlopeRamp_tick(&osc->shapeSmoother);
    }
*/
    //tOscHQModule_setGain(osc, tSlopeRamp_tick(&osc->gainSmoother));

    float tempMIDI;

    tempMIDI = osc->inputNote + osc->pitchOffset + osc->fine;
    if (tempMIDI < 0.0f)
        tempMIDI = 0.0f;
    else if (tempMIDI > LEAF_MODULE_MAX_MIDI_NOTE)
        tempMIDI = LEAF_MODULE_MAX_MIDI_NOTE;

	//    float tempIndexgit F = ((LEAF_clip(-163.0f, tempMIDI, 163.0f) * 100.0f) + 16384.0f);
	//    int tempIndexI = (int)tempIndexF;
	//    tempIndexF = tempIndexF -tempIndexI;
	//    float freqToSmooth1 = osc->mtofTable[tempIndexI & 32767];
	//    float freqToSmooth2 = osc->mtofTable[(tempIndexI + 1) & 32767];
	    //float nowFreq = tempMIDI;// ((freqToSmooth1 * (1.0f - tempIndexF)) + (freqToSmooth2 * tempIndexF));

    // float finalFreq = mtof(tempMIDI) * osc->harmonicMultiplier + osc->freqOffset;
    //float finalFreq = LEAF_clip(0.f, osc->mtofTable->table[(int)LEAF_clip(0, ((tempMIDI)/(127) * 16383), 16383)] * osc->harmonicMultiplier + osc->freqOffset, 20500.f);
    float finalFreq = (LEAF_interpolateTableLookupFunction(tempMIDI * INV_LEAF_MODULE_MAX_MIDI_NOTE, osc->mtofTable) * osc->harmonicMultiplier * osc->octave + osc->freqOffset);
    //printf("freq: %f\n", finalFreq);
    float out = 0.0f;
	switch (osc->oscType) {
	    case OscHQTypeSawSquare: {
	        tMBSawPulse_sync(&osc->sawSquareOsc,syncIn);
		    tMBSawPulse_setFreq(&osc->sawSquareOsc,finalFreq);
	        //tMBSawPulse_setShape(&osc->sawSquareOsc,osc->oscShape);
		    out = tMBSawPulse_tick(&osc->sawSquareOsc)* osc->gain;
		    break;
	    }
	    case OscHQTypeSineTri: {
	        tMBSineTri_sync(&osc->sineTriangleOsc,syncIn);
		    tMBSineTri_setFreq(&osc->sineTriangleOsc,finalFreq);
	        //tMBSineTri_setShape(&osc->sineTriangleOsc,osc->oscShape);
		    out = tMBSineTri_tick(&osc->sineTriangleOsc)* osc->gain * 1.5f;
		    break;
	    }
	    case OscHQTypeSaw: {
	        tMBSaw_sync(&osc->sawOsc,syncIn);
		    tMBSaw_setFreq(&osc->sawOsc,finalFreq);
		    out = tMBSaw_tick(&osc->sawOsc)* osc->gain;
		    break;
	    }
	    case OscHQTypePulse: {
	        tMBPulse_sync(&osc->squareOsc,syncIn);
		    tMBPulse_setFreq(&osc->squareOsc,finalFreq);
	        //tMBSawPulse_setWidth(&osc->squareOsc,osc->oscShape);
		    out = tMBPulse_tick(&osc->squareOsc)* osc->gain;
		    break;
	    }
	    case OscHQTypeSine: {
		    tCycle_setFreq(&osc->sineOsc,finalFreq);
		    out = tCycle_tick(&osc->sineOsc)* osc->gain * 0.75f;
		    break;
	    }
	    case OscHQTypeTri: {
	        tMBTriangle_sync(&osc->triOsc,syncIn);
		    tMBTriangle_setFreq(&osc->triOsc,finalFreq);
	        //tMBTriangle_setSkew(&osc->triOsc,osc->oscShape);
		    out = tMBTriangle_tick(&osc->triOsc)* osc->gain * 1.5f;
		    break;
	    }
	    default:
	        break;
	}
    osc->header.outputs[0] = out * osc->amp;
}

void tOscHQModule_setShape(tOscHQModule const osc, float shape)
{
    switch (osc->oscType)
    {
        case OscHQTypeSawSquare:
            tMBSawPulse_setShape(&osc->sawSquareOsc,shape);
            break;
        case OscHQTypeSineTri:
            tMBSineTri_setShape(&osc->sineTriangleOsc,shape);
            break;
        case OscHQTypePulse:
            tMBPulse_setWidth(&osc->squareOsc,shape);
            break;
        case OscHQTypeTri:
            tMBTriangle_setWidth(&osc->triOsc,shape);
            break;
        default:
            break;
    }
}

void tOscHQModule_setGlideOrigin(tOscHQModule const osc, float originNote)
{
    //tExpSmooth_setVal(&osc->pitchSmoother, originNote);
    //tRamp_setVal(&osc->pitchSmooth, originNote);
}

void tOscHQModule_setOctave (tOscHQModule const osc, float const oct)
{
	 //osc->octaveOffset = (roundf(((oct - 0.5f) * 6.0f))) * 12.0f;
}


void tOscHQModule_onNoteOn (tOscHQModule const osc, float vel)
{
    //if (vel > 0.0001f)
    {
        //osc->gainSmoother.curr = osc->gainSmoother.dest;
        //osc->gain = osc->gainSmoother.dest;

        //osc->shapeSmoother.curr = osc->shapeSmoother.dest;
        //osc->oscShape = osc->shapeSmoother.dest;
    }
}

void tOscHQModule_setSampleRate (tOscHQModule const osc, float sr)
{
    osc->sr = sr;
    osc->invSr = 1.f / sr;

    //tRamp_setSampleRate(&osc->pitchSmooth, sr);
    tMBSawPulse_setSampleRate   (&osc->sawSquareOsc, sr);
    tMBSineTri_setSampleRate   (&osc->sineTriangleOsc, sr);
    tMBSaw_setSampleRate   (&osc->sawOsc, sr);
    tMBPulse_setSampleRate   (&osc->squareOsc, sr);
    tCycle_setSampleRate   (&osc->sineOsc, sr);
    tMBTriangle_setSampleRate   (&osc->triOsc, sr);
}
