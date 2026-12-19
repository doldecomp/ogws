#ifndef RP_GRAPHICS_MODEL_MATERIAL_H
#define RP_GRAPHICS_MODEL_MATERIAL_H
#include <Pack/types_pack.h>

#include <nw4r/g3d.h>

#include <revolution/GX.h>

//! @addtogroup rp_graphics
//! @{

// Forward declarations
class RPGrpModel;

/**
 * @brief Model material setting
 */
class RPGrpModelMaterial {
public:
    /**
     * @brief Settings to write back to the material resource
     */
    enum ESyncFlag {
        ESyncFlag_ResGenMode = 1 << 0,
        ESyncFlag_ResMatChan = 1 << 1,
        ESyncFlag_ResMatPix = 1 << 3,
        ESyncFlag_ResMatTev = 1 << 4,
        ESyncFlag_ResTexSrt = 1 << 9,
        ESyncFlag_ChanColor = 1 << 11,
        ESyncFlag_TevSwapMode = 1 << 12,
    };

    enum ETevColor {
        ETevColor_Reg0,
        ETevColor_Reg1,
        ETevColor_Reg2,

        ETevColor_Max
    };

    enum ETevKColor {
        ETevKColor_Reg0,
        ETevKColor_Reg1,
        ETevKColor_Reg2,
        ETevKColor_Reg3,

        ETevKColor_Max
    };

    /**
     * @brief General settings
     */
    struct GenMode {
        u8 numChans;     // at 0x0
        u8 numTexGens;   // at 0x1
        u8 numTevStages; // at 0x2
        u8 numIndStages; // at 0x3
        u8 cullMode;     // at 0x4
    };

    /**
     * @brief Color channel control settings
     */
    struct ChanCtrl {
        bool enable;  // at 0x0
        u8 lightMask; // at 0x1
        u8 ambSrc;    // at 0x2
        u8 matSrc;    // at 0x3
        u8 diffuseFn; // at 0x4
        u8 attnFn;    // at 0x5
        u8 PADDING_0x6[0x8 - 0x6];
    };

    /**
     * @brief Color channel colors
     */
    struct ChanColor {
        GXColor ambColor; // at 0x0
        GXColor matColor; // at 0x4
    };

    /**
     * @brief Pixel settings
     */
    struct MatPix {
        u8 alphaComp0;       // at 0x0
        u8 alphaComp1;       // at 0x1
        u8 alphaRef0;        // at 0x2
        u8 alphaRef1;        // at 0x3
        u8 alphaOp;          // at 0x4
        bool zCompare;       // at 0x5
        bool zUpdate;        // at 0x6
        u8 zFunc;            // at 0x7
        u8 blendMode;        // at 0x8
        u8 blendSrcFactor;   // at 0x9
        u8 blendDstFactor;   // at 0xA
        u8 blendLogicOp;     // at 0xB
        bool dstAlphaEnable; // at 0xC
        u8 dstAlpha;         // at 0xD
        u8 PADDING_0xE[0x10 - 0xE];
    };

    /**
     * @brief TEV swap mode table
     */
    struct TevSwapMode {
        u8 r; // at 0x0
        u8 g; // at 0x1
        u8 b; // at 0x2
        u8 a; // at 0x3
    };

    /**
     * @brief TEV color settings
     */
    struct MatTevColor {
        GXColor kColors[ETevKColor_Max];  // at 0x0
        GXColorS10 colors[ETevColor_Max]; // at 0x10

        void SetTevColor(int idx, const GXColor& rColor) {
            colors[idx].r = rColor.r;
            colors[idx].g = rColor.g;
            colors[idx].b = rColor.b;
            colors[idx].a = rColor.a;
        }
        void SetTevColor(int idx, u8 r, u8 g, u8 b, u8 a) {
            colors[idx].r = r;
            colors[idx].g = g;
            colors[idx].b = b;
            colors[idx].a = a;
        }
        void SetTevColorAlpha(ETevColor idx, u8 alpha) {
            colors[idx].a = alpha;
        }

