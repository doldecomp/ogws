#include <Pack/RPAssert.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <RVLFaceLib.h>

#include <nw4r/g3d.h>

#include <revolution/GX.h>
#include <revolution/MTX.h>

namespace {

/**
 * @brief Draws an axis-aligned quad
 *
 * @param t Top position
 * @param b Bottom position
 * @param l Left position
 * @param r Right position
 * @param texture Whether to send texture coordinates
 */
void DrawQuad(f32 t, f32 b, f32 l, f32 r, bool texture) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    {
        GXPosition3f32(l, t, 0.0f);
        if (texture) {
            GXTexCoord2f32(0.0f, 0.0f);
        }

        GXPosition3f32(r, t, 0.0f);
        if (texture) {
            GXTexCoord2f32(1.0f, 0.0f);
        }

        GXPosition3f32(r, b, 0.0f);
        if (texture) {
            GXTexCoord2f32(1.0f, 1.0f);
        }

        GXPosition3f32(l, b, 0.0f);
        if (texture) {
            GXTexCoord2f32(0.0f, 1.0f);
        }
    }
    GXEnd();
}

} // namespace

/**
 * @brief Lightmap texture file names
 */
// clang-format off
const char* RPSysKokeshiIcon::cLightTextureFileNames[RPSysKokeshiManager::cLightMap_Max] = {
    "lm_0.bti",
    "lm_1.bti",
};
// clang-format on

/**
 * @brief Constructor
 *
 * @param pGenInfo Mii generation parameters
 */
RPSysKokeshiIcon::RPSysKokeshiIcon(const RPSysKokeshiGenInfo* pGenInfo)
    : RPSysAvatar(pGenInfo) {

    RP_ASSERT(pGenInfo != NULL);
    Construct();
}

/**
 * @brief Destructor
 */
RPSysKokeshiIcon::~RPSysKokeshiIcon() {}

/**
 * @brief Loads the assets necessary for this avatar
 *
 * @param pOverloadInfo Overload parameters
 */
void RPSysKokeshiIcon::LoadResource(
    const RPSysKokeshiOverloadInfo* pOverloadInfo) {

    RPSysAvatar::LoadResource(pOverloadInfo);
}

/**
 * @brief Configures a model for use with icon rendering
 *
 * @param pModel Mii model
 */
void RPSysKokeshiIcon::SetupModel(RPGrpModel* pModel) {
    RP_ASSERT(pModel != NULL);

    RPSysResourceManager* pResourceManager =
        RP_GET_INSTANCE(RPSysResourceManager);

    EGG::Archive* pCommonArchive = pResourceManager->GetStaticCommonArchive();
    RP_ASSERT(pCommonArchive != NULL);

    for (u32 i = 0; i < RPSysKokeshiManager::cLightMap_Max; i++) {
        void* pTexData = RPSysResourceManager::GetFileFromArchive(
            pCommonArchive, GetLightMapFileName(i));

        RP_ASSERT(pTexData != NULL);
        RPGrpTexture tex(static_cast<EGG::ResTIMG*>(pTexData));

        u16 num = pModel->ReplaceTexture(
            RPSysKokeshiManager::GetLightMapTextureName(i), tex, true);

        RP_ASSERT(num);
    }

    if (pModel->GetKind() == RPGrpModel::Kind_RFL) {
        static_cast<RPGrpModelRfl*>(pModel)-> //
            SetMaterialType(RPGrpModelRfl::MaterialType_1);
    }

    RPSysKokeshiManager* pKokeshiManager = RP_GET_INSTANCE(RPSysKokeshiManager);
    RP_ASSERT(pKokeshiManager != NULL);

    // Convert to original model scale
    f32 scale = 1.0f / pKokeshiManager->GetNigaoeScale();
    pModel->SetBaseScale(scale);
    pModel->Calc();

    if (pModel->GetKind() == RPGrpModel::Kind_RFL) {
        static_cast<RPGrpModelRfl*>(pModel)->SetOutputAlpha(255);
    }
}

/**
 * @brief Creates a cap texture for icon rendering
 *
 * @param width Texture width
 * @param height Texture height
 * @param format Texture format
 */
void RPSysKokeshiIcon::InitCapTexture(u16 width, u16 height, GXTexFmt format) {
    RP_ASSERT((width * height * cPixelSize) % 32 == 0);

    mpCapTexture = new EGG::CapTexture(width, height, format);
    RP_ASSERT(mpCapTexture != NULL);

    mpCapTexture->configure();
    mpCapTexture->allocWithHeaderDebug();
    mpCapTexture->invalidate();

    mpCapTexture->setMinFilter(GX_NEAR);
    mpCapTexture->setMagFilter(GX_NEAR);
}

