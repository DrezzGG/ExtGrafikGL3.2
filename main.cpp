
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

GraphicsConfig graphics;

ON_MOD_LOAD()
{
    logger->SetTag("ExtGrafikGL3.2");

    logger->Info("ExtGrafikGL3.2 loading...");
    logger->Info("Target: OpenGL ES 3.2");

#if defined(AML32)
    logger->Info("ABI: ARM32");
#elif defined(AML64)
    logger->Info("ABI: ARM64");
#else
    logger->Error("Unknown ABI");
#endif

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

    graphics.textureQuality =
        cfg->GetInt("TextureQuality", 1, "TextureEnhancement");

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

    logger->Info("Configuration loaded.");
    logger->Info("Graphics preset: %d", graphics.preset);
    logger->Info("Plugin initialization completed.");
}
