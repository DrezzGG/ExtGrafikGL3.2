
#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>

MYMODCFGNAME(
    com.drezz.extgrafikgl32,
    ExtGrafikGL3.2,
    0.2,
    DrezzGG,
    ExtGrafikGL3.2
)

NEEDGAME(com.rockstargames.gtasa)

struct GraphicsConfig
{
    int preset;

    bool enabled;
    bool enhancedLighting;
    bool dynamicLighting;
    bool bloom;
    bool ssao;
    bool ssr;

    int textureQuality;
    bool anisotropicFiltering;
    bool normalMapping;

    bool waterReflection;
    bool shadowEnhancement;
    bool colorCorrection;
    bool antiAliasing;
};


#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>
#include "isautils.h"

MYMODCFGNAME(
    com.drezz.extgrafikgl32,
    ExtGrafikGL3.2,
    0.3,
    DrezzGG,
    ExtGrafikGL3.2
)

NEEDGAME(com.rockstargames.gtasa)

BEGIN_DEPLIST()
    ADD_DEPENDENCY_VER(net.rusjj.gtasa.utils, 1.3)
END_DEPLIST()

struct GraphicsConfig
{
    int preset;
    bool enabled;
    bool enhancedLighting;
    bool dynamicLighting;
    bool bloom;
    bool ssao;
    bool ssr;
    int textureQuality;
    bool anisotropicFiltering;
    bool normalMapping;
    bool waterReflection;
    bool shadowEnhancement;
    bool colorCorrection;
    bool antiAliasing;
};

static GraphicsConfig graphics;
static ISAUtils* sautils = nullptr;
static eTypeOfSettings graphicsTab;

static const char* presetOptions[] = {
    "LOW", "MEDIUM", "HIGH", "ULTRA"
};

static const char* toggleOptions[] = {
    "OFF", "ON"
};

static void SaveConfig()
{
    cfg->Save();
}

static void OnPresetChanged(int oldValue, int newValue, void* data)
{
    graphics.preset = newValue;
    SaveConfig();
}

static void OnEnabledChanged(int oldValue, int newValue, void* data)
{
    graphics.enabled = (newValue != 0);
    SaveConfig();
}

static void OnLightingChanged(int oldValue, int newValue, void* data)
{
    graphics.enhancedLighting = (newValue != 0);
    SaveConfig();
}

static void OnDynamicLightingChanged(int oldValue, int newValue, void* data)
{
    graphics.dynamicLighting = (newValue != 0);
    SaveConfig();
}

static void OnBloomChanged(int oldValue, int newValue, void* data)
{
    graphics.bloom = (newValue != 0);
    SaveConfig();
}

static void OnSSAOChanged(int oldValue, int newValue, void* data)
{
    graphics.ssao = (newValue != 0);
    SaveConfig();
}

static void OnSSRChanged(int oldValue, int newValue, void* data)
{
    graphics.ssr = (newValue != 0);
    SaveConfig();
}

static void OnAnisotropicChanged(int oldValue, int newValue, void* data)
{
    graphics.anisotropicFiltering = (newValue != 0);
    SaveConfig();
}

static void OnNormalMappingChanged(int oldValue, int newValue, void* data)
{
    graphics.normalMapping = (newValue != 0);
    SaveConfig();
}

static void OnWaterChanged(int oldValue, int newValue, void* data)
{
    graphics.waterReflection = (newValue != 0);
    SaveConfig();
}

static void OnShadowChanged(int oldValue, int newValue, void* data)
{
    graphics.shadowEnhancement = (newValue != 0);
    SaveConfig();
}

static void OnColorChanged(int oldValue, int newValue, void* data)
{
    graphics.colorCorrection = (newValue != 0);
    SaveConfig();
}

static void OnAAChanged(int oldValue, int newValue, void* data)
{
    graphics.antiAliasing = (newValue != 0);
    SaveConfig();
}

