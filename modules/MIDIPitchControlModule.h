#ifndef MIDIPITCHCONTROLMODULE_H
#define MIDIPITCHCONTROLMODULE_H

#include "leaf.h"
#include "defs.h"
#include "leaf-mempool.h"

typedef enum {
    MIDIPitchControlEventWatchFlag,
    MIDIPitchControlPitch,
    MIDIPitchControlMin,
    MIDIPitchControlMax,
    MIDIPitchControlNumParams
} MIDIPitchControlParams;

typedef struct _tMIDIPitchControlModule {
    ModuleHeader header;
    float MIDIMin;
    float MIDIMax;
    float MIDIPitch;
    float MIDIdiv;
    tMempool* mempool;
} _tMIDIPitchControlModule;

typedef _tMIDIPitchControlModule* tMIDIPitchControlModule;

void tMIDIPitchControlModule_init(void** const ctl, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tMIDIPitchControlModule_initToPool(void** const ctl, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tMIDIPitchControlModule_free(void** const ctl);
void tMIDIPitchControlModule_setParameter(tMIDIPitchControlModule const ctl, int param_type, float input);
void tMIDIPitchControlModule_setSampleRate(tMIDIPitchControlModule const ctl, float sr);
void tMIDIPitchControlModule_tick(tMIDIPitchControlModule const ctl);

#endif
