//
// Created by Matthew McWeeney on 8/28/26.
//

#include "SampleAndHoldModule.h"
#include "leaf-envelopes.h"

//#include <cstdio>
#include "string.h"

void tSampleAndHoldModule_init(void** const sampHold, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tSampleAndHoldModule_initToPool(sampHold, params, id, &leaf->mempool, theTables);
}

void tSampleAndHoldModule_setParameter(tSampleAndHoldModule const sampHold, const SampHoldParams param_type, float input)
{
    switch (param_type) {
        case SampHoldEventWatchFlag:
            break;
        case SampHoldThreshold:
            input = sampHold->gainAmpTable->table[(int)(input*2047)];
            sampHold->threshold = input;
            break;
        case SampHoldFrequency:
            sampHold->frequency = sampHold->skewFreqTable->table[(int)(LEAF_clip(0.f, input, 1.f) * (sampHold->skewFreqTable->tableSize - 1))];
            if (sampHold->frequency < 0.0011)
            {
                sampHold->hold = 1;
            } else
            {
                sampHold->hold = 0;
                tSampleAndHoldModule_setBinLength(sampHold);
            }
            break;
        case SampHoldDurRand:
            sampHold->durRand = input;
            tSampleAndHoldModule_setBinLength(sampHold);
            break;
        case SampHoldGain:
            input = sampHold->gainAmpTable->table[(int)(input*2047)];
            tSlopeRamp_setDest(&sampHold->gainSmoother, input);
            break;
        case SampHoldMix:
            tSlopeRamp_setDest(&sampHold->mixSmoother, input);
            break;
        case SampHoldMidiPitch:
            sampHold->pitch = sampHold->mtofTable->table[(int)(LEAF_clip(0.f, input, 1.f) * (sampHold->mtofTable->tableSize - 1))];
            tSampleAndHoldModule_setBinLength(sampHold);
            break;
        case SampHoldKeyFollow:
            sampHold->keyFollow = input;
            tSampleAndHoldModule_setBinLength(sampHold);
            break;
        case SampHoldHarmonic:
            input = (input - .5f) * 30.f;

            if (input >= 0.0f) {
                sampHold->harmonicMultiplier = (input + 1.0f);
            } else {
                sampHold->harmonicMultiplier = (1.0f / fabsf((input - 1.0f)));
            }
            tSampleAndHoldModule_setBinLength(sampHold);
            break;
        default:
            break;
    }
}

void tSampleAndHoldModule_initToPool(void** const sampHold, float* const param, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* m = *mempool;
    _tSampleAndHoldModule* SampleAndHoldModule = (_tSampleAndHoldModule*) (*sampHold = (_tSampleAndHoldModule*) mpool_alloc (sizeof (_tSampleAndHoldModule), m));

    SampleAndHoldModule->header.uniqueID = id;
    SampleAndHoldModule->mempool = m;
    SampleAndHoldModule->header.moduleType = ModuleTypeSampleAndHoldModule;

    SampleAndHoldModule->frequency = 10.f;
    SampleAndHoldModule->binLength = 1/10.f*44100.f;
    SampleAndHoldModule->counter = 0;
    SampleAndHoldModule->currSample = 0.f;

    tSlopeRamp_init(m->leaf, &SampleAndHoldModule->gainSmoother, SMOOTH_SLOPE_MULTIPLIER * 4.f, 1.f);
    tSlopeRamp_init(m->leaf, &SampleAndHoldModule->mixSmoother, SMOOTH_SLOPE_MULTIPLIER, 1.f);

    SampleAndHoldModule->sampleRate = m->leaf->sampleRate;
    SampleAndHoldModule->invSampleRate = m->leaf->invSampleRate;

    if (theTables->filtFreqTable == NULL)
    {
        tLookupTable_create(&SampleAndHoldModule->mempool, &theTables->filtFreqTable);
        tLookupTable_init (SampleAndHoldModule->mempool->leaf, theTables->filtFreqTable, 0.f, 20000.f, 1000.f, FILT_FREQ_TABLE_SIZE);
    }
    SampleAndHoldModule->skewFreqTable = theTables->filtFreqTable;

    if (theTables->gainAmpTable == NULL)
    {
        tLookupTable_create(&SampleAndHoldModule->mempool, &theTables->gainAmpTable);
        tLookupTable_init (SampleAndHoldModule->mempool->leaf, theTables->gainAmpTable, 0.f, 3.981f, 1.f, GAIN_AMP_TABLE_SIZE);
    }
    SampleAndHoldModule->gainAmpTable = theTables->gainAmpTable;

    if (theTables->mtofTable == NULL)
    {
        tLookupTable_create(&SampleAndHoldModule->mempool, &theTables->mtofTable);
        tLookupTable_init (SampleAndHoldModule->mempool->leaf, theTables->mtofTable, 0.f, 0.f, 0.f, MTOF_TABLE_SIZE);
        LEAF_generate_mtof (theTables->mtofTable->table, 0., LEAF_MODULE_MAX_MIDI_NOTE, MTOF_TABLE_SIZE);
    }
    SampleAndHoldModule->mtofTable = theTables->mtofTable;
}

void tSampleAndHoldModule_free(void** const sampHold)
{
    _tSampleAndHoldModule* SampleAndHoldModule = (_tSampleAndHoldModule*) (*sampHold);
    mpool_free((char*)SampleAndHoldModule, SampleAndHoldModule->mempool);
}

void tSampleAndHoldModule_onNoteOn(tSampleAndHoldModule const sampHold, float vel)
{
    if (vel > -1)
    {
        sampHold->counter = sampHold->binLength;
    }
}

void tSampleAndHoldModule_setBinLength(tSampleAndHoldModule const sampHold)
{
    sampHold->finalFreq = LEAF_clip(0.f, (sampHold->frequency + sampHold->pitch * sampHold->keyFollow) * sampHold->harmonicMultiplier, 2.f*sampHold->sampleRate);
    sampHold->binLength = (1.f/sampHold->finalFreq*sampHold->sampleRate) * (1 + 2*(sampHold->mempool->leaf->random() - 0.5)*sampHold->durRand);
    //sampHold->binLength = 1.f/sampHold->frequency*sampHold->sampleRate;
}

// tick function
void tSampleAndHoldModule_tick (tSampleAndHoldModule const sampHold)
{
    const float input = sampHold->header.inputs[0];
    sampHold->header.inputs[0] = 0.0f;

    sampHold->mix = tSlopeRamp_tick(&sampHold->mixSmoother);
    sampHold->gain = tSlopeRamp_tick(&sampHold->gainSmoother);

    sampHold->counter++;
    //printf("%f\n", buffer[0]);

    if (sampHold->counter > sampHold->binLength && input >= sampHold->threshold && sampHold->hold == 0){
        sampHold->counter = 0;
        sampHold->currSample = input * sampHold->gain;
        tSampleAndHoldModule_setBinLength(sampHold);
    }
    //sampHold->currSample = tRamp_tick(&sampHold->sampleSmoother) * sampHold->gain;
    sampHold->header.outputs[0] = sampHold->currSample * sampHold->mix + input * (1 - sampHold->mix);
}

void tSampleAndHoldModule_setSampleRate (tSampleAndHoldModule const sampHold, float sr)
{
    sampHold->sampleRate = sr;
    sampHold->invSampleRate = 1.f / sr;
    tSlopeRamp_setSampleRate(&sampHold->gainSmoother, sr);
    tSlopeRamp_setSampleRate(&sampHold->mixSmoother, sr);


}