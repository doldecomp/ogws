#include <Pack/RPAssert.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>

#include <RVLFaceLib.h>

#include <egg/core.h>

/**
 * @brief Constructor
 *
 * @param pGenInfo Mii generation parameters
 */
RPSysKokeshi::RPSysKokeshi(const RPSysKokeshiGenInfo* pGenInfo)
    : RPSysAvatar(pGenInfo) {

    RP_ASSERT(pGenInfo != NULL);
    Construct();
}

/**
 * @brief Destructor
 */
RPSysKokeshi::~RPSysKokeshi() {}

/**
 * @brief Loads the assets necessary for this avatar
 *
 * @param pOverloadInfo Avatar overload parameters
 */
void RPSysKokeshi::LoadResource(const RPSysKokeshiOverloadInfo* pOverloadInfo) {
    RPSysAvatar::LoadResource(pOverloadInfo);

    void* pData = NULL;

    RPSysResourceManager* pResourceManager =
        RP_GET_INSTANCE(RPSysResourceManager);
    RP_ASSERT(pResourceManager != NULL);

    RPSysKokeshiManager* pKokeshiManager = RP_GET_INSTANCE(RPSysKokeshiManager);
    RP_ASSERT(pKokeshiManager != NULL);

    IRPSysKokeshiBodyManager* pBodyManager = pKokeshiManager->GetBodyManager();
    RP_ASSERT(pBodyManager != NULL);

    EGG::Archive* pKokeshiArchive = pResourceManager->GetKokeshiArchive();
    RP_ASSERT(pKokeshiArchive != NULL);

    //
    // Create the body model
    //

    const char* pBodyFileName = pBodyManager->GetBodyFileName(
        mGenInfo.GetBodyType(), static_cast<RFLSex>(mAdditionalInfo.sex));

    pData = RPSysResourceManager::GetFileFromArchive(pKokeshiArchive,
                                                     pBodyFileName);
    RP_ASSERT(pData != NULL);

    u16 bodyIdx = pBodyManager->GetBodyModelIndex(
        mGenInfo.GetBodyType(), static_cast<RFLSex>(mAdditionalInfo.sex),
        mAdditionalInfo.height, mAdditionalInfo.build);

    mpBodyModel = pKokeshiManager->CreateModel( //
        pData,                                  //
        bodyIdx,                                //
        mGenInfo.GetViewNum(),                  //
        mGenInfo.GetTypeOption(),               //
        mGenInfo.GetBufferOption()              //
    );
    RP_ASSERT(mpBodyModel != NULL);

    //
    // Create the hand models
    //

    const char* pHandFileName =
        pKokeshiManager->GetHandFileName(mGenInfo.GetHandType());

    pData = RPSysResourceManager::GetFileFromArchive(pKokeshiArchive,
                                                     pHandFileName);
    RP_ASSERT(pData != NULL);

    mpLeftHandModel = pKokeshiManager->CreateModel( //
        pData,                                      //
        0,                                          //
        mGenInfo.GetViewNum(),                      //
        mGenInfo.GetTypeOption(),                   //
        mGenInfo.GetBufferOption()                  //
    );
    RP_ASSERT(mpLeftHandModel != NULL);

    mpRightHandModel = pKokeshiManager->CreateModel( //
        pData,                                       //
        0,                                           //
        mGenInfo.GetViewNum(),                       //
        mGenInfo.GetTypeOption(),                    //
        mGenInfo.GetBufferOption()                   //
    );
    RP_ASSERT(mpRightHandModel != NULL);

    //
    // Create the clothes model
    //

    // Assign random clothes if requested via the overload info
    u16 clothesType = mOverloadInfo.GetClothesType();

    if (clothesType == RPSysKokeshiManager::cClothesType_Random) {
        switch (mGenInfo.GetGenType()) {
        case RPSysKokeshiManager::cGenType_Player: {
            clothesType = mGenInfo.GetPlayerNo();
            break;
        }

        case RPSysKokeshiManager::cGenType_Friend:
        case RPSysKokeshiManager::cGenType_Direct: {
            clothesType = static_cast<u8>(
                pBodyManager->GetFriendClothesStartIndex() +
                RPUtlRandom::getU32(
                    pBodyManager->GetFriendClothesIndexRange()));
            break;
        }

        default: {
            RP_PANIC("Invalid gen type!\n");
            break;
        }
        }

        mOverloadInfo.SetClothesType(clothesType);
    }

    // Open the clothes archive
    const char* pClothFileName = pBodyManager->GetClothesFileName();

    pData = RPSysResourceManager::GetFileFromArchive(pKokeshiArchive,
                                                     pClothFileName);
    RP_ASSERT(pData != NULL);

    // Determine the correct type of clothes
    const char* pClothNameA = NULL;
    const char* pClothNameB = NULL;
    pBodyManager->GetClothesName(clothesType,
                                 static_cast<RFLSex>(mAdditionalInfo.sex),
                                 &pClothNameA, &pClothNameB);

    // Change the clothes textures
    RPGrpTexture* pClothTexA =
        pKokeshiManager->CreateTexture(pData, pClothNameA);
    RPGrpTexture* pClothTexB =
        pKokeshiManager->CreateTexture(pData, pClothNameB);

    pKokeshiManager->ChangeTexture(mpBodyModel, pClothTexA, pClothTexB);
    pKokeshiManager->ChangeTexture(mpLeftHandModel, pClothTexA, pClothTexB);
    pKokeshiManager->ChangeTexture(mpRightHandModel, pClothTexA, pClothTexB);

    // Apply favorite/skin color to the models
    GXColor favColor = GetFavoriteColor();
    GXColor skinColor = GetSkinColor();

    pKokeshiManager->SetMatColor(mpBodyModel, favColor, skinColor);
    pKokeshiManager->SetMatColor(mpLeftHandModel, favColor, skinColor);
    pKokeshiManager->SetMatColor(mpRightHandModel, favColor, skinColor);

    if (mpHeadModel->GetKind() == RPGrpModel::Kind_RFL) {
        static_cast<RPGrpModelRfl*>(mpHeadModel)
            ->SetOutputAlpha(pKokeshiManager->GetOutputAlpha());
    }
}

