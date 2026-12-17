//
// Created by Matthew McWeeney on 7/9/26.
//

#include "NoiseModule.h"
#include "leaf-envelopes.h"
//#include <iostream>
#include "string.h"

void tNoiseModule_init(void** const noise, float* params, float id, LEAF* const leaf)
{

    tNoiseModule_initToPool(noise, params, id, &leaf->mempool);
}

void tNoiseModule_setParameter(tNoiseModule const noise, const NosParams param_type, float input)
{
    switch (param_type) {
        case NoiseGain:
            noise->gain = LEAF_interpolateTableLookupFunction(input,noise->gainAmpTable);;
            break;
        case NoiseTilt:
            noise->tilt = (20.f*input)-10.f;
            tTiltFilter_setTilt(&noise->theTilter, noise->tilt);
            break;
        case NoisePeakGain:
            noise->peakGain = input;
            tVZFilterBell_setGain(&noise->theBellter, input * 199.f + 1.f); // < 1 causes a dip at the target frequency - might add later
            break;
        case NoiseFreqKnob:
        {
            noise->freqKnob = input;
            noise->cutoffFreq = LEAF_interpolateTableLookupFunction(input,noise->filtFreqTable);
            break;
        }
        case NoisePeakBandwidth:
            noise->peakBandwidth = input;
            tVZFilterBell_setBandwidth(&noise->theBellter, input * 5.f);
            break;
        case NoiseKeyFollow:
            noise->keyFollow = input;
            break;
        case NoiseGlide:
            noise->glide = input;
            tRamp_setTime(&noise->pitchSmoother, input);
            break;
        case NoisePortaType:
            noise->portaType = input;
            break;
        case NoiseMIDIPitch:
        {
            //noise->inputMIDINote = input * 127.0;
            //tNoiseModule_setInputNote(noise, input * 127.0);
            noise->inputMIDINote = input * LEAF_MODULE_MAX_MIDI_NOTE;
            noise->inputFreq = LEAF_interpolateTableLookupFunction(input, noise->mtofTable);
            tRamp_setDest(&noise->pitchSmoother, noise->inputFreq);
            break;
        }
        default:
            break;
    }
}

void tNoiseModule_initToPool(void** const noise, float* const param, float id, tMempool** const mempool)
{
    tMempool* m = *mempool;
    _tNoiseModule* NoiseModule = (_tNoiseModule*) (*noise = (_tNoiseModule*) mpool_alloc (sizeof (_tNoiseModule), m));

#ifndef __cplusplus
    memcpy(NoiseModule->header.params, param, NoiseNumParams*sizeof(float));
#endif __cplusplus
    NoiseModule->header.uniqueID = id;
    NoiseModule->mempool = m;
    NoiseModule->header.moduleType = ModuleTypeNoiseModule;


    tNoise_init(NoiseModule->mempool->leaf, &NoiseModule->theNoise, WhiteNoise);

    tTiltFilter_init(NoiseModule->mempool->leaf, &NoiseModule->theTilter, 1000.f);
    //tTiltFilter_setSampleRate((tTiltFilter*)&NoiseModule->theTilter, NoiseModule->mempool->leaf->sampleRate * 2.f);
    tVZFilterBell_init(NoiseModule->mempool->leaf, &NoiseModule->theBellter, 1000.f, 50.f, 1.f);
    //tVZFilterBell_setSampleRate((tVZFilterBell*)&NoiseModule->theBellter, NoiseModule->mempool->leaf->sampleRate * 2.f);
    tRamp_init (NoiseModule->mempool->leaf, &NoiseModule->pitchSmoother, 1.0f, 1);

    if (NoiseModule->mempool->leaf->gainAmpTable == NULL)
       {
      	 tLookupTable_create(&NoiseModule->mempool, &NoiseModule->mempool->leaf->gainAmpTable);
      	 tLookupTable_init (NoiseModule->mempool->leaf, NoiseModule->mempool->leaf->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, 2048);
       }
    NoiseModule->gainAmpTable = NoiseModule->mempool->leaf->gainAmpTable;



       if (NoiseModule->mempool->leaf->mtofTable == NULL)
       {
      	 tLookupTable_create(&NoiseModule->mempool, &NoiseModule->mempool->leaf->mtofTable);
      	 tLookupTable_init (NoiseModule->mempool->leaf, NoiseModule->mempool->leaf->mtofTable, 0.f, 0.f, 0.f, 16384);
      	 LEAF_generate_mtof (NoiseModule->mempool->leaf->mtofTable->table, 0, LEAF_MODULE_MAX_MIDI_NOTE, 16384);
       }
       NoiseModule->mtofTable = NoiseModule->mempool->leaf->mtofTable;

       if (NoiseModule->mempool->leaf->filtFreqTable == NULL)
       {
           tLookupTable_create(&NoiseModule->mempool->leaf->mempool,&NoiseModule->mempool->leaf->filtFreqTable);
           tLookupTable_init(NoiseModule->mempool->leaf, NoiseModule->mempool->leaf->filtFreqTable, 0.0f, 20000.f, 1000.f, 16384);
       }
       NoiseModule->filtFreqTable = NoiseModule->mempool->leaf->filtFreqTable;

#ifndef __cplusplus
    for (int i = 0; i < NoiseNumParams; i++)
    {
    	tNoiseModule_setParameter(NoiseModule, i, NoiseModule->header.params[i]);
    }
#endif
}

