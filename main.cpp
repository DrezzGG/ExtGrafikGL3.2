#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>
#include "isautils.h"
#include "shader_bridge.h"

MYMODCFGNAME(
    com.drezz.extgrafikgl32,
    ExtGrafikGL3_2,
    0.4,
    DrezzGG,
    ExtGrafikGL3_2
)

NEEDGAME(com.rockstargames.gtasa)

BEGIN_DEPLIST()
    ADD_DEPENDENCY_VER(net.rusjj.gtasa.utils, 1.3)
END_DEPLIST()

// This file registers and saves graphics options.
// It does NOT implement the rendering effects yet.

enum SettingIndex
{
    RESOLUTION_SCALE,
    AA_METHOD,
    MSAA_SAMPLES,
    FXAA_QUALITY,
    SMAA_QUALITY,
    SHARPENING,
    ANISOTROPIC,
    TEXTURE_QUALITY,
    MIPMAP,
    TEXTURE_LOD,
    TEXTURE_ENHANCEMENT,
    SHADOW_QUALITY,
    SHADOW_FILTER,
    AO_METHOD,
    AO_QUALITY,
    BLOOM,
    HDR,
    COLOR_CORRECTION,
    WATER_REFLECTION,
    SSR,
    REFLECTION_QUALITY,
    REFLECTION_RESOLUTION,
    RENDER_QUALITY,
    SHADER_QUALITY,
    POST_PROCESSING,
    DEPTH_OF_FIELD,
    VIGNETTE,
    CHROMATIC_ABERRATION,
    MOTION_BLUR,
    TONE_MAPPING,
    SETTING_COUNT
};

struct SettingInfo
{
    const char* key;
    const char* section;
    int defaultValue;
    int maxValue;
};

static const SettingInfo settingInfo[SETTING_COUNT] =
{
    {"ResolutionScale",       "Rendering", 100, 150},
    {"AAMethod",              "AntiAliasing", 0, 3},
    {"MSAASamples",            "AntiAliasing", 0, 3},
    {"FXAAQuality",            "AntiAliasing", 1, 3},
    {"SMAAQuality",            "AntiAliasing", 1, 3},
    {"Sharpening",             "AntiAliasing", 0, 3},
    {"AnisotropicFiltering",    "Texture", 0, 4},
    {"TextureQuality",          "Texture", 1, 3},
    {"Mipmap",                  "Texture", 1, 1},
    {"TextureLODBias",          "Texture", 2, 4},
    {"TextureEnhancement",      "Texture", 0, 3},
    {"ShadowQuality",           "Lighting", 0, 4},
    {"ShadowFiltering",         "Lighting", 0, 2},
    {"AOMethod",                "Lighting", 0, 2},
    {"AOQuality",               "Lighting", 1, 3},
    {"Bloom",                   "Lighting", 0, 3},
    {"HDR",                     "Lighting", 0, 1},
    {"ColorCorrection",         "Lighting", 0, 1},
    {"WaterReflection",         "Reflection", 0, 3},
    {"SSR",                     "Reflection", 0, 3},
    {"ReflectionQuality",       "Reflection", 1, 3},
    {"ReflectionResolution",    "Reflection", 1, 3},
    {"RenderQuality",           "Rendering", 1, 3},
    {"ShaderQuality",           "Rendering", 1, 3},
    {"PostProcessing",          "Rendering", 0, 3},
    {"DepthOfField",            "Rendering", 0, 1},
    {"Vignette",                "Rendering", 0, 1},
    {"ChromaticAberration",     "Rendering", 0, 3},
    {"MotionBlur",              "Rendering", 0, 3},
    {"ToneMapping",             "Rendering", 0, 3}
};

static int values[SETTING_COUNT] = {};
static int* settingPointers[SETTING_COUNT] = {};
static int preset = 0;
static int* presetPointer = nullptr;

static ISAUtils* sautils = nullptr;
static eTypeOfSettings graphicsTab;

// --------------------------------------------------
// MENU LABELS
// --------------------------------------------------

