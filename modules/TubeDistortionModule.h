#ifndef TUBEDISTORTIONMODULE_H
#define TUBEDISTORTIONMODULE_H

#include "leaf.h"
#include "defs.h"
#include "leaf-mempool.h"
#include "leaf-filters.h"
#include "leaf-envelopes.h"

typedef enum {
    TubeDistortionEventWatchFlag,
    TubeDistortionInputGain,
    TubeDistortionOffset,
    TubeDistortionDrive,
    TubeDistortionWarmth,
    TubeDistortionAura,
    TubeDistortionOutputGain,
    TubeDistortionMix,
    TubeDistortionNumParams
} TubeDistortionModuleParams;

typedef struct _tTubeDistortionModule {
    ModuleHeader header;
    float inputGain;
    float offset;
    tTubeDistortion distortion;
    tLookupTable* gainAmpTable;
    tMempool* mempool;
} _tTubeDistortionModule;

typedef _tTubeDistortionModule* tTubeDistortionModule;

void tTubeDistortionModule_init(void** const module, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tTubeDistortionModule_initToPool(void** const module, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tTubeDistortionModule_free(void** const module);
void tTubeDistortionModule_tick(tTubeDistortionModule const module);
void tTubeDistortionModule_setParameter(tTubeDistortionModule const module, int parameter_id, float input);
void tTubeDistortionModule_setSampleRate(tTubeDistortionModule const module, float sr);

#endif
