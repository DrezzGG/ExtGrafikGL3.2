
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
        const char* name,
        eUniformValueType type,
        uint8_t valuesArraySize,
        bool alwaysUpdate,
        void* pointer = nullptr
    ) = 0;

    virtual void SetUniformInt(int id, int dataNum, int value) = 0;
    virtual void SetUniformUInt(int id, int dataNum, uint32_t value) = 0;
    virtual void SetUniformFloat(int id, int dataNum, float value) = 0;
    virtual void SetUniformPtr(int id, int dataNum, void* ptr) = 0;
    virtual void ForceUpdateData(int id) = 0;
};

#endif