static const char* presetOptions[] = {
    "OFF", "LOW", "MEDIUM", "ULTRA", "CUSTOM"
};

static const char* aaMethodOptions[] = {
    "OFF", "FXAA", "SMAA", "MSAA"
};

static const char* msaaOptions[] = {
    "OFF", "2X", "4X", "8X"
};

static const char* qualityOptions[] = {
    "LOW", "MEDIUM", "HIGH", "ULTRA"
};

static const char* sharpeningOptions[] = {
    "OFF", "LOW", "MEDIUM", "HIGH"
};

static const char* anisotropicOptions[] = {
    "OFF", "2X", "4X", "8X", "16X"
};

static const char* mipmapOptions[] = {
    "OFF", "ON"
};

static const char* lodOptions[] = {
    "-2", "-1", "0", "+1", "+2"
};

static const char* shadowQualityOptions[] = {
    "OFF", "LOW", "MEDIUM", "HIGH", "ULTRA"
};

static const char* shadowFilterOptions[] = {
    "HARD", "PCF", "SOFT"
};

static const char* aoMethodOptions[] = {
    "OFF", "SSAO", "HBAO"
};

static const char* onOffOptions[] = {
    "OFF", "ON"
};

static const char* effectQualityOptions[] = {
    "OFF", "LOW", "MEDIUM", "HIGH"
};

static const char* reflectionResolutionOptions[] = {
    "25%", "50%", "75%", "100%"
};

static const char* toneMappingOptions[] = {
    "OFF", "REINHARD", "ACES", "FILMIC"
};

// --------------------------------------------------
// CONFIG SAVE / LOAD
// --------------------------------------------------

static void SaveInt(const char* key, int value, const char* section)
{
    ConfigEntry* entry = cfg->Bind(key, value, section);
    if (!entry)
        return;

    entry->SetInt(value);
    cfg->ClearLast();
    cfg->Save();
}

static void SaveAllSettings()
{
    for (int i = 0; i < SETTING_COUNT; ++i)
        SaveInt(settingInfo[i].key, values[i], settingInfo[i].section);
}

static void MarkCustomPreset()
{
    preset = 4;

    if (presetPointer)
        *presetPointer = 4;

    SaveInt("GraphicsPreset", preset, "General");
}

static int ClampValue(int value, int maximum, int defaultValue)
{
    if (value < 0 || value > maximum)
        return defaultValue;
    return value;
}

// --------------------------------------------------
// PRESET APPLICATION
// --------------------------------------------------

