#include <Pack/RPAssert.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>
#include <Pack/common_message.h>

#include <RVLFaceLib.h>

#include <egg/core.h>

RP_SINGLETON_IMPL(RPSysKokeshiManager);

/**
 * @brief Clothing texture filenames
 */
const char* RPSysKokeshiManager::cClothingTextureNames[cClothingTexture_Max] = {
    "dummy_tex_a", // cClothingTexture_FavoriteColor
    "dummy_tex_b", // cClothingTexture_SkinBloom
};

/**
 * @brief Light map texture names
 */
const char* RPSysKokeshiManager::cLightMapTextureNames[cLightMap_Max] = {
    "lm_0", // cLightMap_Lm0
    "lm_1", // cLightMap_Lm1
};

/**
 * @brief Main material name
 */
const char* RPSysKokeshiManager::cMainMaterialName = "mt_main";

/**
 * @brief Face library resource filename
 */
const char* RPSysKokeshiManager::cRflResName = "RFL_Res.dat";

/**
 * @brief Common message filename
 */
const char* RPSysKokeshiManager::cCommonMessageName = "common_message.bmg";

/**
 * @brief Hand model filenames
 */
const char* RPSysKokeshiManager::cHandFileNames[cHandType_Max] = {
    "G3D/ava_handA.brres", // cHandType_Human
    "G3D/ava_handB.brres", // cHandType_Sphere
};

/**
 * @brief Constructor
 */
RPSysKokeshiManager::RPSysKokeshiManager()
    : IRPSysHostIOSocket("KokeshiManager") {

    mpWork = new (32) u8[RFLGetWorkSize(false)];
    RP_ASSERT(mpWork != NULL);

    mRandomRetryNum = RFL_DATABASE_SIZE;
    mNigaoeOffset.x = mNigaoeOffset.y = mNigaoeOffset.z = 0.0f;
    mOutputAlpha = RPGrpModelRfl::DEFAULT_OUTPUT_ALPHA;
    mLoadResult = cLoadResult_Success;

    mNigaoeScale = 0.08f;
    RPGrpModelRfl::SetBaseScale(mNigaoeScale);

    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34Identity(&mtx);
    RPGrpModelRfl::SetMtx(mtx);

    mpOfficialDB = new RPSysOfficialDB();
    RP_ASSERT(mpOfficialDB != NULL);

    for (int i = 0; i < RP_MAX_CONTROLLERS; i++) {
        mpCoreconDBSet[i] = new RPSysCoreconDB(i);
        RP_ASSERT(mpCoreconDBSet[i] != NULL);
    }

    mpStoreManager = NULL;
    mpBodyManager = NULL;

    RPSysHostIOSocketManager::AddHostIOSocket(this);
}

/**
 * @brief Destructor
 */
RPSysKokeshiManager::~RPSysKokeshiManager() {}

/**
 * @brief Creates all lightmap textures
 *
 * @param scene Model scene index
 */
void RPSysKokeshiManager::CreateLightTexture(u8 scene) {
    RPGrpModelManager* pModelManager = RPGrpModelManager::GetCurrent();
    RP_ASSERT(pModelManager != NULL);

    RPGrpDrawPathManager* pDrawPathManager =
        pModelManager->GetDrawPathManager(scene);
    RP_ASSERT(pDrawPathManager != NULL);

    RPGrpDrawPathLightMap* pLightMap = pDrawPathManager->GetDrawPathLightMap();
    RP_ASSERT(pLightMap != NULL);

    for (u8 i = 0; i < cLightMap_Max; i++) {
        pLightMap->CreateTexture(cLightMapTextureNames[i]);
    }
}

/**
 * @brief Applies the specified expression to the Mii model
 *
 * @param pModel Mii model
 * @param expr New expression
 */
