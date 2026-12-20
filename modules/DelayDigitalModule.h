//
// Created by Myra Norton on 1/22/26.
//

#ifndef ELECTORSYNTH_DELAYDIGITALMODULE_H
#define ELECTORSYNTH_DELAYDIGITALMODULE_H


#include "leaf.h"
#include "defs.h"
#include "leaf-mempool.h"
#include "leaf-delay.h"

typedef enum {
    DelayDigitalEventWatchFlag,
    DelayDigitalTime,
    DelayDigitalGain,
    DelayDigitalMix,
    DelayDigitalNumParams
} DelDigitalParams;


typedef struct _tDelayDigitalModule {
    ModuleHeader header;
    tLagrangeDelay* theDelay;
    float amp;
    float dry;
    float wet;
    float sr;
    float invSr;
    float srMS;
    float time;
    tLookupTable* gainAmpTable;
    tLookupTable* delayTimeTable;
    tMempool* mempool;
} _tDelayDigitalModule;

typedef _tDelayDigitalModule* tDelayDigitalModule;

//init module
void tDelayDigitalModule_init(void** const delay, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tDelayDigitalModule_initToPool(void** const delay, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);

void tDelayDigitalModule_free(void** const delay);

// tick
void tDelayDigitalModule_tick (tDelayDigitalModule const delay);

void tDelayDigitalModule_setParameter(tDelayDigitalModule const delay, DelDigitalParams param_type,float input);


void tDelayDigitalModule_setSampleRate (tDelayDigitalModule const delay, float sr);

#endif // ELECTORSYNTH_DELAYDIGITALMODULE_H
