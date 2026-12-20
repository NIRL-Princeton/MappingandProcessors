//
// Created by Matthew McWeeney on 9/3/26.
//

#include "SimpleEnvModule.h"

//#include <cstdio>

#include "string.h"
#include <assert.h>

void tSimpleEnvModule_init (void** const env, float* params, float id, LEAF* const leaf, LeafModuleTableCollection* theTables)
{
    tSimpleEnvModule_initToPool (env, params, id, &leaf->mempool, theTables);
}

void tSimpleEnvModule_free (void** const env)
{
    _tSimpleEnvModule* SimpleEnvModule = (_tSimpleEnvModule*) (*env);
    mpool_free ((char*) SimpleEnvModule, SimpleEnvModule->mempool);
}
//tick function
void tSimpleEnvModule_tick (tSimpleEnvModule const env)
{

    float out = tADSRE_tick (&env->theEnv);
    env->header.outputs[0] = out;
    //printf("%f\n", out);
}

//special noteOnFunction
void tSimpleEnvModule_onNoteOn (tSimpleEnvModule const env, float velocity)
{
    float envVel = velocity;
    if (velocity > 0.005f)
    {
        //velocity sensitivity from mystran on KVR forum
        // this would be a parameter from 0 to some maximum
        // I just tried 20 and it feels like a nice default

        float velocity_dB_scale = 40.0f * env->velSense;

        // map midi velocities [0, 127] to [0, 1] doubles
        // MIDI velocity 0 has already been converted to note off
        // but it doesn't really make any huge difference

        // velo_level is the constant to scale the note with
        float velo_level = powf(10.0f, velocity_dB_scale*(velocity - 0.7f) * 0.025f); //divide by 40 equals  * 0.025f

        tADSRE_on (&env->theEnv, velo_level);
    }
    else
    {
        tADSRE_off (&env->theEnv);
    }
}



void tSimpleEnvModule_setParameter (tSimpleEnvModule const env, int parameter_id, float input)
{
    switch (parameter_id)
    {
        case SimpEnvEventWatchFlag:
        {
            // handled by onnoteon listener
            break;
        }

        case SimpEnvAttack:
        {

            float const theValue = LEAF_interpolateTableLookupFunction(input, env->envTimeTable);
            tADSRE_setAttack (&env->theEnv, theValue);
            //printf("Attack: %f\n", theValue + 0.001f);
            break;

        }

        case SimpEnvDecay:
        {

            float const theValue = LEAF_interpolateTableLookupFunction(input, env->envTimeTable);
            tADSRE_setDecay (&env->theEnv, theValue);
            break;

        }

        case SimpEnvSustain:
        {
            tADSRE_setSustain (&env->theEnv, input);
            //printf("Sustain: %f\n", input);
            break;
        }

        case SimpEnvRelease:
        {

            float const theValue = LEAF_interpolateTableLookupFunction(input, env->envTimeTable);
            tADSRE_setRelease (&env->theEnv, theValue);
            break;

        }

        case SimpEnvLeak:
        {
            tADSRE_setLeakFactor (&env->theEnv, 0.99995f + 0.00005f * (1.f - input));
            //printf("Leak: %f\n", 0.99995f + 0.00005f * (1.f - input));
            break;
        }

        case SimpEnvVelocitySense:
        {
            env->velSense = input;
            break;
        }

        case SimpEnvAttackShape:
        {
            if (input == 0.5f)
            {
                input = 0.5001f;
            }
            tADSRE_setAttackShape (&env->theEnv,input * 2.0f - 1.0f);
            break;
        }

        case SimpEnvDecayShape:
        {
            if (input == 0.5f)
            {
                input = 0.5001f;
            }
            tADSRE_setDecayShape (&env->theEnv,input * 2.0f - 1.0f);
            break;
        }

        default:
            break;
    }
}

void tSimpleEnvModule_initToPool (void** const env, float* const params, float id, tMempool** const mempool, LeafModuleTableCollection* theTables)
{
    tMempool* m = *mempool;
    _tSimpleEnvModule* SimpleEnvModule = (_tSimpleEnvModule*) (*env = (_tSimpleEnvModule*) mpool_alloc (sizeof (_tSimpleEnvModule), m));
    #ifndef __cplusplus
    memcpy (SimpleEnvModule->header.params, params, SimpEnvNumParams * sizeof(float));
    #endif __cplusplus
    SimpleEnvModule->mempool = m;

    SimpleEnvModule->header.uniqueID = id;


    tADSRE_set (&SimpleEnvModule->theEnv, 1.0f, 1000.0f, 1.0f, 1000.0f, 0.0, 0.0, (*mempool)->leaf);
    tADSRE_setSampleRate (&SimpleEnvModule->theEnv, m->leaf->sampleRate);
    //EnvModule->header.setterFunctions[EnvEventWatchFlag] = (tSetter) &tEnvModule_onNoteOn;
    if (theTables->envTimeTable == NULL)
    {
        tLookupTable_create (&m, &theTables->envTimeTable);
        tLookupTable_init ((*mempool)->leaf, theTables->envTimeTable, 0.0001f, 20000.f, 4000.f, ENV_TIME_TABLE_SIZE);
    }
    SimpleEnvModule->envTimeTable = theTables->envTimeTable;
    //tEnvModule_setTimeScalingTableLocation (EnvModule, (*mempool)->leaf->envTimeTable->table, 2048);

    SimpleEnvModule->header.moduleType = ModuleTypeSimpleEnvModule;
    #ifndef __cplusplus
    for (int i = 0; i < SimpEnvNumParams; i++)
    {
        tSimpleEnvModule_setParameter(SimpleEnvModule, i, SimpleEnvModule->header.params[i]);
    }
    #endif
}

void tSimpleEnvModule_setSampleRate (tSimpleEnvModule const env, float sr)
{
    tADSRE_setSampleRate (&env->theEnv, sr);
}