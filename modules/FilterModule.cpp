//
// Created by Jeffrey Snyder on 7/31/24.
//
//
// Created by Joshua Warner on 6/13/24.
//

#include "FilterModule.h"
//#include <cstdio>

#include <assert.h>
#include "string.h"


void tFiltModule_init(void** const filt, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables){

    tFiltModule_initToPool(filt, params, id, &leaf->mempool, theTables);
}


void tFiltModule_setGain(tFiltModule const filt, float const gain)
{
    const float eqGain = powf(10.0f, ((gain * 50.0f) - 25.0f) / 20.0f);
	switch (filt->filtType)
	{
	    case FiltTypePeak:
	        tVZFilterBell_setGain(&filt->bellFilter, eqGain);
	        filt->gain = 1.0f;
	        break;
	    case FiltTypeHighShelf:
	        tVZFilterHS_setGain(&filt->highShelfFilter, eqGain);
	        filt->gain = 1.0f;
	        break;
	    case FiltTypeLowShelf:
	        tVZFilterLS_setGain(&filt->lowShelfFilter, eqGain);
	        filt->gain = 1.0f;
	        break;
	    default:
	        filt->gain = filt->gainAmpTable->table[(int)(gain*2047)];
	        break;
	}
}

void tFiltModule_setRes(tFiltModule const filt, float const res)
{

    const float normalizedResonance = LEAF_clip(0.1f, res, 1.0f);
    filt->resonanceKnob = normalizedResonance;
    const float q = LEAF_interpolateTableLookupFunction(normalizedResonance,filt->resTable);
    switch (filt->filtType)
    {
        case FiltTypeLowpass:
            tSVF_setQ(&filt->lowPassFilter, q);
            break;
        case FiltTypeHighpass:
            tSVF_setQ(&filt->highPassFilter, q);
            break;
        case FiltTypeBandpass:
            tSVF_setQ(&filt->bandPassFilter, q);
            break;
        case FiltTypeDiodeLowpass:
            // The nonlinear ladder APIs do not use the same Q scale as the SVF/EQ
            // implementations. Feeding them the 0.1..10 lookup result drives both into
            // sustained self-oscillation at the normal parameter maximum.
            tDiodeFilter_setQ(&filt->diodeFilter, 0.25f + (normalizedResonance * 3.25f)); // internal r: 0.5..7.0
            // making sure it doesn't self-oscillate makes sense, but pushing the diode filter to its limits sounds very cool.
            // Also I never got it to self-oscillate in my old version of FilterModule -Matt
            break;
        case FiltTypePeak:
            tVZFilterBell_setBandwidth(&filt->bellFilter, q * 4.f); // i feel like something else should be done here, or maybe nothing -Matt
            break;
        case FiltTypeHighShelf:
            tVZFilterHS_setResonance(&filt->highShelfFilter, q);
            break;
        case FiltTypeLowShelf:
            tVZFilterLS_setResonance(&filt->lowShelfFilter, q);
            break;
        case FiltTypeNotch:
            tVZFilterBR_setResonance(&filt->notchFilter, q);
            break;
        case FiltTypeLadderLowpass:
            tLadderFilter_setQ(&filt->ladderFilter, 0.2f + (normalizedResonance * 3.6f)); // feedback below 4.0
            break;
        default:
            break;
    }
}

static void tFiltModule_resetNonlinearState(tFiltModule const filt, uint32_t const type)
{
    switch (type)
    {
        case FiltTypeDiodeLowpass:
        {
            //auto* diode = (tDiodeFilter*)filt->filters[type];
            tDiodeFilter diode = filt->diodeFilter;
            diode.zi = 0.0f;
            diode.s0 = diode.s1 = diode.s2 = diode.s3 = 0.0f;
            break;
        }

        case FiltTypeLadderLowpass:
        {
            //auto* ladder = (tLadderFilter*)filt->filters[type];

        	//is this what you were trying to do?? -JS
			filt->ladderFilter.b[0] = 0.0f;
			filt->ladderFilter.b[1] = 0.0f;
			filt->ladderFilter.b[2] = 0.0f;
			filt->ladderFilter.b[3] = 0.0f;

            break;
        }
        default:
            break;
    }

}