static void RegisterGraphicsSettings()
{
    graphicsTab = sautils->AddSettingsTab("GL 3.2 GRAFIK");

    sautils->AddClickableItem(
        graphicsTab, "Graphics Preset",
        graphics.preset, 0, 3,
        presetOptions, OnPresetChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Enable Graphics",
        graphics.enabled, 0, 1,
        toggleOptions, OnEnabledChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Enhanced Lighting",
        graphics.enhancedLighting, 0, 1,
        toggleOptions, OnLightingChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Dynamic Lighting",
        graphics.dynamicLighting, 0, 1,
        toggleOptions, OnDynamicLightingChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Bloom",
        graphics.bloom, 0, 1,
        toggleOptions, OnBloomChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "SSAO",
        graphics.ssao, 0, 1,
        toggleOptions, OnSSAOChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "SSR",
        graphics.ssr, 0, 1,
        toggleOptions, OnSSRChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Anisotropic Filtering",
        graphics.anisotropicFiltering, 0, 1,
        toggleOptions, OnAnisotropicChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Normal Mapping",
        graphics.normalMapping, 0, 1,
        toggleOptions, OnNormalMappingChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Water Reflection",
        graphics.waterReflection, 0, 1,
        toggleOptions, OnWaterChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Shadow Enhancement",
        graphics.shadowEnhancement, 0, 1,
        toggleOptions, OnShadowChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Color Correction",
        graphics.colorCorrection, 0, 1,
        toggleOptions, OnColorChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Anti-Aliasing",
        graphics.antiAliasing, 0, 1,
        toggleOptions, OnAAChanged
    );

    logger->Info("GL 3.2 GRAFIK settings registered.");
}

