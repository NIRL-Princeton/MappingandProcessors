#ifndef WAVEFOLDERMODULE_H
#define WAVEFOLDERMODULE_H

#include "leaf.h"
#include "defs.h"
#include "leaf-mempool.h"
#include "leaf-filters.h"
#include "leaf-envelopes.h"

typedef enum {
    WavefolderEventWatchFlag,
    WavefolderInputGain,
    WavefolderOffset,
    WavefolderShape,
    WavefolderOutputGain,
    WavefolderMix,
    WavefolderNumParams
} WavefolderModuleParams;

typedef struct _tWavefolderModule {
    ModuleHeader header;
    float shape;
    float inputGain;
    float outputGain;
    float offset;
    float mix;
    float dry;
    tHighpass highpass;
    tLookupTable* gainAmpTable;
    tMempool* mempool;
} _tWavefolderModule;

typedef _tWavefolderModule* tWavefolderModule;

void tWavefolderModule_init(void** const module, float* const params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables);
void tWavefolderModule_initToPool(void** const module, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables);
void tWavefolderModule_free(void** const module);
void tWavefolderModule_tick(tWavefolderModule const module);
void tWavefolderModule_setParameter(tWavefolderModule const module, int parameter_id, float input);
void tWavefolderModule_setSampleRate(tWavefolderModule const module, float sr);

#endif