void tFiltModule_initToPool(void** const filt, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* m = *mempool;
    _tFiltModule* FiltModule =(_tFiltModule *) ( *filt = (_tFiltModule*) mpool_alloc(sizeof(_tFiltModule), m));
#ifndef __cplusplus
    memcpy(FiltModule->header.params, params, FiltNumParams*sizeof(float));

#endif
    FiltModule->header.uniqueID = id;
    FiltModule->mempool = m;
    FiltModule->gain = 1.0f;
    FiltModule->gainKnob = 1.0f;
    FiltModule->resonanceKnob = 0.5f;
    FiltModule->cutoffKnob = 1000.0f;
    FiltModule->keyFollow = 0.0f;

    FiltModule->invSr = m->leaf->invSampleRate;
    FiltModule->sr = m->leaf->sampleRate;

    FiltModule->mix = 1.0f; //currently the mix sliders aren't attached

    tSlopeRamp_init(m->leaf, &FiltModule->gainSmoother, SMOOTH_SLOPE_MULTIPLIER * TEN_DB_AMPLITUDE, 1.f);
    tSlopeRamp_init(m->leaf, &FiltModule->cutoffSmoother, SMOOTH_SLOPE_MULTIPLIER * 20000.f, 1000.0f);
    tSlopeRamp_init(m->leaf, &FiltModule->keyFollowSmoother, SMOOTH_SLOPE_MULTIPLIER, 0.f);
    tSlopeRamp_init(m->leaf, &FiltModule->qSmoother, SMOOTH_SLOPE_MULTIPLIER, 0.5f);
    tSlopeRamp_init(m->leaf, &FiltModule->mixSmoother, SMOOTH_SLOPE_MULTIPLIER, 1.0f);

    tSVF_init(m->leaf, &FiltModule->lowPassFilter, SVFTypeLowpass, 10000.0f, 0.5f);
    tSVF_init(m->leaf, &FiltModule->highPassFilter, SVFTypeHighpass, 100.0f, 0.5f);
    tSVF_init(m->leaf, &FiltModule->bandPassFilter, SVFTypeBandpass, 100.0f, 0.5f);
    tDiodeFilter_init(m->leaf, &FiltModule->diodeFilter, 10000.0f, 0.5f);
    tFiltModule_resetNonlinearState(FiltModule, FiltTypeDiodeLowpass);

    tVZFilterBell_init(m->leaf, &FiltModule->bellFilter, 100.0f, 25.f, 1.0f);
    tVZFilterHS_init(m->leaf, &FiltModule->highShelfFilter, 100.0f, 0.5f, 1.0f);
    tVZFilterLS_init(m->leaf, &FiltModule->lowShelfFilter, 100.0f, 0.5f, 1.0f);
    tVZFilterBR_init(m->leaf, &FiltModule->notchFilter, 100.0f, 0.5f);
    tLadderFilter_init(m->leaf, &FiltModule->ladderFilter, 100.0f, 0.5f);
    tFiltModule_resetNonlinearState(FiltModule, FiltTypeLadderLowpass);


    if (theTables->gainAmpTable == NULL)
    {
    	tLookupTable_create(&m->leaf->mempool, &theTables->gainAmpTable);
    	tLookupTable_init (m->leaf, theTables->gainAmpTable, 0.f, TWELVE_DB_AMPLITUDE, 1.f, GAIN_AMP_TABLE_SIZE);
    }
    FiltModule->gainAmpTable = theTables->gainAmpTable;

    if (theTables->resTable == NULL)
    {
    	tLookupTable_create(&m->leaf->mempool,&theTables->resTable);
    	tLookupTable_init(m->leaf, theTables->resTable,  0.0f, 10.0f, 0.5f, RES_TABLE_SIZE);
    }
    FiltModule->resTable = theTables->resTable;

    if (theTables->filtFreqTable == NULL)
    {
        tLookupTable_create(&m->leaf->mempool,&theTables->filtFreqTable);
        tLookupTable_init(m->leaf, theTables->filtFreqTable, 0.0f, 20000.f, 1000.f, FILT_FREQ_TABLE_SIZE);
    }
    FiltModule->filtFreqTable = theTables->filtFreqTable;

    if (theTables->mtofTable == NULL)
    {
    	tLookupTable_create(&m->leaf->mempool, &theTables->mtofTable);
    	tLookupTable_init (m->leaf, theTables->mtofTable, 0.f, 0.f, 0.f, MTOF_TABLE_SIZE);
    	LEAF_generate_mtof (theTables->mtofTable->table, 0, LEAF_MODULE_MAX_MIDI_NOTE, MTOF_TABLE_SIZE);
    }
    FiltModule->mtofTable = theTables->mtofTable;

    if (theTables->ftomTable == NULL)
    {
        tLookupTable_create(&m->leaf->mempool, &theTables->ftomTable);
        tLookupTable_init (m->leaf, theTables->ftomTable, 0.f, 0.f, 0.f, FTOM_TABLE_SIZE);
        LEAF_generate_ftom (theTables->ftomTable->table, 0.0f, 20000.0f, FTOM_TABLE_SIZE);
    }
    FiltModule->ftomTable = theTables->ftomTable;

    FiltModule->filtType = FiltTypeLowpass;

    FiltModule->header.moduleType = ModuleTypeFilterModule;
    //must set filter type before setting the parameters (or they get set in the wrong sub-filter
    #ifndef __cplusplus
    tFiltModule_setType(FiltModule, (uint8_t)(FiltModule->header.params[FiltType] * 8.5f));

    for (int i = 0; i < FiltNumParams; i++)
    {
    	tFiltModule_setParameter(FiltModule, i, FiltModule->header.params[i]);

    }

#endif
    FiltModule->inputNote = 60.0f;
}