void tNoiseModule_free(void** const noise)
{
    _tNoiseModule* NoiseModule = (_tNoiseModule*) (*noise);

    // tTiltFilter_free((tTiltFilter**)&NoiseModule->theTilter);
    // tVZFilterBell_free((tVZFilterBell**)&NoiseModule->theBellter);
    // tNoise_free((tNoise**)&NoiseModule->theNoise);

    mpool_free((char*)NoiseModule, NoiseModule->mempool);
}

void tNoiseModule_setGlideOrigin (tNoiseModule const noise, float originNote)
{
    tRamp_setVal(&noise->pitchSmoother, originNote);
}

// void tNoiseModule_setInputNote (tNoiseModule const noise, float inputNote)
// {
//     if (noise->inputMIDINote != inputNote)
//     {
//         noise->inputMIDINote = inputNote;
//         tRamp_setDest(&noise->pitchSmoother, noise->inputMIDINote);
//     }
// }

void tNoiseModule_setPeakFreq (tNoiseModule const noise, float inputFreq)
{
    noise->peakFreq = inputFreq;
    tVZFilterBell_setFreq(&noise->theBellter, noise->peakFreq);
}

// tick function
void tNoiseModule_tick (tNoiseModule const noise)
{
    //const float input = noise->header.summedInput + buffer[0];
    noise->header.inputs[0] = 0.0f;

    tNoiseModule_setPeakFreq(noise, tRamp_tick(&noise->pitchSmoother) * noise->keyFollow + noise->cutoffFreq);

   float out = tNoise_tick(&noise->theNoise);
    out = tTiltFilter_tick(&noise->theTilter, out);
    out = tVZFilterBell_tick(&noise->theBellter, out) * noise->gain;

    noise->header.outputs[0] = out;
}

// Non-modulatable setters
// void tNoiseModule_setDBtoATableLocation (tNoiseModule const noise, float* const tableAddress, uint32_t const tableSize)
// {
//     noise->dbTableAddress = tableAddress;
//     noise->dbTableSizeMinusOne = (float)(tableSize - 1);
//     noise->dbTableScalar = noise->dbTableSizeMinusOne/(4.0f-0.00001f);
//     noise->dbTableOffset = 0.00001f * noise->dbTableScalar;
// }

// void tNoiseModule_setMTOFTableLocation (tNoiseModule const noise, float* const tableAddress)
// {
//     noise->mtofTable = tableAddress;
// }
//
// float dbToATableLookupFunctionNos(float const in, float const sizeMinusOne, float* const tableAddress)
// {
//     uint32_t inDBIndex = (uint32_t) in;
//     uint32_t inDBIndexPlusOne = inDBIndex + 1;
//     if (inDBIndexPlusOne > sizeMinusOne)
//     {
//         inDBIndexPlusOne = sizeMinusOne;
//     }
//     float alpha = in - (float)inDBIndex;
//     return ((tableAddress[inDBIndex] * (1.0f - alpha)) + (tableAddress[inDBIndexPlusOne] * alpha));
// }

void tNoiseModule_setSampleRate (tNoiseModule const noise, float sr)
{
    tRamp_setSampleRate(&noise->pitchSmoother, sr);
    //tNoise_setSampleRate(&noise->theNoise, sr);
    tTiltFilter_setSampleRate(&noise->theTilter, sr);
    tVZFilterBell_setSampleRate(&noise->theBellter, sr);
}