/**
 * @brief Gets the texture created for this icon
 */
EGG::ResTIMG* RPSysKokeshiIcon::GetResTIMG() {
    EGG::ResTIMG* pResTIMG = mpCapTexture->getResTIMG();
    RP_ASSERT(pResTIMG != NULL);
    return pResTIMG;
}

/**
 * @brief Applies all lightmap textures to this avatar
 *
 * @param scene Model scene index
 */
void RPSysKokeshiIcon::ApplyLightTexture(u8 /* scene */) {}

/**
 * @brief Configures a NW4R camera to capture view this icon's model
 *
 * @param cam G3D camera
 * @param width Texture width
 * @param height Texture heigth
 * @param view Icon viewpoint
 */
void RPSysKokeshiIcon::SetupCamera(nw4r::g3d::Camera cam, u16 width, u16 height,
                                   RPSysKokeshiManager::IconView view) {
    switch (view) {
    case RPSysKokeshiManager::cIconView_Front: {
        cam.SetPosition(32.5f, 600.0f, 0.0f);
        break;
    }

    case RPSysKokeshiManager::cIconView_Back: {
        cam.SetPosition(32.5f, -600.0f, 0.0f);
        break;
    }

    case RPSysKokeshiManager::cIconView_CloseUp: {
        cam.SetPosition(32.5f, 450.0f, 0.0f);
        break;
    }

    default: {
        RP_PANIC("Invalid icon view!\n");
        break;
    }
    }

    nw4r::math::VEC3 target(32.5f, 0.0f, 0.0f);
    nw4r::math::VEC3 up(1.0f, 0.0f, 0.0f);

    nw4r::g3d::Camera::PostureInfo posture;
    posture.tp = nw4r::g3d::Camera::POSTURE_LOOKAT;
    posture.cameraUp = up;
    posture.cameraTarget = target;

    cam.SetPosture(posture);

    f32 fovy;
    f32 aspect = static_cast<f32>(width) / static_cast<f32>(height);

    if (width < height) {
        fovy = nw4r::math::Atan2Rad(43.2f / aspect, 500.0f);
        fovy = 1 / (NW4R_MATH_PI / 180) * fovy * 2;
    } else {
        fovy = nw4r::math::Atan2Rad(43.2f, 500.0f);
        fovy = 1 / (NW4R_MATH_PI / 180) * fovy * 2;
    }

    cam.SetPerspective(fovy, aspect, 1.0f, 1000.0f);

    if (mGenInfo.IsOverSampling()) {
        cam.SetScissor(0, 0, width * 2, height * 2);
    } else {
        cam.SetScissor(0, 0, width, height);
    }

    if (mGenInfo.IsOverSampling()) {
        cam.SetViewport(0.0f, 0.0f, width * 2.0f, height * 2.0f);
        cam.SetViewportZRange(0.0f, 1.0f);
    } else {
        cam.SetViewport(0.0f, 0.0f, width, height);
        cam.SetViewportZRange(0.0f, 1.0f);
    }
}

/**
 * @brief Prepares the GP rendering state
 */
void RPSysKokeshiIcon::BeginMakeTexture() const {
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_NEVER, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetZCompLoc(GX_FALSE);

    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetDither(GX_FALSE);

    GXSetDstAlpha(GX_FALSE, 0);
    GXSetNumChans(0);

    nw4r::g3d::G3dReset();
}

/**
 * @brief Renders this icon and captures it to a texture
 *
 * @param pModel Mii model
 * @param location Mii storage location
 * @param pAllocator Memory allocator
 * @param width Texture width
 * @param height Texture height
 * @param format Texture format
 * @param bgType Background color type
 * @param bgColor Background color (for RFLIconBG_Direct)
 * @param view Icon viewpoint
 */
