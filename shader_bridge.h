
#pragma once

#pragma once

#include <stdint.h>
#include "isasl.h"

static ISASL* g_ExtGrafikSASL = nullptr;
static int g_ExtGrafikUniforms[30] = {};

static const char* g_ExtGrafikUniformNames[30] = {
    "ExtGrafik_ResolutionScale",
    "ExtGrafik_AAMethod",
    "ExtGrafik_MSAASamples",
    "ExtGrafik_FXAAQuality",
    "ExtGrafik_SMAAQuality",
    "ExtGrafik_Sharpening",
    "ExtGrafik_Anisotropic",
    "ExtGrafik_TextureQuality",
    "ExtGrafik_Mipmap",
    "ExtGrafik_TextureLOD",
    "ExtGrafik_TextureEnhancement",
    "ExtGrafik_ShadowQuality",
    "ExtGrafik_ShadowFilter",
    "ExtGrafik_AOMethod",
    "ExtGrafik_AOQuality",
    "ExtGrafik_Bloom",
    "ExtGrafik_HDR",
    "ExtGrafik_ColorCorrection",
    "ExtGrafik_WaterReflection",
    "ExtGrafik_SSR",
    "ExtGrafik_ReflectionQuality",
    "ExtGrafik_ReflectionResolution",
    "ExtGrafik_RenderQuality",
    "ExtGrafik_ShaderQuality",
    "ExtGrafik_PostProcessing",
    "ExtGrafik_DepthOfField",
    "ExtGrafik_Vignette",
    "ExtGrafik_ChromaticAberration",
    "ExtGrafik_MotionBlur",
    "ExtGrafik_ToneMapping"
};

inline bool InitExtGrafikShaderBridge(int* values)
{
    if (!values)
        return false;

    g_ExtGrafikSASL = (ISASL*)GetInterface("SASL");

    if (!g_ExtGrafikSASL)
        return false;

    if (g_ExtGrafikSASL->GetFeaturesVersion() < 1)
        return false;

    for (int i = 0; i < 30; ++i)
    {
        g_ExtGrafikUniforms[i] =
            g_ExtGrafikSASL->RegisterUniform(
                g_ExtGrafikUniformNames[i],
                UNIFORM_INT,
                1,
                true,
                &values[i]
            );

        if (g_ExtGrafikUniforms[i] < 0)
            return false;
    }

    return true;
}