        void SetTevKColor(int idx, u8 r, u8 g, u8 b) {
            kColors[idx].r = r;
            kColors[idx].g = g;
            kColors[idx].b = b;
        }
        void SetTevKColor(int idx, const GXColor& rColor) {
            kColors[idx] = rColor;
        }
    };

private:
    /**
     * @brief Material flags
     */
    enum EFlag {
        EFlag_Visible = 1 << 0,     //!< Material should be drawn
        EFlag_PrevVisible = 1 << 1, //!< Visibility in the material resource
    };

    //! Number of color channels (color and alpha)
    static const int CHAN_NUM = 2;

    //! Pixel settings used when the material resource has none
    static const MatPix DEFAULT_MAT_PIX;

private:
    //! Settings to write back to the material resource
    u32 mSyncFlags; // at 0x0

    u16 unk4;
    //! Material flags
    u8 mFlags; // at 0x6

    //! General settings
    GenMode mGenMode; // at 0x7
    char unkC[0x10 - 0xC];
    //! Color channel control settings
    ChanCtrl* mpChanCtrls[GX_ALPHA1 - GX_COLOR0 + 1]; // at 0x10
    //! TEV color settings
    MatTevColor mMatTevColor; // at 0x20
    //! Pixel settings
    MatPix mMatPix; // at 0x48
    //! Texture effect matrices
    nw4r::math::MTX34* mpEffectMtxs[GX_MAX_TEXMAP]; // at 0x58
    u8* unk78;
    //! Color channel colors
    ChanColor* mpChanColors[CHAN_NUM]; // at 0x7C
    //! TEV swap mode tables
    TevSwapMode mTevSwapModes[GX_MAX_TEVSWAP]; // at 0x84
    char unk94[0x98 - 0x94];

    //! Material resource
    const nw4r::g3d::ResMat mResMat; // at 0x98
    //! Model instance's copy of the material resource
    nw4r::g3d::ScnMdl::CopiedMatAccess mCopiedMatAccess; // at 0x9C

public:
    /**
     * @brief Constructor
     *
     * @param pModel Parent model
     * @param idx Material index
     */
    RPGrpModelMaterial(RPGrpModel* pModel, u16 idx);

    /**
     * @brief Destructor
     */
    virtual ~RPGrpModelMaterial() {} // at 0x8

    /**
     * @brief Writes modified settings back to the material resource
     */
    void Calc();

    /**
     * @brief Reads the general settings from the material resource
     *
     * @param[out] pGenMode General settings
     */
    void GetGenMode(GenMode* pGenMode);
    /**
     * @brief Writes the general settings to the material resource
     *
     * @param rGenMode General settings
     */
    void SetGenMode(const GenMode& rGenMode);

    /**
     * @brief Makes a texture's mapping mode manual
     *
     * @param id Texture index
     */
    void SetManualMapMode(u32 id);

    void SetSyncFlags(u32 flags) {
        mSyncFlags |= flags;
    }

    MatTevColor* GetMatTevColor() {
        return &mMatTevColor;
    }

    u8 GetCullMode() const {
        return mGenMode.cullMode;
    }
    void SetCullMode(GXCullMode cullMode) {
        mGenMode.cullMode = cullMode;
    }

private:
    bool GetChanCtrl(u8 id, ChanCtrl* pChanCtrl);
    void SetChanCtrl(u8 id, const ChanCtrl& rChanCtrl);

    bool GetChanColor(u8 idx, ChanColor* pChanColor);
    void SetChanColor(u8 idx, const ChanColor& rChanColor);

    void GetMatPix(MatPix* pMatPix);
    void SetMatPix(const MatPix& rMatPix);

    void GetMatTevColor(MatTevColor* pMatTevColor);
    void SetMatTevColor(const MatTevColor& rMatTevColor);

    void GetTevSwapModes(TevSwapMode* pSwapModes);
    void SetTevSwapModes(const TevSwapMode* pSwapModes);

    void GetEffectMtxs(nw4r::math::MTX34** ppEffectMtxs);
    void SetEffectMtxs();

    /**
     * @brief Tests whether the material should be drawn
     */
    bool TestVisible() const {
        return mFlags & EFlag_Visible;
    }
    /**
     * @brief Tests whether the material resource is visible
     */
    bool TestPrevVisible() const {
        return mFlags & EFlag_PrevVisible;
    }
};

//! @}

#endif