void RPSysKokeshiManager::ChangeExpression(RPGrpModel* pModel,
                                           RFLExpression expr) {
    RP_ASSERT(pModel != NULL);
    if (pModel->GetKind() != RPGrpModel::Kind_RFL) {
        return;
    }

    nw4r::g3d::ScnRfl* pScnRfl = pModel->GetScnRfl();
    RP_ASSERT(pScnRfl != NULL);

    if (pScnRfl->GetExpressionFlag() & (1 << expr)) {
        bool success = pScnRfl->SetExpression(expr);
        RP_ASSERT(success);
    }
}

/**
 * @brief Gets the current expression of the Mii model
 *
 * @param pModel Mii model
 */
RFLExpression RPSysKokeshiManager::GetExpression(RPGrpModel* pModel) {
    RP_ASSERT(pModel != NULL);
    if (pModel->GetKind() != RPGrpModel::Kind_RFL) {
        return RFLExp_Normal;
    }

    nw4r::g3d::ScnRfl* pScnRfl = pModel->GetScnRfl();
    RP_ASSERT(pScnRfl != NULL);

    RFLExpression expr;
    pScnRfl->GetExpression(&expr);
    return expr;
}

/**
 * @brief Gets the number of valid Miis in the official database
 */
u16 RPSysKokeshiManager::GetOfficialDBValidNum() {
    return RP_GET_INSTANCE(RPSysKokeshiManager)->mpOfficialDB->GetValidNum();
}

/**
 * @brief Finds the official database index holding the Mii with the
 * specified create ID
 *
 * @param pCreateID Mii create ID
 * @return Official database index, or -1 if not found
 */
s16 RPSysKokeshiManager::GetOfficialDBIndexFromCreateID(
    const RFLCreateID* pCreateID) {

    return RP_GET_INSTANCE(RPSysKokeshiManager)
        ->mpOfficialDB->GetIndexFromCreateID(pCreateID);
}

/**
 * @brief Resets this manager's state
 */
void RPSysKokeshiManager::Reset() {
    mpOfficialDB->Reset();
    mOutputAlpha = RPGrpModelRfl::DEFAULT_OUTPUT_ALPHA;
}

/**
 * @brief Sets the material type of the Mii model
 *
 * @param pModel Mii model
 * @param type New material type
 */
void RPSysKokeshiManager::SetMaterialType(RPGrpModel* pModel,
                                          RPGrpModelRfl::MaterialType type) {
    RP_ASSERT(pModel != NULL);
    if (pModel->GetKind() != RPGrpModel::Kind_RFL) {
        return;
    }

    static_cast<RPGrpModelRfl*>(pModel)->SetMaterialType(type);
}

/**
 * @brief Sets the brightness color of the Mii model
 *
 * @param pModel Mii model
 * @param rColor New brightness color
 */
void RPSysKokeshiManager::SetBrightnessColor(RPGrpModel* pModel,
                                             const GXColor& rColor) {
    RP_ASSERT(pModel != NULL);
    if (pModel->GetKind() != RPGrpModel::Kind_RFL) {
        return;
    }

    static_cast<RPGrpModelRfl*>(pModel)->SetBrightnessColor(rColor);
}

/**
 * @brief Loads all static lifetime resources required by this manager
 */
