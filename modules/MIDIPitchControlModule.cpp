#include "MIDIPitchControlModule.h"

#include <assert.h>
#include <string.h>

void tMIDIPitchControlModule_init(void** const ctl, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tMIDIPitchControlModule_initToPool(ctl, params, id, &leaf->mempool, theTables);
}

void tMIDIPitchControlModule_free(void** const ctl)
{
	_tMIDIPitchControlModule* module = (_tMIDIPitchControlModule*)*ctl;
    mpool_free((char*)module, module->mempool);
}

void tMIDIPitchControlModule_tick(tMIDIPitchControlModule const ctl)
{
    ctl->header.inputs[0] = 0.0f;
    ctl->header.outputs[0] = (ctl->MIDIPitch - ctl->MIDIMin) * ctl->MIDIdiv;
}

void tMIDIPitchControlModule_setSampleRate(tMIDIPitchControlModule const ctl, float sr)
{
    (void) ctl;
    (void) sr;
}


void tMIDIPitchControlModule_setParameter(tMIDIPitchControlModule const ctl, int parameter_id, float input)
{
    switch (parameter_id) {
        case MIDIPitchControlEventWatchFlag:
            break;
        case MIDIPitchControlMin:
            ctl->MIDIMin = lround(input * 127.0f);
            ctl->MIDIdiv = 1.0f /(ctl->MIDIMax - ctl->MIDIMin);
            break;
        case MIDIPitchControlMax:
            ctl->MIDIMax = lround(input * 127.0f);
            ctl->MIDIdiv = 1.0f /(ctl->MIDIMax - ctl->MIDIMin);
            break;
        case MIDIPitchControlPitch:
            ctl->MIDIPitch = input * 127.0f;
            break;
        default:
            break;
    }
}

void tMIDIPitchControlModule_initToPool(void** const ctl, float* const params, float id,
                                       tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* pool = *mempool;
    _tMIDIPitchControlModule* module = (_tMIDIPitchControlModule*)(*ctl =
        (_tMIDIPitchControlModule*)mpool_alloc(sizeof(_tMIDIPitchControlModule), pool));
#ifndef __cplusplus
    memcpy(module->header.params, params, MIDIPitchControlNumParams * sizeof(float));
#endif
    module->mempool = pool;
    module->header.uniqueID = id;
    module->MIDIMax = 127;
    module->MIDIMin = 0;
    module->MIDIPitch = 60.0f;
    module->MIDIdiv = 1.0f /(module->MIDIMax - module->MIDIMin);
    module->header.moduleType = ModuleTypeMIDIPitchControlModule;
#ifndef __cplusplus
    for (int i = 0; i < MIDIPitchControlNumParams; ++i)
        tMIDIPitchControlModule_setParameter(module, i, module->header.params[i]);
#endif
}