void RPSysKokeshiIcon::MakeTexture(RPGrpModel* pModel,
                                   const RPSysKokeshiLocation& location,
                                   EGG::Allocator* pAllocator, u16 width,
                                   u16 height, GXTexFmt format,
                                   RFLIconBGType bgType, GXColor bgColor,
                                   RPSysKokeshiManager::IconView view) {
    RP_ASSERT(pModel != NULL);
    RP_ASSERT(pAllocator != NULL);

    SetupModel(pModel);
    ModifyBgColor(location, width, height, format, bgType, bgColor);

    nw4r::g3d::ScnRoot* pScnRoot =
        nw4r::g3d::ScnRoot::Construct(pAllocator, NULL, 32, 256);
    RP_ASSERT(pScnRoot != NULL);

    pScnRoot->SetCurrentCamera(0);

    nw4r::g3d::Camera cam = pScnRoot->GetCurrentCamera();
    SetupCamera(cam, width, height, view);

    BeginMakeTexture();
    {
        pScnRoot->Clear();
        nw4r::g3d::ScnObj* pScnObj = NULL;

        if (pModel->GetKind() == RPGrpModel::Kind_RFL) {
            pScnObj = pModel->GetScnRfl();
        } else {
            pScnObj = pModel->GetScnMdlSimple();
        }

        RP_ASSERT(pScnObj != NULL);

        bool success = pScnRoot->PushBack(pScnObj);
        RP_ASSERT(success);

        pScnRoot->CalcWorld();
        pScnRoot->CalcMaterial();
        pScnRoot->CalcView();

        pScnRoot->GatherDrawScnObj();
        pScnRoot->ZSort();
        pScnRoot->DrawOpa();
        pScnRoot->DrawXlu();
    }
    EndMakeTexture();

    mpCapTexture->enableColorUpdate();
    mpCapTexture->enableAlphaUpdate();

    GXColor black = {0, 0, 0, 0};
    mpCapTexture->setClearColor(black);

    mpCapTexture->enableZBufferUpdate();
    mpCapTexture->setClearZ(GX_CLEAR_Z_MAX);

    mpCapTexture->disableVFilter();
    mpCapTexture->enablePixModeSync();

    if (mGenInfo.IsOverSampling()) {
        mpCapTexture->capture(0, 0, true);
    } else {
        mpCapTexture->capture(0, 0, false);
    }

    mpCapTexture->flush();
}

/**
 * @brief Finalizes the GP rendering state
 */
void RPSysKokeshiIcon::EndMakeTexture() const {
    GXDrawDone();
}

/**
 * @brief Renders an outline in the icon around the Mii's face
 */