void RPSysKokeshiManager::LoadStaticResource() {
    RPSysSystem* pSystem = RP_GET_INSTANCE(RPSysSystem);
    RP_ASSERT(pSystem != NULL);

    EGG::Heap* pHeap = pSystem->getResourceHeap();
    RP_ASSERT(pHeap != NULL);

    RPSysResourceManager* pResourceManager =
        RP_GET_INSTANCE(RPSysResourceManager);
    RP_ASSERT(pResourceManager != NULL);

    pResourceManager->LoadKokeshiArchive();
    EGG::Archive* pKokeshiArchive = pResourceManager->GetKokeshiArchive();
    RP_ASSERT(pKokeshiArchive != NULL);

    u32 resSize = 0;
    void* pRes = RPSysResourceManager::GetFileFromArchive(
        pKokeshiArchive, cRflResName, &resSize);
    RP_ASSERT(pRes != NULL);

    pSystem->startLoadCount();

    RFLErrcode err = RFLErrcode_NANDCommandfail;
    s32 reason = NAND_RESULT_BUSY;

    while (err == RFLErrcode_NANDCommandfail && reason == NAND_RESULT_BUSY) {
        err = RFLInitRes(mpWork, pRes, resSize, false);

        if (err == RFLErrcode_NANDCommandfail) {
            reason = RFLGetLastReason();
        }

        // Time out eventually
        if (pSystem->isLoadCountEnd()) {
            break;
        }
    }

    switch (err) {
    case RFLErrcode_Success: {
        mLoadResult = cLoadResult_Success;
        break;
    }

    case RFLErrcode_NANDCommandfail: {
        if (RFLGetLastReason() == NAND_RESULT_BUSY) {
            mLoadResult = cLoadResult_Busy;
        } else {
            mLoadResult = cLoadResult_Fail;
        }
        break;
    }

    case RFLErrcode_Loadfail:
    case RFLErrcode_Fatal: {
        mLoadResult = cLoadResult_Fail;
        break;
    }

    case RFLErrcode_NotAvailable:
    default: {
        RP_PANIC("RFLInitRes : Unknown error code!\n");
        mLoadResult = cLoadResult_Fail;
        break;
    }
    }

    void* pData = RPSysResourceManager::GetMessageResource(cCommonMessageName);
    RP_ASSERT(pData != NULL);

    mpMessage = new (pHeap) RPSysMessage(pData, pHeap);
    RP_ASSERT(mpMessage != NULL);

    static const bmg_message GUEST_NAME_MSGS[RFL_DEFAULTDB_SIZE] = {
        MSG_TUPLE(CMN_MSG_660_000), MSG_TUPLE(CMN_MSG_661_000),
        MSG_TUPLE(CMN_MSG_662_000), MSG_TUPLE(CMN_MSG_663_000),
        MSG_TUPLE(CMN_MSG_664_000), MSG_TUPLE(CMN_MSG_665_000),
    };

    for (u16 i = 0; i < RFL_DEFAULTDB_SIZE; i++) {
        mpGuestNames[i] = mpMessage->GetMsg(GUEST_NAME_MSGS[i].group,
                                            GUEST_NAME_MSGS[i].index);
    }
}

/**
 * @brief Creates a Kokeshi-related model
 *
 * @param pData Resource file data
 * @param index Model index
 * @param viewNo Renderer view ID
 * @param typeOption Model type option
 * @param bufferOption nw4r::g3d replacement buffer option
 */
RPGrpModel* RPSysKokeshiManager::CreateModel(void* pData, u16 index, u8 viewNo,
                                             u32 typeOption, u32 bufferOption) {
    RP_ASSERT(pData != NULL);

    RPGrpModelResManager* pModelResManager = RPGrpModelResManager::GetCurrent();
    RP_ASSERT(pModelResManager != NULL);

    s32 chan = WPAD_CHAN_INVALID;
    bool isConResFile = false;

    if (mpStoreManager != NULL) {
        chan = GetCurrentStoreChan();

        if (chan != WPAD_CHAN_INVALID &&
            pModelResManager->SearchData(pData) == -1) {

            isConResFile = true;
        }
    }

    RPGrpHandle fileHandle =
        pModelResManager->CreateData(RPGrpModelResManager::Type_ResFile, pData);

    void* pMdlData = pModelResManager->GetPtr( //
        RPGrpModelResManager::Type_ResMdl, fileHandle, index);

    RPGrpHandle mdlHandle = pModelResManager->CreateData( //
        RPGrpModelResManager::Type_ResMdl, pMdlData);

    RPGrpModel* pModel = RPGrpModel::Construct(    //
        mdlHandle,                                 //
        viewNo,                                    //
        typeOption,                                //
        bufferOption |                             //
            nw4r::g3d::ScnMdl::BUFFER_RESTEXOBJ |  //
            nw4r::g3d::ScnMdl::BUFFER_RESGENMODE | //
            nw4r::g3d::ScnMdl::BUFFER_RESTEVCOLOR  //
    );
    RP_ASSERT(pModel != NULL);

    if (mpStoreManager != NULL && chan != WPAD_CHAN_INVALID) {
        if (isConResFile) {
            mpStoreManager->appendRes(chan, fileHandle);
            mpStoreManager->appendRes(chan, mdlHandle);
        }

        mpStoreManager->appendModel(chan, pModel);
    }

    return pModel;
}

