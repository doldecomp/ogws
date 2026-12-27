#ifndef RP_KERNEL_KOKESHI_MANAGER_H
#define RP_KERNEL_KOKESHI_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPAssert.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPSingleton.h>

#include <RVLFaceLib.h>

#include <revolution/WPAD.h>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class IRPSysKokeshiBodyManager;
class RPSysConKokeStoreManager;
class RPSysCoreconDB;
class RPSysKokeshiLocation;
class RPSysMessage;
class RPSysMiddleDB;
class RPSysOfficialDB;

/**
 * @brief Mii manager
 */
class RPSysKokeshiManager : public IRPSysHostIOSocket {
    RP_SINGLETON_DECL(RPSysKokeshiManager);

public:
    /**
     * @brief Mii clothes type
     */
    enum ClothesType {
        cClothesType_Random = 0xFFFF, //!< Use a random color
        cClothesType_P1,              //!< Use Player 1's blue color
        cClothesType_P2,              //!< Use Player 2's red color
        cClothesType_P3,              //!< Use Player 3's green color
        cClothesType_P4,              //!< Use Player 4's yellow color
        cClothesType_Favorite,        //!< Use the Mii's favorite color
    };

    /**
     * @brief Mii clothing texture index
     */
    enum ClothingTexture {
        cClothingTexture_FavoriteColor, //!< For applying the favorite color
        cClothingTexture_SkinBloom,     //!< For applying the skin bloom effect

        cClothingTexture_Max
    };

    /**
     * @brief Generation parameter type
     */
    enum GenType {
        cGenType_Player,  //!< Use the Mii associated with the info's player
        cGenType_Friend,  //!< Pick a random friend Mii
        cGenType_Direct,  //!< Use the Mii already set in the gen info
        cGenType_Invalid, //!< Dummy configuration
    };

    /**
     * @brief Mii icon camera view
     */
    enum IconView {
        cIconView_Front,   //!< Camera sees the front of the Mii
        cIconView_Back,    //!< Camera sees the back of the Mii
        cIconView_CloseUp, //!< Camera sees a close-up of the front of the Mii
    };

    /**
     * @brief Light map texture index
     */
    enum LightMap {
        cLightMap_Lm0, //!< "lm_0" texture
        cLightMap_Lm1, //!< "lm_1" texture

        cLightMap_Max
    };

    /**
     * @brief Official DB Mii state
     */
    enum OfficialDBState {
        cOfficialDBState_Unused,     //!< Database index is unused
        cOfficialDBState_Valid,      //!< Database index holds a valid Mii
        cOfficialDBState_Registered, //!< A location has been registered here
    };

    /**
     * @brief Hand model type
     */
    enum HandType {
        cHandType_Human,  //!< Model with fingers
        cHandType_Sphere, //!< Spherical model

        cHandType_Max
    };

    /**
     * @brief Resource loading state
     */
    enum LoadResult {
        cLoadResult_Success, //!< Load successful
        cLoadResult_Fail,    //!< Load failed
        cLoadResult_Busy,    //!< Processor is busy
    };

public:
    /**
     * @brief Creates all lightmap textures
     *
     * @param scene Model scene index
     */
    static void CreateLightTexture(u8 scene);

    /**
     * @brief Applies the specified expression to the Mii model
     *
     * @param pModel Mii model
     * @param expr New expression
     */
    static void ChangeExpression(RPGrpModel* pModel, RFLExpression expr);

    /**
     * @brief Gets the current expression of the Mii model
     *
     * @param pModel Mii model
     */
    static RFLExpression GetExpression(RPGrpModel* pModel);

    /**
     * @brief Gets the number of valid Miis in the official database
     */
    static u16 GetOfficialDBValidNum();

    /**
     * @brief Finds the official database index holding the Mii with the
     * specified create ID
     *
     * @param pCreateID Mii create ID
     * @return Official database index, or -1 if not found
     */
    static s16 GetOfficialDBIndexFromCreateID(const RFLCreateID* pCreateID);

    /**
     * @brief Resets this manager's state
     */
    void Reset();

