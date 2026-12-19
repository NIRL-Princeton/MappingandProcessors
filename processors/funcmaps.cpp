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
        (createModuleFunc) tOscModule_init,
        (createModuleFunc) tFiltModule_init,
        (createModuleFunc) tEnvModule_init,
        (createModuleFunc) tLFOModule_init,
        (createModuleFunc) tStringModule_init,
        (createModuleFunc) tVCAModule_init,
        (createModuleFunc) tSoftClipModule_init,
        (createModuleFunc) tDelayModule_init,
        (createModuleFunc) tNoiseModule_init,
        (createModuleFunc) tSimpNoiseModule_init,
        (createModuleFunc) tPerlNoiseModule_init,
        (createModuleFunc) tSineModule_init,
        (createModuleFunc) tSampleAndHoldModule_init,
        (createModuleFunc) tSimpleEnvModule_init,
        (createModuleFunc) tADEnvModule_init,
        (createModuleFunc) tControlModule_init,
        (createModuleFunc) tWCOscModule_init,
        (createModuleFunc) tWCOsc2Module_init,
        (createModuleFunc) tTubeDistortionModule_init,
        (createModuleFunc) tWavefolderModule_init,
        (createModuleFunc) tNonlinearShaperModule_init,
        (createModuleFunc) tTubeDistortion2Module_init,
        (createModuleFunc) tStringBModule_init,
        (createModuleFunc) tStringCModule_init,
        (createModuleFunc) tMIDIPitchControlModule_init,
        (createModuleFunc) tOscHQModule_init,
        (createModuleFunc) tCompressorAModule_init,
        (createModuleFunc) tCompressorBModule_init,
        (createModuleFunc) tDelayDigitalModule_init,
        (createModuleFunc) tDCBlockerModule_init,
        (createModuleFunc) tMackieModule_init,
        (createModuleFunc) tBitCrushModule_init,
        (createModuleFunc) tShaperPolyModule_init,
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