/**
 * @brief Creates a Kokeshi face model
 *
 * @param location Mii location
 * @param resolution Texture resolution
 * @param exprFlag Facial expression flags
 * @param viewNo Renderer view ID
 */
RPGrpModel*
RPSysKokeshiManager::CreateNigaoeModel(const RPSysKokeshiLocation& location,
                                       RFLResolution resolution, u32 exprFlags,
                                       u8 viewNo) {
    s32 chan = WPAD_CHAN_INVALID;

    if (mpStoreManager != NULL) {
        chan = GetCurrentStoreChan();
    }

    RFLSetCoordinate(RFLCoordinateType_X, RFLCoordinateType_Y);

    u16 index = location.GetIndex();
    RFLMiddleDB* pMiddleDB = NULL;

    if (location.GetDataSource() == RFLDataSource_Middle) {
        RP_ASSERT(location.GetMiddleDB() != NULL);
        location.GetMiddleDB()->GetRFLMiddleDB(index, &pMiddleDB, &index);
    }

    RPGrpModelRfl* pModel = RPGrpModelRfl::Construct( //
        location.GetDataSource(),                     //
        index,                                        //
        pMiddleDB,                                    //
        resolution,                                   //
        exprFlags | RFLExpFlag_Normal,                //
        viewNo                                        //
    );
    RP_ASSERT(pModel != NULL);

    if (mpStoreManager != NULL && chan != WPAD_CHAN_INVALID) {
        mpStoreManager->appendModel(chan, pModel);
    }

    return pModel;
}

/**
 * @brief Creates a texture from a resource file
 *
 * @param pData Resource file data
 * @param pName Texture name
 */
RPGrpTexture* RPSysKokeshiManager::CreateTexture(void* pData,
                                                 const char* pName) {
    RP_ASSERT(pData != NULL);

    RPGrpModelResManager* pModelResManager = RPGrpModelResManager::GetCurrent();
    RP_ASSERT(pModelResManager != NULL);

    s32 chan = WPAD_CHAN_INVALID;
    bool isConResFile = false;

    if (mpStoreManager != NULL) {
        chan = GetCurrentStoreChan();

        if (chan != WPAD_CHAN_INVALID &&
            pModelResManager->SearchData(pData) == -1) {

            isConResFile = true;
        }
    }

    RPGrpHandle fileHandle =
        pModelResManager->CreateData(RPGrpModelResManager::Type_ResFile, pData);

    void* pTexData = pModelResManager->GetPtr(RPGrpModelResManager::Type_ResTex,
                                              fileHandle, pName);
    RPGrpHandle texHandle = pModelResManager->CreateData(
        RPGrpModelResManager::Type_ResTex, pTexData);

    RPGrpTexture* pTexture = new RPGrpTexture(fileHandle, pName);
    RP_ASSERT(pTexture != NULL);

    if (mpStoreManager != NULL && chan != WPAD_CHAN_INVALID) {
        if (isConResFile) {
            mpStoreManager->appendRes(chan, fileHandle);
            mpStoreManager->appendRes(chan, texHandle);
        }
    }

    return pTexture;
}

/**
 * @brief Creates a texture from an image
 *
 * @param pData Texture image data
 */
EGG::ResTIMG* RPSysKokeshiManager::CreateTexture(void* pData) {
    RP_ASSERT(pData != NULL);
    return static_cast<EGG::ResTIMG*>(pData);
}