ON_MOD_LOAD()
{
    logger->SetTag("ExtGrafikGL3.2");
    logger->Info("ExtGrafikGL3.2 loading...");

    graphics.enabled =
        cfg->GetBool("Enabled", true, "General");

    graphics.preset =
        cfg->GetInt("GraphicsPreset", 0, "General");

    if (graphics.preset < 0 || graphics.preset > 3)
        graphics.preset = 0;

    graphics.enhancedLighting =
        cfg->GetBool("EnhancedLighting", false, "AdvancedRendering");

    graphics.dynamicLighting =

#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>
#include "isautils.h"

MYMODCFGNAME(
    com.drezz.extgrafikgl32,
    ExtGrafikGL32,
    ExtGrafikGL3_2,
    0.3,
    DrezzGG
)

NEEDGAME(com.rockstargames.gtasa)

BEGIN_DEPLIST()
    ADD_DEPENDENCY_VER(net.rusjj.gtasa.utils, 1.3)
END_DEPLIST()

struct GraphicsConfig
{
    int preset;
    bool enabled;

    bool enhancedLighting;
    bool dynamicLighting;
    bool bloom;
    bool ssao;
    bool ssr;

    bool anisotropicFiltering;
    bool normalMapping;

    bool waterReflection;
    bool shadowEnhancement;
    bool colorCorrection;
    bool antiAliasing;
};

static GraphicsConfig graphics{};
static ISAUtils* sautils = nullptr;
static eTypeOfSettings graphicsTab;

static const char* presetOptions[] = {
    "LOW", "MEDIUM", "HIGH", "ULTRA"
};

static const char* toggleOptions[] = {
    "OFF", "ON"
};

static void SaveConfig()
{
    cfg->Save();
}

static void OnPresetChanged(int oldValue, int newValue, void* data)
{
    graphics.preset = newValue;
    SaveConfig();
}

static void OnEnabledChanged(int oldValue, int newValue, void* data)
{
    graphics.enabled = (newValue != 0);
    SaveConfig();
}

static void OnLightingChanged(int oldValue, int newValue, void* data)
{
    graphics.enhancedLighting = (newValue != 0);
    SaveConfig();
}

static void OnDynamicLightingChanged(int oldValue, int newValue, void* data)
{
    graphics.dynamicLighting = (newValue != 0);
    SaveConfig();
}

static void OnBloomChanged(int oldValue, int newValue, void* data)
{
    graphics.bloom = (newValue != 0);
    SaveConfig();
}

static void OnSSAOChanged(int oldValue, int newValue, void* data)
{
    graphics.ssao = (newValue != 0);
    SaveConfig();
}

static void OnSSRChanged(int oldValue, int newValue, void* data)
{
    graphics.ssr = (newValue != 0);
    SaveConfig();
}

static void OnAnisotropicChanged(int oldValue, int newValue, void* data)
{
    graphics.anisotropicFiltering = (newValue != 0);
    SaveConfig();
}

static void OnNormalMappingChanged(int oldValue, int newValue, void* data)
{
    graphics.normalMapping = (newValue != 0);
    SaveConfig();
}

static void OnWaterChanged(int oldValue, int newValue, void* data)
{
    graphics.waterReflection = (newValue != 0);
    SaveConfig();
}

static void OnShadowChanged(int oldValue, int newValue, void* data)
{
    graphics.shadowEnhancement = (newValue != 0);
    SaveConfig();
}

static void OnColorChanged(int oldValue, int newValue, void* data)
{
    graphics.colorCorrection = (newValue != 0);
    SaveConfig();
}

static void OnAAChanged(int oldValue, int newValue, void* data)
{
    graphics.antiAliasing = (newValue != 0);
    SaveConfig();
}

static void RegisterGraphicsSettings()
{
    graphicsTab = sautils->AddSettingsTab("GL 3.2 GRAFIK");

    sautils->AddClickableItem(
        graphicsTab, "Graphics Preset",
        graphics.preset, 0, 3,
        presetOptions, OnPresetChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Enable Graphics",
        graphics.enabled, 0, 1,
        toggleOptions, OnEnabledChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Enhanced Lighting",
        graphics.enhancedLighting, 0, 1,
        toggleOptions, OnLightingChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Dynamic Lighting",
        graphics.dynamicLighting, 0, 1,
        toggleOptions, OnDynamicLightingChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Bloom",
        graphics.bloom, 0, 1,
        toggleOptions, OnBloomChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "SSAO",
        graphics.ssao, 0, 1,
        toggleOptions, OnSSAOChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "SSR",
        graphics.ssr, 0, 1,
        toggleOptions, OnSSRChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Anisotropic Filtering",
        graphics.anisotropicFiltering, 0, 1,
        toggleOptions, OnAnisotropicChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Normal Mapping",
        graphics.normalMapping, 0, 1,
        toggleOptions, OnNormalMappingChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Water Reflection",
        graphics.waterReflection, 0, 1,
        toggleOptions, OnWaterChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Shadow Enhancement",
        graphics.shadowEnhancement, 0, 1,
        toggleOptions, OnShadowChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Color Correction",
        graphics.colorCorrection, 0, 1,
        toggleOptions, OnColorChanged
    );

    sautils->AddClickableItem(
        graphicsTab, "Anti-Aliasing",
        graphics.antiAliasing, 0, 1,
        toggleOptions, OnAAChanged
    );

    logger->Info("GL 3.2 GRAFIK settings registered.");
}

ON_MOD_LOAD()
{
    logger->SetTag("ExtGrafikGL3.2");
    logger->Info("ExtGrafikGL3.2 loading...");

    graphics.enabled =
        cfg->GetBool("Enabled", true, "General");

    graphics.preset =
        cfg->GetInt("GraphicsPreset", 0, "General");

    if (graphics.preset < 0 || graphics.preset > 3)
        graphics.preset = 0;

    graphics.enhancedLighting =
        cfg->GetBool("EnhancedLighting", false, "AdvancedRendering");

    graphics.dynamicLighting =
        cfg->GetBool("DynamicLighting", false, "AdvancedRendering");

    graphics.bloom =
        cfg->GetBool("Bloom", false, "AdvancedRendering");

    graphics.ssao =
        cfg->GetBool("SSAO", false, "AdvancedRendering");

    graphics.ssr =
        cfg->GetBool("SSR", false, "AdvancedRendering");

    graphics.anisotropicFiltering =
        cfg->GetBool("AnisotropicFiltering", false, "TextureEnhancement");

    graphics.normalMapping =
        cfg->GetBool("NormalMapping", false, "TextureEnhancement");

    graphics.waterReflection =
        cfg->GetBool("WaterReflection", false, "GraphicsFeatures");

    graphics.shadowEnhancement =
        cfg->GetBool("ShadowEnhancement", false, "GraphicsFeatures");

    graphics.colorCorrection =
        cfg->GetBool("ColorCorrection", false, "GraphicsFeatures");

    graphics.antiAliasing =
        cfg->GetBool("AntiAliasing", false, "GraphicsFeatures");

    cfg->Save();

    sautils = (ISAUtils*)GetInterface("SAUtils");

    if (sautils == nullptr)
    {
        logger->Error("SAUtils interface not found!");
        return;
    }

    RegisterGraphicsSettings();

    logger->Info("GL 3.2 GRAFIK initialized.");
}

autils == nullptr)
    {
        logger->Error("SAUtils interface not found!");
        return;
    }

    RegisterGraphicsSettings();

    logger->Info("GL 3.2 GRAFIK initialized.");
}

tering =
        cfg->GetBool("AnisotropicFiltering", false, "TextureEnhancement");

    graphics.normalMapping =
        cfg->GetBool("NormalMapping", false, "TextureEnhancement");

    graphics.waterReflection =
        cfg->GetBool("WaterReflection", false, "GraphicsFeatures");

    graphics.shadowEnhancement =
        cfg->GetBool("ShadowEnhancement", false, "GraphicsFeatures");

    graphics.colorCorrection =
        cfg->GetBool("ColorCorrection", false, "GraphicsFeatures");

    graphics.antiAliasing =
        cfg->GetBool("AntiAliasing", false, "GraphicsFeatures");

    cfg->Save();

    logger->Info("Configuration loaded.");
    logger->Info("Graphics preset: %d", graphics.preset);
    logger->Info("Plugin initialization completed.");
}