static void ApplyPresetValues(int selectedPreset)
{
    for (int i = 0; i < SETTING_COUNT; ++i)
        values[i] = 0;

    // Keep the slider inside its valid 50-150 range even when effects are OFF.
    values[RESOLUTION_SCALE] = 100;

    if (selectedPreset == 1) // LOW
    {
        values[RESOLUTION_SCALE] = 75;
        values[AA_METHOD] = 1;          // FXAA
        values[FXAA_QUALITY] = 0;
        values[ANISOTROPIC] = 1;        // 2X
        values[TEXTURE_QUALITY] = 0;
        values[MIPMAP] = 1;
        values[SHADOW_QUALITY] = 1;
        values[AO_METHOD] = 0;
        values[BLOOM] = 0;
        values[RENDER_QUALITY] = 0;
        values[SHADER_QUALITY] = 0;
    }
    else if (selectedPreset == 2) // MEDIUM
    {
        values[RESOLUTION_SCALE] = 90;
        values[AA_METHOD] = 1;
        values[FXAA_QUALITY] = 1;
        values[ANISOTROPIC] = 2;        // 4X
        values[TEXTURE_QUALITY] = 1;
        values[MIPMAP] = 1;
        values[SHADOW_QUALITY] = 2;
        values[SHADOW_FILTER] = 1;      // PCF
        values[AO_METHOD] = 1;          // SSAO
        values[AO_QUALITY] = 0;
        values[BLOOM] = 1;
        values[COLOR_CORRECTION] = 1;
        values[WATER_REFLECTION] = 1;
        values[REFLECTION_QUALITY] = 1;
        values[REFLECTION_RESOLUTION] = 1;
        values[RENDER_QUALITY] = 1;
        values[SHADER_QUALITY] = 1;
        values[POST_PROCESSING] = 1;
    }
    else if (selectedPreset == 3) // ULTRA
    {
        values[RESOLUTION_SCALE] = 100;
        values[AA_METHOD] = 2;          // SMAA
        values[SMAA_QUALITY] = 3;
        values[SHARPENING] = 2;
        values[ANISOTROPIC] = 4;        // 16X
        values[TEXTURE_QUALITY] = 3;
        values[MIPMAP] = 1;
        values[TEXTURE_ENHANCEMENT] = 3;
        values[SHADOW_QUALITY] = 4;
        values[SHADOW_FILTER] = 2;
        values[AO_METHOD] = 1;          // SSAO
        values[AO_QUALITY] = 3;
        values[BLOOM] = 3;
        values[HDR] = 1;
        values[COLOR_CORRECTION] = 1;
        values[WATER_REFLECTION] = 3;
        values[SSR] = 2;
        values[REFLECTION_QUALITY] = 3;
        values[REFLECTION_RESOLUTION] = 3;
        values[RENDER_QUALITY] = 3;
        values[SHADER_QUALITY] = 3;
        values[POST_PROCESSING] = 3;
        values[DEPTH_OF_FIELD] = 1;
        values[VIGNETTE] = 1;
        values[CHROMATIC_ABERRATION] = 1;
        values[TONE_MAPPING] = 2;
    }

    for (int i = 0; i < SETTING_COUNT; ++i)
    {
        if (settingPointers[i])
            *settingPointers[i] = values[i];
    }

    SaveAllSettings();
}

static void OnPresetChanged(int oldValue, int newValue, void* data)
{
    if (newValue < 0 || newValue > 4)
        return;

    preset = newValue;

    if (newValue != 4)
        ApplyPresetValues(newValue);

    SaveInt("GraphicsPreset", preset, "General");
    logger->Info("Graphics preset updated.");
}

// --------------------------------------------------
// SETTING CALLBACKS
// --------------------------------------------------

#define DEFINE_SETTING_CALLBACK(functionName, settingIndex) \
static void functionName(int oldValue, int newValue, void* data) \
{ \
    values[settingIndex] = newValue; \
    MarkCustomPreset(); \
    SaveInt( \
        settingInfo[settingIndex].key, \
        newValue, \
        settingInfo[settingIndex].section \
    ); \
}

