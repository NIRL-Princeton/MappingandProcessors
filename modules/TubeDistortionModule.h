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
    TubeDistortionShape,
    TubeDistortionOutputGain,
    TubeDistortionMix,
    TubeDistortionNumParams
} TubeDistortionModuleParams;

typedef struct _tTubeDistortionModule {
    ModuleHeader header;
    float shapeDivider;
    float inputGain;
    float outputGain;
    float offset;
    float mix;
    tHighpass highpass;
    tLookupTable* gainAmpTable;
    tMempool* mempool;
} _tTubeDistortionModule;

typedef _tTubeDistortionModule* tTubeDistortionModule;

void tTubeDistortionModule_init(void** const module, float* const params, float id, LEAF* const leaf);
void tTubeDistortionModule_initToPool(void** const module, float* const params, float id, tMempool** const mempool);
void tTubeDistortionModule_free(void** const module);
void tTubeDistortionModule_tick(tTubeDistortionModule const module);
void tTubeDistortionModule_setParameter(tTubeDistortionModule const module, int parameter_id, float input);
void tTubeDistortionModule_setSampleRate(tTubeDistortionModule const module, float sr);

#endif
