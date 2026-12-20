#ifndef TUBEDISTORTION2MODULE_H
#define TUBEDISTORTION2MODULE_H

#include "leaf.h"
#include "defs.h"
#include "leaf-mempool.h"
#include "leaf-filters.h"
#include "leaf-envelopes.h"

typedef enum {
    TubeDistortion2EventWatchFlag,
    TubeDistortion2InputGain,
    TubeDistortion2Offset,
    TubeDistortion2Tube,
    TubeDistortion2OutputGain,
    TubeDistortion2Mix,
    TubeDistortion2NumParams
} TubeDistortion2ModuleParams;

typedef struct _tTubeDistortion2Module {
    ModuleHeader header;
    float offset;
    uint32_t nanCheck;
    tTubeDistortion2 distortion;
    tLookupTable* gainAmpTable;
    tMempool* mempool;
} _tTubeDistortion2Module;

typedef _tTubeDistortion2Module* tTubeDistortion2Module;

void tTubeDistortion2Module_init(void** const module, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tTubeDistortion2Module_initToPool(void** const module, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tTubeDistortion2Module_free(void** const module);
void tTubeDistortion2Module_tick(tTubeDistortion2Module const module);
void tTubeDistortion2Module_setParameter(tTubeDistortion2Module const module, int parameter_id, float input);
void tTubeDistortion2Module_setSampleRate(tTubeDistortion2Module const module, float sr);

#endif