DEFINE_SETTING_CALLBACK(OnResolutionChanged, RESOLUTION_SCALE)
DEFINE_SETTING_CALLBACK(OnAAMethodChanged, AA_METHOD)
DEFINE_SETTING_CALLBACK(OnMSAAChanged, MSAA_SAMPLES)
DEFINE_SETTING_CALLBACK(OnFXAAChanged, FXAA_QUALITY)
DEFINE_SETTING_CALLBACK(OnSMAAChanged, SMAA_QUALITY)
DEFINE_SETTING_CALLBACK(OnSharpeningChanged, SHARPENING)
DEFINE_SETTING_CALLBACK(OnAnisotropicChanged, ANISOTROPIC)
DEFINE_SETTING_CALLBACK(OnTextureQualityChanged, TEXTURE_QUALITY)
DEFINE_SETTING_CALLBACK(OnMipmapChanged, MIPMAP)
DEFINE_SETTING_CALLBACK(OnTextureLODChanged, TEXTURE_LOD)
DEFINE_SETTING_CALLBACK(OnTextureEnhancementChanged, TEXTURE_ENHANCEMENT)
DEFINE_SETTING_CALLBACK(OnShadowQualityChanged, SHADOW_QUALITY)
DEFINE_SETTING_CALLBACK(OnShadowFilterChanged, SHADOW_FILTER)
DEFINE_SETTING_CALLBACK(OnAOMethodChanged, AO_METHOD)
DEFINE_SETTING_CALLBACK(OnAOQualityChanged, AO_QUALITY)
DEFINE_SETTING_CALLBACK(OnBloomChanged, BLOOM)
DEFINE_SETTING_CALLBACK(OnHDRChanged, HDR)
DEFINE_SETTING_CALLBACK(OnColorCorrectionChanged, COLOR_CORRECTION)
DEFINE_SETTING_CALLBACK(OnWaterReflectionChanged, WATER_REFLECTION)
DEFINE_SETTING_CALLBACK(OnSSRChanged, SSR)
DEFINE_SETTING_CALLBACK(OnReflectionQualityChanged, REFLECTION_QUALITY)
DEFINE_SETTING_CALLBACK(OnReflectionResolutionChanged, REFLECTION_RESOLUTION)
DEFINE_SETTING_CALLBACK(OnRenderQualityChanged, RENDER_QUALITY)
DEFINE_SETTING_CALLBACK(OnShaderQualityChanged, SHADER_QUALITY)
DEFINE_SETTING_CALLBACK(OnPostProcessingChanged, POST_PROCESSING)
DEFINE_SETTING_CALLBACK(OnDepthOfFieldChanged, DEPTH_OF_FIELD)
DEFINE_SETTING_CALLBACK(OnVignetteChanged, VIGNETTE)
DEFINE_SETTING_CALLBACK(OnChromaticAberrationChanged, CHROMATIC_ABERRATION)
DEFINE_SETTING_CALLBACK(OnMotionBlurChanged, MOTION_BLUR)
DEFINE_SETTING_CALLBACK(OnToneMappingChanged, TONE_MAPPING)

// --------------------------------------------------
// REGISTER MENU
// --------------------------------------------------

#define ADD_CHOICE(index, label, options, maxValue, callback) \
    do { \
        int id = sautils->AddClickableItem( \
            graphicsTab, label, values[index], 0, maxValue, options, callback \
        ); \
        if (id >= 0) \
            settingPointers[index] = sautils->GetSettingValuePointer(id); \
    } while (0)