    /**
     * @brief Sets the material type of the Mii model
     *
     * @param pModel Mii model
     * @param type New material type
     */
    void SetMaterialType(RPGrpModel* pModel, RPGrpModelRfl::MaterialType type);

    /**
     * @brief Sets the brightness color of the Mii model
     *
     * @param pModel Mii model
     * @param color New brightness color
     */
    void SetBrightnessColor(RPGrpModel* pModel, const GXColor& color);

    /**
     * @brief Loads all static lifetime resources required by this manager
     */
    void LoadStaticResource();

    /**
     * @brief Creates a Kokeshi-related model
     *
     * @param pData Resource file data
     * @param index Model index
     * @param viewNum Number of views to allocate
     * @param typeOption Model type option
     * @param bufferOption nw4r::g3d replacement buffer option
     */
    RPGrpModel* CreateModel(void* pData, u16 index, u8 viewNum, u32 typeOption,
                            u32 bufferOption);

    /**
     * @brief Creates a Kokeshi face model
     *
     * @param location Mii location
     * @param resolution Texture resolution
     * @param exprFlag Facial expression flags
     * @param viewNum Number of views to allocate
     */
    RPGrpModel* CreateNigaoeModel(const RPSysKokeshiLocation& location,
                                  RFLResolution resolution, u32 exprFlag,
                                  u8 viewNum);

    /**
     * @brief Creates a texture from a resource file
     *
     * @param pData Resource file data
     * @param pName Texture name
     */
    RPGrpTexture* CreateTexture(void* pData, const char* pName);

    /**
     * @brief Creates a texture from an image
     *
     * @param pData Texture image data
     */
    EGG::ResTIMG* CreateTexture(void* pData);

    /**
     * @brief Changes the clothing textures of the specified Mii model
     *
     * @param pModel Mii model
     * @param pColorFavoriteTex Texture used to apply the favorite color
     * @param pSkinBloomTex Texture used to apply the skin bloom effect
     */
    void ChangeTexture(RPGrpModel* pModel, RPGrpTexture* pColorFavoriteTex,
                       RPGrpTexture* pSkinBloomTex);

    /**
     * @brief Sets the material colors of the specified Mii model
     *
     * @param pModel Mii model
     * @param body Body color
     * @param skin Skin color
     */
    void SetMatColor(RPGrpModel* pModel, GXColor body, GXColor skin);

    /**
     * @brief Configures the TEV color effect of the specified Mii model
     *
     * @param pModel Mii model
     * @param alpha Effect alpha
     * @param r Red component
     * @param g Green component
     * @param b Blue component
     */
    void SetMatTevColorEffect(RPGrpModel* pModel, u8 alpha, u8 r, u8 g, u8 b);

    /**
     * @brief Gets the additional info about the specified Mii
     *
     * @param location Mii location
     * @param[out] pInfo Additional info
     */
    void GetAdditionalInfo(const RPSysKokeshiLocation& location,
                           RFLAdditionalInfo* pInfo);

    /**
     * @brief Removes the model's scaling from the transformation matrix
     *
     * @param[out] pOut Transformation matrix with scaling removed
     * @param pModel Model whose scale should be used
     * @param pIn Initial transformation matrix
     */
    void GetModelBaseScaleInvalidatedMtx(nw4r::math::MTX34* pOut,
                                         RPGrpModel* pModel,
                                         const nw4r::math::MTX34* pIn);

    /**
     * @brief Gets the archive filename for the specified hand type
     *
     * @param type Hand model type
     */
    const char* GetHandFileName(u32 type);

    /**
     * @brief Gets the Mii location for the specified player slot
     * @details If the specified index is invalid, this function provides a
     * random guest Mii location.
     *
     * @param playerNo Player index
     * @param[out] pLocation Mii location
     */
    void GetLocationPlayer(u8 playerNo, RPSysKokeshiLocation* pLocation);

    /**
     * @brief Gets the Mii location of a "friend" Mii
     *
     * @param src Mii data source
     * @param pMiddleDB Middle database (for RFLDataSource_Middle)
     * @param[out] pLocation Mii location
     */
    void GetLocationFriend(RFLDataSource src, RPSysMiddleDB* pMiddleDB,
                           RPSysKokeshiLocation* pLocation);