void tFiltModule_free(void** const filt)
{
    _tFiltModule* FiltModule =(_tFiltModule*) *filt;

    mpool_free((char*)FiltModule, FiltModule->mempool);
}



// tick function
void tFiltModule_tick (tFiltModule const filt)
{
    const float input = filt->header.inputs[0]; // use previous input here?
    filt->header.inputs[0] = 0.0f; // VERY IMPORTANT ! for all LEAFModules in ES

    filt->keyFollow = tSlopeRamp_tick(&filt->keyFollowSmoother);

    float knobInMIDIPitch = LEAF_interpolateTableLookupFunction((filt->cutoffFreq * 0.00005f), filt->ftomTable); //divide by 20000.0f

    if (knobInMIDIPitch < 0.0f)
    {
    	knobInMIDIPitch = 0.0f; //remove negative numbers from ftom function output
    }

    knobInMIDIPitch = LEAF_clip(0.0f, knobInMIDIPitch + (filt->keyFollow * filt->inputNote), 136.0f);


    float output = LEAF_interpolateTableLookupFunction(( knobInMIDIPitch) * INV_LEAF_MODULE_MAX_MIDI_NOTE, filt->mtofTable); // divide by 136
    //float output = filt->keyFollow * filt->mtofTable->table[(uint32_t)(((filt->inputNote)*0.00787402f)*16383.0f)]; //divide by 127
    output = LEAF_clip(20.0f, output, 19000.0f);

    filt->currFreq = output;

    switch (filt->filtType)
    {
        case FiltTypeLowpass:
            tSVF_setFreq(&filt->lowPassFilter, filt->currFreq);
            output = tSVF_tick(&filt->lowPassFilter, input) * filt->gain;
            break;
        case FiltTypeHighpass:
            tSVF_setFreq(&filt->highPassFilter, filt->currFreq);
            output = tSVF_tick(&filt->highPassFilter, input) * filt->gain;
            break;
        case FiltTypeBandpass:
            tSVF_setFreq(&filt->bandPassFilter, filt->currFreq);
            output = tSVF_tick(&filt->bandPassFilter, input) * filt->gain;
            break;
        case FiltTypeDiodeLowpass:
            tDiodeFilter_setFreq(&filt->diodeFilter, filt->currFreq);
            output = tDiodeFilter_tickEfficient(&filt->diodeFilter, input) * filt->gain;
            break;
        case FiltTypePeak:
            tVZFilterBell_setFreq(&filt->bellFilter, filt->currFreq);
            output = tVZFilterBell_tick(&filt->bellFilter, input) ; // bell filter is extremely loud some reason //probably needs it's gain parameter to be set or initialized-JS
            break;
        case FiltTypeHighShelf:
            tVZFilterHS_setFreq(&filt->highShelfFilter, filt->currFreq);
            output = tVZFilterHS_tick(&filt->highShelfFilter, input) ; // this one is also incredibly loud  //probably needs it's gain parameter to be set or initialized-JS
            break;
        case FiltTypeLowShelf:
            tVZFilterLS_setFreq(&filt->lowShelfFilter, filt->currFreq);
            output = tVZFilterLS_tick(&filt->lowShelfFilter, input) ;
            break;
        case FiltTypeNotch:
            tVZFilterBR_setFreq(&filt->notchFilter, filt->currFreq);
            output = tVZFilterBR_tick(&filt->notchFilter, input) * filt->gain;
            break;
        case FiltTypeLadderLowpass:
            tLadderFilter_setFreq(&filt->ladderFilter, filt->currFreq);
            // LEAF's ladder adds a fixed 0.015 bias internally. Cancel it here so a
            // filter module cannot become an audio source when its input is silent.
            output = tLadderFilter_tick(&filt->ladderFilter, input - 0.015f) * filt->gain;
            break;
        default:
            output = input;
            break;
    }

    filt->header.outputs[0] = (input * (1.f - filt->mix)) + (filt->mix * output);
}