static void RegisterGraphicsSettings()
{
    graphicsTab = sautils->AddSettingsTab("GL 3.2 GRAFIK");

    int presetId = sautils->AddClickableItem(
        graphicsTab,
        "Graphics Preset",
        preset,
        0,
        4,
        presetOptions,
        OnPresetChanged
    );

    if (presetId >= 0)
        presetPointer = sautils->GetSettingValuePointer(presetId);

    int resolutionId = sautils->AddSliderItem(
        graphicsTab,
        "Resolution Scale",
        values[RESOLUTION_SCALE],
        50,
        150,
        OnResolutionChanged
    );

    if (resolutionId >= 0)
        settingPointers[RESOLUTION_SCALE] =
            sautils->GetSettingValuePointer(resolutionId);

    // ANTI-ALIASING
    ADD_CHOICE(AA_METHOD, "Anti-Aliasing Method", aaMethodOptions, 3, OnAAMethodChanged);
    ADD_CHOICE(MSAA_SAMPLES, "MSAA Samples", msaaOptions, 3, OnMSAAChanged);
    ADD_CHOICE(FXAA_QUALITY, "FXAA Quality", qualityOptions, 3, OnFXAAChanged);
    ADD_CHOICE(SMAA_QUALITY, "SMAA Quality", qualityOptions, 3, OnSMAAChanged);
    ADD_CHOICE(SHARPENING, "Sharpening", sharpeningOptions, 3, OnSharpeningChanged);

    // TEXTURE & FILTERING
    ADD_CHOICE(ANISOTROPIC, "Anisotropic Filtering", anisotropicOptions, 4, OnAnisotropicChanged);
    ADD_CHOICE(TEXTURE_QUALITY, "Texture Quality", qualityOptions, 3, OnTextureQualityChanged);
    ADD_CHOICE(MIPMAP, "Mipmap", mipmapOptions, 1, OnMipmapChanged);
    ADD_CHOICE(TEXTURE_LOD, "Texture LOD Bias", lodOptions, 4, OnTextureLODChanged);
    ADD_CHOICE(TEXTURE_ENHANCEMENT, "Texture Enhancement", effectQualityOptions, 3, OnTextureEnhancementChanged);

    // LIGHTING & SHADOW
    ADD_CHOICE(SHADOW_QUALITY, "Shadow Quality", shadowQualityOptions, 4, OnShadowQualityChanged);
    ADD_CHOICE(SHADOW_FILTER, "Shadow Filtering", shadowFilterOptions, 2, OnShadowFilterChanged);
    ADD_CHOICE(AO_METHOD, "Ambient Occlusion", aoMethodOptions, 2, OnAOMethodChanged);
    ADD_CHOICE(AO_QUALITY, "AO Quality", qualityOptions, 3, OnAOQualityChanged);
    ADD_CHOICE(BLOOM, "Bloom", effectQualityOptions, 3, OnBloomChanged);
    ADD_CHOICE(HDR, "HDR", onOffOptions, 1, OnHDRChanged);
    ADD_CHOICE(COLOR_CORRECTION, "Color Correction", onOffOptions, 1, OnColorCorrectionChanged);

    // REFLECTION & WATER
    ADD_CHOICE(WATER_REFLECTION, "Water Reflection", effectQualityOptions, 3, OnWaterReflectionChanged);
    ADD_CHOICE(SSR, "Screen Space Reflection", effectQualityOptions, 3, OnSSRChanged);
    ADD_CHOICE(REFLECTION_QUALITY, "Reflection Quality", qualityOptions, 3, OnReflectionQualityChanged);
    ADD_CHOICE(REFLECTION_RESOLUTION, "Reflection Resolution", reflectionResolutionOptions, 3, OnReflectionResolutionChanged);

    // RENDERING & POST PROCESSING
    ADD_CHOICE(RENDER_QUALITY, "Render Quality", qualityOptions, 3, OnRenderQualityChanged);
    ADD_CHOICE(SHADER_QUALITY, "Shader Quality", qualityOptions, 3, OnShaderQualityChanged);
    ADD_CHOICE(POST_PROCESSING, "Post Processing", effectQualityOptions, 3, OnPostProcessingChanged);
    ADD_CHOICE(DEPTH_OF_FIELD, "Depth of Field", onOffOptions, 1, OnDepthOfFieldChanged);
    ADD_CHOICE(VIGNETTE, "Vignette", onOffOptions, 1, OnVignetteChanged);
    ADD_CHOICE(CHROMATIC_ABERRATION, "Chromatic Aberration", effectQualityOptions, 3, OnChromaticAberrationChanged);
    ADD_CHOICE(MOTION_BLUR, "Motion Blur", effectQualityOptions, 3, OnMotionBlurChanged);
    ADD_CHOICE(TONE_MAPPING, "Tone Mapping", toneMappingOptions, 3, OnToneMappingChanged);

    logger->Info("GL 3.2 GRAFIK settings registered.");
}

// --------------------------------------------------
// MOD LOAD
// --------------------------------------------------

ON_MOD_LOAD()
{
    logger->SetTag("ExtGrafikGL3.2");
    logger->Info("ExtGrafikGL3.2 loading...");

    preset = cfg->GetInt("GraphicsPreset", 0, "General");
    if (preset < 0 || preset > 4)
        preset = 0;

    for (int i = 0; i < SETTING_COUNT; ++i)
    {
        values[i] = cfg->GetInt(
            settingInfo[i].key,
            settingInfo[i].defaultValue,
            settingInfo[i].section
        );

        values[i] = ClampValue(
            values[i],
            settingInfo[i].maxValue,
            settingInfo[i].defaultValue
        );
    }

    if (values[RESOLUTION_SCALE] < 50)
        values[RESOLUTION_SCALE] = 50;

    sautils = (ISAUtils*)GetInterface("SAUtils");

    if (!sautils)
    {
        logger->Error("SAUtils interface not found!");
        return;
    }

    RegisterGraphicsSettings();

    cfg->Save();

    logger->Info("GL 3.2 GRAFIK initialized.");
}