/**
 * @brief Changes the clothing textures of the specified Mii model
 *
 * @param pModel Mii model
 * @param pColorFavoriteTex Texture used to apply the favorite color
 * @param pSkinBloomTex Texture used to apply the skin bloom effect
 */
void RPSysKokeshiManager::ChangeTexture(RPGrpModel* pModel,
                                        RPGrpTexture* pColorFavoriteTex,
                                        RPGrpTexture* pSkinBloomTex) {
    RP_ASSERT(pModel != NULL);
    RP_ASSERT(pColorFavoriteTex != NULL);
    RP_ASSERT(pSkinBloomTex != NULL);

    u16 num = 0;

    num = pModel->ReplaceTexture(                              //
        cClothingTextureNames[cClothingTexture_FavoriteColor], //
        *pColorFavoriteTex, true);

    RP_ASSERT(num);

    pModel->ReplaceTexture(                                //
        cClothingTextureNames[cClothingTexture_SkinBloom], //
        *pSkinBloomTex, true);

    RP_ASSERT(num);
}

/**
 * @brief Sets the material colors of the specified Mii model
 *
 * @param pModel Mii model
 * @param body Body color
 * @param skin Skin color
 */
void RPSysKokeshiManager::SetMatColor(RPGrpModel* pModel, GXColor body,
                                      GXColor skin) {
    RP_ASSERT(pModel != NULL);

    RPGrpModelMaterial* pMaterial = pModel->GetMaterial(cMainMaterialName);
    RP_ASSERT(pMaterial != NULL);

    RPGrpModelMaterial::MatTevColor* pMatTevColor = pMaterial->GetMatTevColor();
    RP_ASSERT(pMatTevColor != NULL);

    static const u8 TEV_REGS[] = {
        RPGrpModelMaterial::ETevColor_Reg0, // body color
        RPGrpModelMaterial::ETevColor_Reg1  // skin color
    };

    pMatTevColor->SetTevColor(TEV_REGS[0], body);
    pMatTevColor->SetTevColor(TEV_REGS[1], skin);

    pMaterial->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_ResMatTev);
}

/**
 * @brief Configures the TEV color effect of the specified Mii model
 *
 * @param pModel Mii model
 * @param alpha Effect alpha
 * @param r Red component
 * @param g Green component
 * @param b Blue component
 */
void RPSysKokeshiManager::SetMatTevColorEffect(RPGrpModel* pModel, u8 alpha,
                                               u8 r, u8 g, u8 b) {
    RP_ASSERT(pModel != NULL);

    RPGrpModelMaterial* pMaterial = pModel->GetMaterial(cMainMaterialName);
    RP_ASSERT(pMaterial != NULL);

    RPGrpModelMaterial::MatTevColor* pMatTevColor = pMaterial->GetMatTevColor();
    RP_ASSERT(pMatTevColor != NULL);

    pMatTevColor->SetTevColorAlpha(RPGrpModelMaterial::ETevColor_Reg2, alpha);
    pMatTevColor->SetTevKColor(RPGrpModelMaterial::ETevKColor_Reg0, r, g, b);

    pMaterial->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_ResMatTev);
}

/**
 * @brief Gets the additional info about the specified Mii
 *
 * @param location Mii location
 * @param[out] pInfo Additional info
 */
void RPSysKokeshiManager::GetAdditionalInfo(
    const RPSysKokeshiLocation& location, RFLAdditionalInfo* pInfo) {

    RP_ASSERT(pInfo != NULL);

    u16 index = location.GetIndex();
    RFLMiddleDB* pMiddleDB = NULL;

    if (location.GetDataSource() == RFLDataSource_Middle) {
        RP_ASSERT(location.GetMiddleDB() != NULL);
        location.GetMiddleDB()->GetRFLMiddleDB(location.GetIndex(), &pMiddleDB,
                                               &index);
    }

    RFLGetAdditionalInfo(pInfo, location.GetDataSource(), pMiddleDB, index);
}

