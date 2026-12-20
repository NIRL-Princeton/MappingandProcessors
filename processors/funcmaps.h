//
// Created by Davis Polito on 7/11/24.
//

#ifndef UNTITLED_FUNCMAPS_H
#define UNTITLED_FUNCMAPS_H
#include "EnvModule.h"
#include "FilterModule.h"
#include "LFOModule.h"
#include "SimpleOscModule.h"
#include "OscHQModule.h"
#include "StringModule.h"
#include "StringBModule.h"
#include "StringCModule.h"
#include "VCAModule.h"
#include "SoftClipModule.h"
#include "DCBlockerModule.h"
#include "MackieModule.h"
#include "BitCrushModule.h"
#include "ShaperPolyModule.h"
#include "CompressorAModule.h"
#include "CompressorBModule.h"
#include "DelayModule.h"
#include "DelayDigitalModule.h"
#include "NoiseModule.h"
#include "SimpleNoiseModule.h"
#include "PerlinNoiseModule.h"
#include "SineModule.h"
#include "SampleAndHoldModule.h"
#include "SimpleEnvModule.h"
#include "ADEnvModule.h"
#include "ControlModule.h"
#include "MIDIPitchControlModule.h"
#include "WestCoastOscModule.h"
#include "WestCoast2Module.h"
#include "TubeDistortionModule.h"
#include "TubeDistortion2Module.h"
#include "WavefolderModule.h"
#include "NonlinearShaperModule.h"

#include "defs.h"

typedef void (*createModuleFunc)(void** const module, float* const params, float id, LEAF* const leaf,
                                 LeafModuleTableCollection* tables);

#ifdef __cplusplus
namespace leaf
{
#endif
    //each file that includes this will getits own copy of it. this wastes memory. Should find a singleton style solution
    extern createModuleFunc module_init_map[];

#ifdef __cplusplus
}
        #endif
#endif //UNTITLED_FUNCMAPS_H
