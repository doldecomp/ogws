#ifndef EGG_GFXE_LIGHT_TEXTURE_MANAGER_H
#define EGG_GFXE_LIGHT_TEXTURE_MANAGER_H
#include <egg/types_egg.h>

#include <egg/core.h>
#include <egg/gfxe/eggScreen.h>

namespace EGG {

// Forward declarations
class LightManager;
class LightTexture;
class LightObject;

class LightTextureManager : public IBinary<LightTextureManager> {
public:
    struct BinData {
        char unk10[0x20 - 0x10];
    };

public:
    LightTextureManager(const LightManager* pManager);

    virtual void SetBinaryInner(const IBinary::Bin& rBinary); // at 0x8
    virtual void GetBinaryInner(IBinary::Bin* pBinary) const; // at 0xC

    virtual const char* GetBinaryType() const { // at 0x10
        return "LMAP";
    }

    virtual u8 GetVersion() const { // at 0x18
        return VERSION;
    }

    u16 createTexture(const char* pName);
    u16 replaceModelTexture(int, ModelEx*) const;
    int getTextureIndex(const char* pName) const;

    void correctLightObject();
    void frameReset();
    void drawAndCaptureTexture(LightManager*, const Screen::DataEfb&, f32, f32,
                               f32, f32);

    void setEnable(bool enable) {
        if (enable) {
            mFlags |= cFlag_Enable;
        } else {
            mFlags &= ~cFlag_Enable;
        }
    }

    bool isEnable() const {
        return mFlags & cFlag_Enable;
    }

    void setFlag2() {
        mFlags |= cFlag_2;
    }

    bool isEnableClearWorkSpace() const {
        return mFlags & cFlag_ClearWorkSpace;
    }

    LightTexture* getTexture(u16 index) const {
#line 112
        EGG_ASSERT(index < mTexNum);
        return mppLightTextures[index];
    }

    u32 getMax() const {
        return LIGHT_TEX_MAX;
    }

private:
    enum {
        cFlag_2 = 1 << 2,
        cFlag_ClearWorkSpace = 1 << 3,
        cFlag_Enable = 1 << 4,
        cFlag_5 = 1 << 5,
        cFlag_6 = 1 << 6,
    };

    static const u8 VERSION = 0;

    static const int LIGHT_TEX_MAX = 32;
    static const int LIGHT_OBJ_MAX = 32;

private:
    u8 mFlags;                          // at 0x4
    u16 mTexNum;                        // at 0x6
    LightTexture** mppLightTextures;    // at 0x8
    const LightManager* mpLightManager; // at 0xC
    u32 mDrawFlags;                     // at 0x10
    u16 mLightObjNum;                   // at 0x14
    LightObj** mppLightObjs;            // at 0x18
};

} // namespace EGG

#endif
