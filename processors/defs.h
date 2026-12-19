/**********************************************************************/
/*                       Macros and TypeDefs                          */
/*              Authors: Davis Polito and Joshua Warner               */
/**********************************************************************/

#ifndef DEFS_HEADER
#define DEFS_HEADER
#ifdef __cplusplus
    #include <atomic>
    #define ATOMIC_FLOAT std::atomic<float>
#define CPPDEREF *
#define LEAF_NAMESPACE leaf::
#else
#define LEAF_NAMESPACE
#define CPPDEREF
    #define ATOMIC_FLOAT float
#endif
#ifdef __cplusplus

extern "C" {
#endif
#include <stdint.h>
// Universal smoothing time in ms for knobs
#define SMOOTH_TIME_MS 15.f
    #define SMOOTH_SLOPE_MULTIPLIER 1.0f
//#define SMOOTH_SLOPE_MULTIPLIER 0.0075f // per sample
#define TEN_DB_AMPLITUDE 3.1623f
#define TWELVE_DB_AMPLITUDE 3.981f

// Maximum number of parameters for a processors object
#define MAX_NUM_PARAMS 16
#define MAX_NUM_MODULES 30
#define MAX_NUM_MAPPINGS 30
#define MAX_NUM_AUDIO_CONNECTIONS 30

#define LEAF_MODULE_MAX_MIDI_NOTE 136
#define INV_LEAF_MODULE_MAX_MIDI_NOTE 0.00735294f

#define LEAF_MODULE_MTOF_TABLE_SIZE 16384
#define LEAF_MODULE_FTOM_TABLE_SIZE 16384

#define EXP_BUFFER_SIZE 2048
#define DECAY_EXP_BUFFER_SIZE 2048


// Maximum number of processors sources for a mapping object
#define MAX_NUM_SOURCES 3
#define MAX_NUM_VOICES 12

#define EVENT_WATCH_INDEX 0
#define MAX_EVENT_LISTENERS 30
// Defines 'pTickFunction' to be the name of a new function pointer type
typedef void (*tTickFuncReturningVoid)(void*, float*); // used for processors (don't return audio because that will be stored in the modules' output array

typedef float (*tTickFuncReturningFloat)(void*); //used inside modules to wrap internal tick functions as function pointers

    typedef float (*tTickFuncFloatInReturningFloat)(void*, float in); //used inside modules to wrap internal tick functions as function pointers


typedef enum {
    ModuleTypeOscModule,
    ModuleTypeLFOModule,
    ModuleTypeEnvModule,
    ModuleTypeFilterModule,
    ModuleTypeStringModule,
    ModuleTypeVCAModule,
    ModuleTypeSoftClipModule,
    ModuleTypeDelayModule,
    ModuleTypeNoiseModule,
    ModuleTypeSimpNoiseModule,
    ModuleTypePerlNoiseModule,
    ModuleTypeSineModule,
    ModuleTypeSampleAndHoldModule,
    ModuleTypeSimpleEnvModule,
    ModuleTypeADEnvModule,
    ModuleTypeControlModule,
    ModuleTypeStringBModule,
    ModuleTypeStringCModule,
	ModuleTypeWCOscModule,
    ModuleTypeWCOsc2Module,
    ModuleTypeTubeDistortionModule,
    ModuleTypeWavefolderModule,
    ModuleTypeNonlinearShaperModule,
    ModuleTypeTubeDistortion2Module,
    ModuleTypeMIDIPitchControlModule,
    ModuleTypeOscHQModule,
    ModuleTypeCompressorAModule,
    ModuleTypeCompressorBModule,
    ModuleTypeDelayDigitalModule,
    ModuleTypeDCBlockerModule,
    ModuleTypeMackieModule,
    ModuleTypeBitCrushModule,
    ModuleTypeShaperPolyModule,
	NumModuleTypes

} ModuleType;

typedef enum {
    FULLPRESETTAG,
    MAPTAG
} BYTETAGS;

typedef struct ModuleHeader {
    uint32_t moduleType;
    uint32_t uniqueID;
    ATOMIC_FLOAT CPPDEREF params[MAX_NUM_PARAMS];
    ATOMIC_FLOAT inputs[1];
    ATOMIC_FLOAT outputs[1];
} ModuleHeader;

#ifdef __cplusplus
}
#endif
#endif
