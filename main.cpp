#include <mod/amlmod.h>
#include <mod/logger.h>

MYMOD(com.drezz.extgrafikgl32, ExtGrafikGL3.2, 0.1, DrezzGG)
NEEDGAME(com.rockstargames.gtasa)

ON_MOD_LOAD()
{
    logger->SetTag("ExtGrafikGL3.2");

    logger->Info("ExtGrafikGL3.2 loaded.");
    logger->Info("Target: OpenGL ES 3.2 only.");

#if defined(AML32)
    logger->Info("Build ABI: ARM32.");
#elif defined(AML64)
    logger->Info("Build ABI: ARM64.");
#else
    logger->Error("Unknown ABI.");
#endif

    // Rendering hooks will be added after pipeline verification.
}