// Modulatable setters

void tFiltModule_setParameter(tFiltModule const filt, FiltParams param_type, float input)
{
	switch (param_type) {
	    case FiltEventWatchFlag:
	        break;
	    case FiltMidiPitch:
	        filt->inputNote = input * 127.0f;
	        //tFiltModule_setFreq(filt, filt->mtofTable->table[(int)((input/127)*16383)]);
		    break;
	    case FiltCutoff:
	        filt->cutoffKnob = input;
	        filt->cutoffFreq = LEAF_interpolateTableLookupFunction(input, filt->filtFreqTable);
	        //filt->cutoffFreq = filt->filtFreqTable->table[(uint32_t)(input * filt->filtFreqTable->tableSize-1)];
	        //tSlopeRamp_setDest(&filt->cutoffSmoother, filt->filtFreqTable->table[(uint32_t)(input * filt->filtFreqTable->tableSize-1)]);
	        //tSlopeRamp_setDest(&filt->cutoffSmoother, mtof(input*127.0f));
		    break;
	    case FiltGain:
	        filt->gainKnob = input;
	        //tSlopeRamp_setDest(&filt->gainSmoother, input);
	        tFiltModule_setGain(filt, input);
		    break;
	    case FiltResonance:
	        //tSlopeRamp_setDest(&filt->qSmoother, input);
	        tFiltModule_setRes(filt, input);
		    break;
	    case FiltKeyfollow:
	        tSlopeRamp_setDest(&filt->keyFollowSmoother, input);
		    break;
	    case FiltType:
	        tFiltModule_setType(filt, (uint8_t)(input*8.5f));
		    break;
	    case FiltMix:
	        //filt->mixSmoother.dest = input;
	        filt->mix = input;
	        break;
	    default:
		    break;
	}
}

void tFiltModule_setFreq (tFiltModule const filt, float const freqInput)
{
    filt->currFreq = freqInput;
}

void tFiltModule_setMix (tFiltModule const filt, float mix)
{
    filt->mix = mix;
}

void tFiltModule_setType(tFiltModule const filt, uint16_t const input)
{
    filt->filtType = 1 << input;
    tFiltModule_setRes(filt, filt->resonanceKnob);
    tFiltModule_setGain(filt, filt->gainKnob);
    tFiltModule_resetNonlinearState(filt, filt->filtType);
}

void tFiltModule_setSampleRate (tFiltModule const filt, float const sr)
{
    filt->sr = sr;
    filt->invSr = 1.0f / sr;
    tSVF_setSampleRate(&filt->lowPassFilter, sr);
    tSVF_setSampleRate(&filt->highPassFilter, sr);
    tSVF_setSampleRate(&filt->bandPassFilter, sr);
    tDiodeFilter_setSampleRate(&filt->diodeFilter, sr);
    tVZFilterBell_setSampleRate(&filt->bellFilter, sr);
    tVZFilterHS_setSampleRate(&filt->highShelfFilter, sr);
    tVZFilterLS_setSampleRate(&filt->lowShelfFilter, sr);
    tVZFilterBR_setSampleRate(&filt->notchFilter, sr);
    tLadderFilter_setSampleRate(&filt->ladderFilter, sr);
}