void RPSysKokeshiIcon::MakeEdge() {
    f32 width = mGenInfo.GetWidth();
    f32 height = mGenInfo.GetHeight();

    nw4r::math::MTX44 proj;
    C_MTXOrtho(proj, 0.0f, height, 0.0f, width, -10000.0f, 10000.0f);

    GXSetProjection(proj, GX_ORTHOGRAPHIC);

    GXSetCullMode(GX_CULL_BACK);

    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL,
                  GX_DF_CLAMP, GX_AF_SPOT);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL,
                  GX_DF_NONE, GX_AF_NONE);

    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);

    GXSetNumIndStages(0);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);

    GXSetNumTevStages(1);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);

    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);

    GXSetAlphaUpdate(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    RPGrpTexture tex(GetResTIMG());
    GXLoadTexObj(&tex.GetTexObj(), GX_TEXMAP0);

    nw4r::math::MTX34 ident;
    nw4r::math::MTX34Identity(&ident);
    GXLoadPosMtxImm(ident, GX_PNMTX0);
    GXLoadNrmMtxImm(ident, GX_PNMTX0);

    GXSetChanMatColor(GX_COLOR0A0, mGenInfo.GetEdgeColor());

    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO,
                    GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1,
                    GX_TRUE, GX_TEVPREV);

    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_TEXA, GX_CA_ZERO, GX_CA_KONST,
                    GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_COMP_A8_GT, GX_TB_ZERO, GX_CS_SCALE_1,
                    GX_TRUE, GX_TEVPREV);

    //
    // Draw edge outline
    //

    f32 step = 90.0f / static_cast<f32>(mGenInfo.GetEdgeWidth());
    f32 angle = 0.0f;

    while (angle < 360.0f) {
        // clang-format off
        DrawQuad(
            nw4r::math::SinDeg(angle) * mGenInfo.GetEdgeWidth(),
            mGenInfo.GetHeight() + nw4r::math::SinDeg(angle) * mGenInfo.GetEdgeWidth(),
            nw4r::math::CosDeg(angle) * mGenInfo.GetEdgeWidth(),
            mGenInfo.GetWidth() + nw4r::math::CosDeg(angle) * mGenInfo.GetEdgeWidth(),
            true
        );
        // clang-format on

        angle += step;
    }

    //
    // Draw icon background
    //

    GXColor bgColor = mGenInfo.GetIconBGColor();

    if (mGenInfo.GetIconBGType() == RFLIconBG_Favorite) {
        RPSysKokeshiLocation location = mGenInfo.GetLocation();
        RFLAdditionalInfo info;

        RP_GET_INSTANCE(RPSysKokeshiManager)
            ->GetAdditionalInfo(location, &info);

        bgColor =
            RFLGetFavoriteColor(static_cast<RFLFavoriteColor>(info.color));
    }

    bgColor.a = 0;
    GXSetChanMatColor(GX_COLOR0A0, bgColor);

    DrawQuad(                 //
        0.0f,                 //
        mGenInfo.GetHeight(), //
        0.0f,                 //
        mGenInfo.GetWidth(),  //
        true                  //
    );

    //
    // Draw icon face texture
    //

    GXColor white = {255, 255, 255, 255};
    GXSetChanMatColor(GX_COLOR0A0, white);

    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC,
                    GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1,
                    GX_TRUE, GX_TEVPREV);

    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA,
                    GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1,
                    GX_TRUE, GX_TEVPREV);

    DrawQuad(                 //
        0.0f,                 //
        mGenInfo.GetHeight(), //
        0.0f,                 //
        mGenInfo.GetWidth(),  //
        true                  //
    );

    //
    // Draw edge color over the icon border
    //

    GXSetAlphaUpdate(GX_FALSE);
    GXSetColorUpdate(GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);

    GXSetChanMatColor(GX_COLOR0A0, mGenInfo.GetEdgeColor());

    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO,
                    GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1,
                    GX_TRUE, GX_TEVPREV);

    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO,
                    GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, TRUE,
                    GX_TEVPREV);

    DrawQuad(                    //
        0.0f,                    //
        mGenInfo.GetEdgeWidth(), //
        0.0f,                    //
        mGenInfo.GetWidth(),     //
        false                    //
    );

    DrawQuad(                                          //
        0.0f,                                          //
        mGenInfo.GetHeight(),                          //
        mGenInfo.GetWidth() - mGenInfo.GetEdgeWidth(), //
        mGenInfo.GetWidth(),                           //
        false                                          //
    );

    DrawQuad(                                           //
        mGenInfo.GetHeight() - mGenInfo.GetEdgeWidth(), //
        mGenInfo.GetHeight(),                           //
        0.0f,                                           //
        mGenInfo.GetWidth(),                            //
        false                                           //
    );

    DrawQuad(                    //
        0.0f,                    //
        mGenInfo.GetHeight(),    //
        0.0f,                    //
        mGenInfo.GetEdgeWidth(), //
        false                    //
    );

    GXDrawDone();

    mpCapTexture->disableVFilter();
    mpCapTexture->enablePixModeSync();

    if (mGenInfo.IsOverSampling()) {
        mpCapTexture->capture(0, 0, true);
    } else {
        mpCapTexture->capture(0, 0, false);
    }

    mpCapTexture->flush();
}

DECOMP_FORCELITERAL(RPSysKokeshiIcon_cpp,
                    0.0f,
                    1.0f);

/**
 * @brief Applies the background color to the icon texture
 *
 * @param location Mii storage location
 * @param width Texture width
 * @param height Texture height
 * @param format Texture format
 * @param bgType Background color type
 * @param bgColor Background color (for RFLIconBG_Direct)
 */
void RPSysKokeshiIcon::ModifyBgColor(const RPSysKokeshiLocation& location,
                                     u16 width, u16 height, GXTexFmt format,
                                     RFLIconBGType bgType, GXColor bgColor) {

    EGG::ResTIMG* pResTIMG = GetResTIMG();

    if (bgType == RFLIconBG_Favorite) {
        RFLAdditionalInfo info;

        RPSysKokeshiManager* pKokeshiManager =
            RP_GET_INSTANCE(RPSysKokeshiManager);

        RP_ASSERT(pKokeshiManager != NULL);
        pKokeshiManager->GetAdditionalInfo(location, &info);

        bgColor =
            RFLGetFavoriteColor(static_cast<RFLFavoriteColor>(info.color));
    }

    bgColor.a = 0;

    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetDstAlpha(GX_FALSE, 0);

    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetPixelFmt(GX_PF_RGBA6_Z24, GX_ZC_LINEAR);

    GXSetCopyFilter(GX_FALSE, NULL, GX_FALSE, NULL);
    GXSetCopyClamp(GX_CLAMP_ALL);

    if (mGenInfo.IsOverSampling()) {
        GXSetTexCopySrc(0, 0, width * 2, height * 2);
        GXSetTexCopyDst(width, height, format, GX_TRUE);
    } else {
        GXSetTexCopySrc(0, 0, width, height);
        GXSetTexCopyDst(width, height, format, GX_FALSE);
    }

    GXSetCopyClear(bgColor, GX_CLEAR_Z_MAX);

    GXCopyTex(reinterpret_cast<u8*>(pResTIMG) + pResTIMG->imageOffset, GX_TRUE);
    GXPixModeSync();
}