    /**
     * @brief Registers the specified Mii location with the official database
     *
     * @param location Mii location
     */
    void RegistLocation(const RPSysKokeshiLocation& location);

    /**
     * @brief Sets the controller Mii store manager
     *
     * @param pStoreManager Store manager
     */
    void SetStoreManager(RPSysConKokeStoreManager* pStoreManager);

    /**
     * @brief Clears the controller Mii store manager
     */
    void ClearStoreManager();

    /**
     * @brief Updates the controller Mii store manager's state
     */
    void UpdateStoreManager();

    /**
     * @brief Accesses the specified guest Mii's name
     *
     * @param idx Default database index
     */
    const wchar_t* GetGuestName(u16 idx) const {
        RP_ASSERT(idx < RFL_DEFAULTDB_SIZE);
        return mpGuestNames[idx];
    }

    /**
     * @brief Gets the base scale of Mii models
     */
    f32 GetNigaoeScale() const {
        return mNigaoeScale;
    }

    /**
     * @brief Gets the output alpha of Mii models
     */
    void SetOutputAlpha(u8 alpha) { mOutputAlpha = alpha; }

    u8 GetOutputAlpha() const {
        return mOutputAlpha;
    }

    /**
     * @brief Gets the last resource load error
     */
    LoadResult GetLoadResult() const {
        return mLoadResult;
    }

    /**
     * @brief Accesses the specified Mii controller database
     *
     * @param chan WPAD channel
     */
    RPSysCoreconDB* GetCoreconDB(s32 chan) const {
        RP_ASSERT(chan < RP_MAX_CONTROLLERS);
        return mpCoreconDBSet[chan];
    }

    /**
     * @brief Gets the body manager used for model assets
     */
    IRPSysKokeshiBodyManager* GetBodyManager() const {
        return mpBodyManager;
    }
    /**
     * @brief Sets the body manager used for model assets
     *
     * @param pBodyManager New body manager
     */
    void SetBodyManager(IRPSysKokeshiBodyManager* pBodyManager) {
        RP_ASSERT(pBodyManager != NULL);
        mpBodyManager = pBodyManager;
    }

    /**
     * @brief Gets the name of the specified lightmap texture
     *
     * @param idx Lightmap texture index
     */
    static const char* GetLightMapTextureName(u8 idx) {
        return cLightMapTextureNames[idx];
    }

private:
    /**
     * @brief Gets the controller channel of the active store manager
     *
     * @return Controller channel
     */
    s32 GetCurrentStoreChan() const;

private:
    //! Clothing texture filenames
    static const char* cClothingTextureNames[cClothingTexture_Max];
    //! Light map texture names
    static const char* cLightMapTextureNames[cLightMap_Max];
    //! Main material name
    static const char* cMainMaterialName;
    //! Face library resource file dataname
    static const char* cRflResName;
    //! Common message filename
    static const char* cCommonMessageName;
    //! Hand model filenames
    static const char* cHandFileNames[cHandType_Max];

    //! Face library work buffer
    u8* mpWork; // at 0x4
    //! Names for default database ("Guest") Miis
    const wchar_t* mpGuestNames[RFL_DEFAULTDB_SIZE]; // at 0x8
    //! Maximum number of attempts at picking a random official database Mii
    u16 mRandomRetryNum; // at 0x20

    //! Mii model base scale
    f32 mNigaoeScale; // at 0x24
    //! Mii model offset
    nw4r::math::VEC3 mNigaoeOffset; // at 0x28

    //! Light effect output alpha
    u8 mOutputAlpha; // at 0x34
    //! Common message file
    RPSysMessage* mpMessage; // at 0x38
    //! Official database
    RPSysOfficialDB* mpOfficialDB; // at 0x3C

    //! Resource loading result
    LoadResult mLoadResult; // at 0x40

    //! Controller Mii databases
    RPSysCoreconDB* mpCoreconDBSet[RP_MAX_CONTROLLERS]; // at 0x44
    //! Controller Mii store manager
    RPSysConKokeStoreManager* mpStoreManager; // at 0x48

    //! Application body manager
    IRPSysKokeshiBodyManager* mpBodyManager; // at 0x58
};

//! @}

#endif
