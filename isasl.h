
#ifndef EXTGRAFIK_ISASL_H
#define EXTGRAFIK_ISASL_H

#include <stdint.h>

enum eUniformValueType : uint8_t {
    UNIFORM_INT = 0,
    UNIFORM_UINT,
    UNIFORM_FLOAT,
    UNIFORM_MAXTYPES
};

class ISASL {
public:
    virtual int GetFeaturesVersion() = 0;
    virtual int RegisterUniform(
        const char*, eUniformValueType, uint8_t,
        bool, void*
    ) = 0;
    virtual void SetUniformInt(int, int, int) = 0;
    virtual void SetUniformUInt(int, int, uint32_t) = 0;
    virtual void SetUniformFloat(int, int, float) = 0;
    virtual void SetUniformPtr(int, int, void*) = 0;
    virtual void ForceUpdateData(int) = 0;
};

#
endif
