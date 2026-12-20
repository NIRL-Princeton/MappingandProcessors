#ifndef NONLINEARSHAPERMODULE_H
#define NONLINEARSHAPERMODULE_H

#include "leaf.h"
#include "defs.h"
#include "leaf-mempool.h"
#include "leaf-filters.h"
#include "leaf-envelopes.h"

typedef enum {
    NonlinearShaperEventWatchFlag,
    NonlinearShaperInputGain,
    NonlinearShaperOffset,
    NonlinearShaperDrive,
    NonlinearShaperOutputGain,
    NonlinearShaperMix,
    NonlinearShaperNumParams
} NonlinearShaperModuleParams;

typedef struct _tNonlinearShaperModule {
    ModuleHeader header;
    float drive;
    float inputGain;
    float outputGain;
    float offset;
    float wet;
    float dry;
    tHighpass highpass;
    tLookupTable* gainAmpTable;
    tMempool* mempool;
} _tNonlinearShaperModule;

typedef _tNonlinearShaperModule* tNonlinearShaperModule;

void tNonlinearShaperModule_init(void** const module, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tNonlinearShaperModule_initToPool(void** const module, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tNonlinearShaperModule_free(void** const module);
void tNonlinearShaperModule_tick(tNonlinearShaperModule const module);
void tNonlinearShaperModule_setParameter(tNonlinearShaperModule const module, int parameter_id, float input);
void tNonlinearShaperModule_setSampleRate(tNonlinearShaperModule const module, float sr);

#endif