/**
 * @brief Removes the model's scaling from the transformation matrix
 *
 * @param[out] pOut Transformation matrix with scaling removed
 * @param pModel Model whose scale should be used
 * @param pIn Initial transformation matrix
 */
void RPSysKokeshiManager::GetModelBaseScaleInvalidatedMtx(
    nw4r::math::MTX34* pOut, RPGrpModel* pModel, const nw4r::math::MTX34* pIn) {

    RP_ASSERT(pOut != NULL);
    RP_ASSERT(pModel != NULL);
    RP_ASSERT(pIn != NULL);

    nw4r::math::VEC3 scale = pModel->GetBaseScale();

    EGG::Vector3f inv;
    inv.x = 1.0f / scale.x;
    inv.y = 1.0f / scale.y;
    inv.z = 1.0f / scale.z;

    nw4r::math::MTX34Copy(pOut, pIn);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            pOut->m[i][j] *= inv(j);
        }
    }
}

/**
 * @brief Gets the archive filename for the specified hand type
 *
 * @param type Hand model type
 */
const char* RPSysKokeshiManager::GetHandFileName(u32 type) {
    RP_ASSERT(type < cHandType_Max);
    return cHandFileNames[type];
}

/**
 * @brief Gets the Mii location for the specified player slot
 * @details If the specified index is invalid, this function provides a
 * random guest Mii location.
 *
 * @param playerNo Player index
 * @param[out] pLocation Mii location
 */
void RPSysKokeshiManager::GetLocationPlayer(u8 playerNo,
                                            RPSysKokeshiLocation* pLocation) {
    RP_ASSERT(playerNo < RP_MAX_PLAYERS);
    RP_ASSERT(pLocation != NULL);

    RPSysPlayerMgr* pPlayerMgr = RP_GET_INSTANCE(RPSysPlayerMgr);
    RP_ASSERT(pPlayerMgr != NULL);

    if (pPlayerMgr->getPlayerNum() > playerNo) {
        const RPSysPlayer* pPlayer = pPlayerMgr->getPlayer(playerNo);
        RP_ASSERT(pPlayer != NULL);

        RFLDataSource src =
            static_cast<RFLDataSource>(pPlayer->getDataSource());

        pLocation->SetDataSource(src);
        pLocation->SetIndex(pPlayer->getIndex());
        pLocation->SetMiddleDB(NULL);
    } else {
        // Pick a random guest Mii
        u16 index = RPUtlRandom::getU32(RFL_DEFAULTDB_SIZE);

        pLocation->SetDataSource(RFLDataSource_Default);
        pLocation->SetIndex(index);
        pLocation->SetMiddleDB(NULL);
    }
}

/**
 * @brief Gets the Mii location of a "friend" Mii
 *
 * @param src Mii data source
 * @param pMiddleDB Middle database (for RFLDataSource_Middle)
 * @param[out] pLocation Mii location
 */
