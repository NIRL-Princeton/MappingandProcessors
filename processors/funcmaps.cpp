//
// Created by Davis Polito on 4/23/25.
//
//
// Created by Davis Polito on 2/13/25.
//
#include "funcmaps.h"

#ifdef __cplusplus
namespace leaf
{
#endif
    //createProcFunc proc_init_map[] = {
    //    (createProcFunc)tOscModule_processorInit,
    //    (createProcFunc)tOscModule_processorInit,
    //    (createProcFunc)tOscModule_processorInit};
    //createModuleFunc module_init_map[] = {
    //    (createModuleFunc)tOscModule_init,
    //    (createModuleFunc)tOscModule_init,
    //    (createModuleFunc)tOscModule_init};


    createModuleFunc module_init_map[] = {
        tOscModule_init,
        tFiltModule_init,
        tEnvModule_init,
        tLFOModule_init,
        tStringModule_init,
        tVCAModule_init,
        tSoftClipModule_init,
        tDelayModule_init,
        tNoiseModule_init,
        tSimpNoiseModule_init,
        tPerlNoiseModule_init,
        tSineModule_init,
        tSampleAndHoldModule_init,
        tSimpleEnvModule_init,
        tADEnvModule_init,
        tControlModule_init,
        tWCOscModule_init,
        tWCOsc2Module_init,
        tTubeDistortionModule_init,
        tWavefolderModule_init,
        tNonlinearShaperModule_init,
        tTubeDistortion2Module_init,
        tStringBModule_init,
        tStringCModule_init,
        tMIDIPitchControlModule_init,
        tOscHQModule_init,
        tCompressorAModule_init,
        tCompressorBModule_init,
        tDelayDigitalModule_init,
        tDCBlockerModule_init,
        tMackieModule_init,
        tBitCrushModule_init,
        tShaperPolyModule_init,
    };
//
//void createProcessor(float *params, tProcessor* proc,LEAF* leaf)
//{
//    float type = params[0];
//    float id = params[1];
//    float *module_params = &params[2];
//    void* mod;
//    module_init_map[(int)type](&mod, module_params, id, leaf);
//    proc_init_map[(int)type](mod, proc);
//}


#ifdef __cplusplus
}
#endif