/**
 * @brief Performs post-constructor initialization
 */
void RPSysKokeshiIcon::Construct() {
    RPSysAvatar::Construct();

    RPSysSystem* pSystem = RP_GET_INSTANCE(RPSysSystem);
    RP_ASSERT(pSystem != NULL);

    u16 fbWidth = pSystem->getFBWidth();
    u16 fbHeight = pSystem->getFBHeight();

    RP_ASSERT((mGenInfo.IsOverSampling() && fbWidth / 2 >= mGenInfo.GetWidth())
        || (!mGenInfo.IsOverSampling() && fbWidth >= mGenInfo.GetWidth()));

    RP_ASSERT((mGenInfo.IsOverSampling() && fbHeight / 2 >= mGenInfo.GetHeight())
        || (!mGenInfo.IsOverSampling() && fbHeight >= mGenInfo.GetHeight()));

    InitCapTexture(mGenInfo.GetWidth(), mGenInfo.GetHeight(), GX_TF_RGB5A3);

    EGG::Heap* const pCurrentHeap = EGG::Heap::getCurrentHeap();
    RP_ASSERT(pCurrentHeap != NULL);

    EGG::Allocator* pCurrentAllocator = RPGrpModel::GetAllocator();
    RP_ASSERT(pCurrentAllocator != NULL);

    // TODO(kiwi) I guess 0x200 would cover the ExpHeap + Allocator?
    u32 areaSize = RFLGetWorkSize(TRUE) + 0x200;
    void* pArea = pCurrentHeap->alloc(areaSize, -4);
    RP_ASSERT(pArea != NULL);

    EGG::ExpHeap* const pTmpHeap = EGG::ExpHeap::create(pArea, areaSize);
    RP_ASSERT(pTmpHeap != NULL);

    EGG::Allocator* const pTmpAllocator =
        new (pTmpHeap) EGG::Allocator(pTmpHeap);
    RP_ASSERT(pTmpAllocator != NULL);

    // Take ownership of any graphics allocations
    pTmpHeap->becomeCurrentHeap();
    RPGrpModel::SetAllocator(pTmpAllocator);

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

    RFLResolution resolution = RFLResolution_64;
    if (mGenInfo.GetWidth() > 128 || mGenInfo.GetHeight() > 128) {
        resolution = RFLResolution_256;
    } else if (mGenInfo.GetWidth() > 64 || mGenInfo.GetHeight() > 64) {
        resolution = RFLResolution_128;
    }

    // TODO(kiwi) View ID constants
    // clang-format off
    RPGrpModel* pModel = pKokeshiManager->CreateNigaoeModel(
        location,
        resolution,
        (1 << mGenInfo.GetIconExpression()) | RFLExpFlag_Normal,
        1);
    // clang-format on
    RP_ASSERT(pModel != NULL);

    pKokeshiManager->ChangeExpression(pModel, mGenInfo.GetIconExpression());

    MakeTexture(                   //
        pModel,                    //
        mGenInfo.GetLocation(),    //
        pTmpAllocator,             //
        mGenInfo.GetWidth(),       //
        mGenInfo.GetHeight(),      //
        GX_TF_RGB5A3,              //
        mGenInfo.GetIconBGType(),  //
        mGenInfo.GetIconBGColor(), //
        mGenInfo.GetIconView()     //
    );

    if (mGenInfo.IsEdge()) {
        MakeEdge();
    }

    EGG::ResTIMG* pResTIMG = GetResTIMG();
    RP_ASSERT(pResTIMG != NULL);

    pResTIMG = pKokeshiManager->CreateTexture(pResTIMG);
    RP_ASSERT(pResTIMG != NULL);

    pModel->RemoveGenList();

    // Restore original management
    pTmpHeap->destroy();
    RPGrpModel::SetAllocator(pCurrentAllocator);
    pCurrentHeap->becomeCurrentHeap();

    RPSysAvatar::Setup();
}