void RPSysKokeshiManager::GetLocationFriend(RFLDataSource src,
                                            RPSysMiddleDB* pMiddleDB,
                                            RPSysKokeshiLocation* pLocation) {
    RP_ASSERT(pLocation != NULL);

    RPSysKokeshiManager* pKokeshiManager = RP_GET_INSTANCE(RPSysKokeshiManager);
    RP_ASSERT(pKokeshiManager != NULL);

    switch (src) {
    case RFLDataSource_Official: {
        u16 index = 0;
        bool valid = false;

        // Try picking a random Mii from the official database
        for (u16 i = 0; i < mRandomRetryNum; i++) {
            index = RPUtlRandom::getU32(RFL_DATABASE_SIZE);

            if (mpOfficialDB->GetState(index) == cOfficialDBState_Valid) {
                valid = true;
                pLocation->SetDataSource(RFLDataSource_Official);
                break;
            }
        }

        // Linear search for the first valid Mii
        if (!valid) {
            for (u16 i = 0; i < RFL_DATABASE_SIZE; i++) {
                index = i;

                if (mpOfficialDB->GetState(i) == cOfficialDBState_Valid) {
                    valid = true;
                    pLocation->SetDataSource(RFLDataSource_Official);
                    break;
                }
            }
        }

        // No valid official Miis, select a random guest
        if (!valid) {
            index = RPUtlRandom::getU32(RFL_DEFAULTDB_SIZE);
            pLocation->SetDataSource(RFLDataSource_Default);
        }

        pLocation->SetIndex(index);
        pLocation->SetMiddleDB(NULL);

        break;
    }

    case RFLDataSource_Middle: {
        RP_ASSERT(pMiddleDB != NULL);

        pLocation->SetMiddleDB(pMiddleDB);
        pLocation->SetDataSource(RFLDataSource_Middle);

        u16 index = 0;
        bool valid = false;
        RPSysKokeshiLocation player;

        // Find the next non-player Mii from the middle database
        while (!valid) {
            pLocation->SetIndex(pMiddleDB->GetCurrentIndex());
            valid = true;

            if (pMiddleDB->GetStoredNum() > pMiddleDB->GetCurrentIndex()) {
                RFLAdditionalInfo middleInfo;
                GetAdditionalInfo(*pLocation, &middleInfo);

                // Make sure this Mii was not chosen by any player
                for (u32 i = 0; i < RP_MAX_CONTROLLERS; i++) {
                    GetLocationPlayer(i, &player);

                    RFLAdditionalInfo playerInfo;
                    GetAdditionalInfo(player, &playerInfo);

                    bool isPlayer = true;

                    for (u32 i = 0; i < RFL_CREATEID_LEN; i++) {
                        if (playerInfo.createID.data[i] !=
                            middleInfo.createID.data[i]) {

                            isPlayer = false;
                            break;
                        }
                    }

                    if (isPlayer) {
                        valid = false;
                        break;
                    }
                }
            }

            pMiddleDB->IncrementCurrentIndex();

            if (valid || ++index >= RP_MAX_CONTROLLERS) {
                break;
            }
        }

        break;
    }

    default: {
        RP_PANIC("Invalid data source!\n");
        break;
    }
    }
}

/**
 * @brief Registers the specified Mii location with the official database
 *
 * @param location Mii location
 */
void RPSysKokeshiManager::RegistLocation(const RPSysKokeshiLocation& location) {
    if (location.GetDataSource() != RFLDataSource_Official) {
        return;
    }

    mpOfficialDB->SetState(location.GetIndex(), cOfficialDBState_Registered);
}

/**
 * @brief Sets the controller Mii store manager
 *
 * @param pStoreManager Store manager
 */
void RPSysKokeshiManager::SetStoreManager(
    RPSysConKokeStoreManager* pStoreManager) {

    mpStoreManager = pStoreManager;
}

/**
 * @brief Clears the controller Mii store manager
 */
void RPSysKokeshiManager::ClearStoreManager() {
    mpStoreManager = NULL;
}

/**
 * @brief Updates the controller Mii store manager's state
 */
void RPSysKokeshiManager::UpdateStoreManager() {
    if (mpStoreManager != NULL) {
        mpStoreManager->createResource();
    }
}

/**
 * @brief Gets the controller channel of the active store manager
 *
 * @return Controller channel
 */
s32 RPSysKokeshiManager::GetCurrentStoreChan() const {
    RPSysSystem* pSystem = RP_GET_INSTANCE(RPSysSystem);
    RP_ASSERT(pSystem != NULL);

    EGG::Heap* pCurrentHeap = EGG::Heap::getCurrentHeap();
    RP_ASSERT(pCurrentHeap != NULL);

    for (int i = 0; i < RP_MAX_CONTROLLERS; i++) {
        if (mpStoreManager->getResourceHeap(i) == pCurrentHeap) {
            return i;
        }
    }

    return -1;
}
