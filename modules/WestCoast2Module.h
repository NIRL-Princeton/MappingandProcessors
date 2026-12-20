//
// Created by Matthew McWeeney on 8/3/26.
//

#ifndef ELECTORSYNTH_WESTCOAST2MODULE_H
#define ELECTORSYNTH_WESTCOAST2MODULE_H

#include "leaf.h"
#include "defs.h"
#include "leaf-mempool.h"
#include "leaf-oscillators.h"
#include "leaf-envelopes.h"

typedef enum {
    WCOsc2EventWatchFlag,
    WCOsc2Harmonic,
    WCOsc2PitchFine,
    WCOsc2Pitch,
    WCOsc2Odd,
    WCOsc2Even,
    WCOsc2Amp,
    WCOsc2Gain,
    WCOsc2NumParams
} WCOsc2Params;

typedef struct _tWCOsc2Module {
    ModuleHeader header;

    tNonlinearShaperOscillator theOscO;
    tNonlinearShaperOscillator theOscE;

    float note;
    float pitchFine;
    float harmonicMultiplier;
    float shaperIndexO;
    float shaperIndexE;
    float gain;
    float amp;
    tLookupTable* gainAmpTable;
    tLookupTable* mtofTable;
    tLookupTable* shaperTableO;
    tLookupTable* shaperTableE;
    float sr;
    float invSr;

    tMempool* mempool;
} _tWCOsc2Module;

typedef _tWCOsc2Module* tWCOsc2Module;

void tWCOsc2Module_init(void** const osc, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tWCOsc2Module_initToPool(void** const osc, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tWCOsc2Module_free(void** const osc);
void tWCOsc2Module_setParameter(tWCOsc2Module const osc, WCOsc2Params param_type, float input);
void tWCOsc2Module_tick(tWCOsc2Module const osc);
void tWCOsc2Module_setSampleRate(tWCOsc2Module const osc, float sr);

#endif // ELECTORSYNTH_WESTCOAST2MODULE_H