/**
 * @brief Applies all lightmap textures to this avatar
 *
 * @param scene Model scene index
 */
void RPSysKokeshi::ApplyLightTexture(u8 scene) {
    RPGrpModelManager* pModelManager = RPGrpModelManager::GetCurrent();
    RP_ASSERT(pModelManager != NULL);

    RPGrpDrawPathManager* pDrawPathManager =
        pModelManager->GetDrawPathManager(scene);
    RP_ASSERT(pDrawPathManager != NULL);

    RPGrpDrawPathLightMap* pLightMap = pDrawPathManager->GetDrawPathLightMap();
    RP_ASSERT(pLightMap != NULL);

    for (u8 i = 0; i < RPSysKokeshiManager::cLightMap_Max; i++) {
        pLightMap->ReplaceModelTexture(
            RPSysKokeshiManager::GetLightMapTextureName(i), mpHeadModel);

        pLightMap->ReplaceModelTexture(
            RPSysKokeshiManager::GetLightMapTextureName(i), mpBodyModel);

        pLightMap->ReplaceModelTexture(
            RPSysKokeshiManager::GetLightMapTextureName(i), mpLeftHandModel);

        pLightMap->ReplaceModelTexture(
            RPSysKokeshiManager::GetLightMapTextureName(i), mpRightHandModel);
    }
}

/**
 * @brief Gets the transformation matrix of the head joint
 *
 * @param[out] pDst Transformation matrix
 */
void RPSysKokeshi::GetHeadJointMtx(EGG::Matrix34f* pDst) {
    RP_ASSERT(pDst != NULL);

    RPSysKokeshiManager* pKokeshiManager = RP_GET_INSTANCE(RPSysKokeshiManager);
    RP_ASSERT(pKokeshiManager != NULL);

    IRPSysKokeshiBodyManager* pBodyManager = pKokeshiManager->GetBodyManager();
    RP_ASSERT(pBodyManager != NULL);

    pBodyManager->GetHeadJointMtx(mGenInfo.GetBodyType(), mpBodyModel, pDst);
}

/**
 * @brief Gets the transformation matrix of the left hand joint
 *
 * @param[out] pDst Transformation matrix
 */
void RPSysKokeshi::GetLeftHandJointMtx(EGG::Matrix34f* pDst) {
    RP_ASSERT(pDst != NULL);

    RPSysKokeshiManager* pKokeshiManager = RP_GET_INSTANCE(RPSysKokeshiManager);
    RP_ASSERT(pKokeshiManager != NULL);

    IRPSysKokeshiBodyManager* pBodyManager = pKokeshiManager->GetBodyManager();
    RP_ASSERT(pBodyManager != NULL);

    pBodyManager->GetLeftHandJointMtx(mGenInfo.GetBodyType(), mpBodyModel,
                                      pDst);
}

/**
 * @brief Gets the transformation matrix of the right hand joint
 *
 * @param[out] pDst Transformation matrix
 */
void RPSysKokeshi::GetRightHandJointMtx(EGG::Matrix34f* pDst) {
    RP_ASSERT(pDst != NULL);

    RPSysKokeshiManager* pKokeshiManager = RP_GET_INSTANCE(RPSysKokeshiManager);
    RP_ASSERT(pKokeshiManager != NULL);

    IRPSysKokeshiBodyManager* pBodyManager = pKokeshiManager->GetBodyManager();
    RP_ASSERT(pBodyManager != NULL);

    pBodyManager->GetRightHandJointMtx(mGenInfo.GetBodyType(), mpBodyModel,
                                       pDst);
}

/**
 * @brief Performs post-constructor initialization
 */
void RPSysKokeshi::Construct() {
    RPSysAvatar::Construct();

    RPSysKokeshiManager* pKokeshiManager = RP_GET_INSTANCE(RPSysKokeshiManager);
    RP_ASSERT(pKokeshiManager != NULL);

    RPSysKokeshiLocation location;

    switch (mGenInfo.GetGenType()) {
    case RPSysKokeshiManager::cGenType_Player: {
        pKokeshiManager->GetLocationPlayer(mGenInfo.GetPlayerNo(), &location);

        mGenInfo.SetLocation(location);
        break;
    }

    case RPSysKokeshiManager::cGenType_Friend: {
        pKokeshiManager->GetLocationFriend(
            mGenInfo.GetLocation().GetDataSource(),
            mGenInfo.GetLocation().GetMiddleDB(), &location);

        mGenInfo.SetLocation(location);
        break;
    }

    case RPSysKokeshiManager::cGenType_Direct: {
        location = mGenInfo.GetLocation();
        break;
    }

    default: {
        RP_PANIC("Invalid gen type!\n");
        break;
    }
    }

    mpHeadModel = pKokeshiManager->CreateNigaoeModel( //
        location,                                     //
        mGenInfo.GetResolution(),                     //
        mGenInfo.GetExpressionFlag(),                 //
        mGenInfo.GetViewNum()                         //
    );
    RP_ASSERT(mpHeadModel != NULL);

    RPSysAvatar::Setup();
}
