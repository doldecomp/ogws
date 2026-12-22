#include <Pack/RPAssert.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <egg/core.h>

#include <nw4r/ef.h>

#include <revolution/MTX.h>

RP_SINGLETON_IMPL_EX(RPSysEffectMgr);

/**
 * @brief Attaches a new effect creator
 *
 * @param pCreator Effect creator
 * @param type Creator type
 */
void RPSysEffectMgr::setCreator(RPSysEffectCreator* pCreator, u32 type) {
    RP_ASSERT(type < cCreatorType_Max);

    if (pCreator != NULL) {
        mpEffectCreators[type] = pCreator;
    }
}

/**
 * @brief Releases the specified effect creator
 *
 * @param pCreator Effect creator
 */
void RPSysEffectMgr::resetCreator(RPSysEffectCreator* pCreator) {
    if (pCreator != NULL) {
        for (int i = 0; i < cCreatorType_Max; i++) {
            if (mpEffectCreators[i] == pCreator) {
                mpEffectCreators[i] = NULL;
                break;
            }
        }
    }
}

/**
 * @brief Kills all effects and particles
 */
void RPSysEffectMgr::stopAllEffect() {
    nw4r::ef::EffectSystem* pSystem = nw4r::ef::EffectSystem::GetInstance();
    RP_ASSERT(pSystem);

    for (int i = 0; i < RPSysEffectDefine::cGroupIDMax; i++) {
        pSystem->RetireEmitterAll(i);
        pSystem->RetireParticleAll(i);
    }

    for (int i = 0; i < cCreatorType_Max; i++) {
        if (mpEffectCreators[i] == NULL) {
            continue;
        }

        if (mpEffectCreators[i]->isSlowSystem()) {
            mpEffectCreators[i]->stopAllEffect();
        }
    }
}

/**
 * @brief Updates the state of effects
 *
 * @param setting Effect update type
 */
void RPSysEffectMgr::update(ECalcSetting setting) {
    nw4r::ef::EffectSystem* pSystem = nw4r::ef::EffectSystem::GetInstance();
    RP_ASSERT(pSystem);

    for (int i = 0; i < cCreatorType_Max; i++) {
        if (mpEffectCreators[i] == NULL) {
            continue;
        }

        if (i == cCreatorType_Cursor) {
            mpEffectCreators[i]->update();
        } else if (setting == cCalcSetting_All) {
            mpEffectCreators[i]->update();
        }
    }
}

/**
 * @brief Applies a framebuffer capture texture to dummy_tex effects
 *
 * @param pTexture Framebuffer texture
 * @param data Framebuffer texture information
 */
void RPSysEffectMgr::setCaptureEfb(void* pTexture, const EfbTexData& data) {
    nw4r::ef::Resource* pResource = nw4r::ef::Resource::GetInstance();
    RP_ASSERT(pResource);

    for (int i = 0; i < cCreatorType_Max; i++) {
        if (mpEffectCreators[i] == NULL || !mpEffectCreators[i]->isActive()) {
            continue;
        }

        nw4r::ef::ResTexture res = pResource->FindTexture(
            "dummy_tex", mpEffectCreators[i]->getTextureProject());

        if (res.IsValid()) {
            res.ptr()->format = data.format;
            res.ptr()->width = data.width;
            res.ptr()->height = data.height;
            res.ptr()->texture = static_cast<u8*>(pTexture);
        }
    }
}

/**
 * @brief Draws the specified set of effects
 *
 * @param viewMtx View matrix
 * @param drawSceneID Effect draw scene ID
 * @param drawGroup Effect draw group
 */
void RPSysEffectMgr::draw(const nw4r::math::MTX34& viewMtx, u32 drawSceneID,
                          u32 drawGroup) {
    nw4r::ef::DrawInfo drawInfo;
    drawInfo.SetViewMtx(viewMtx);

    RPGrpView* pView = RPGrpRenderer::GetCurrentView();
    RP_ASSERT(pView != NULL);

    RPGrpScreen* pScreen = RPGrpRenderer::GetCurrentScreen();
    RP_ASSERT(pScreen != NULL);

    nw4r::math::MTX34 proj;
    if (pView->GetProjType() == RPGrpView::EProjType_Persp) {
        C_MTXLightPerspective(proj, pScreen->GetFovy(), pScreen->GetAspect(),
                              0.5f, -0.5f, 0.5f, 0.5f);
    } else {
        f32 cx = pScreen->GetWidth() / 2.0f;
        f32 cy = pScreen->GetHeight() / 2.0f;
        C_MTXLightOrtho(proj, cy, -cy, -cx, cx, 0.5f, -0.5f, 0.5f, 0.5f);
    }

    drawInfo.SetProjMtx(proj);

    if (drawSceneID < 16) {
        for (int i = 0; i < cCreatorType_Max; i++) {
            if (mpEffectCreators[i] == NULL) {
                continue;
            }

            mpEffectCreators[i]->draw(drawInfo, drawSceneID, drawGroup);
        }
    }
}

DECOMP_FORCELITERAL(RPSysEffectMgr_cpp,
                    +0.5f,
                    -0.5f,
                    4503599627370496.0);

/**
 * @brief Creates an instance of the specified effect
 *
 * @param pName Effect name
 * @param drawSceneID Effect draw scene ID
 * @param type Effect creator type
 */
nw4r::ef::Effect* RPSysEffectMgr::createEffect(const char* pName,
                                               u32 drawSceneID, u32 type) {
    RP_ASSERT(mpEffectCreators[type] != NULL);
    RP_ASSERT(drawSceneID < cDrawSceneID_Max);

    return mpEffectCreators[type]->createEffect(pName, drawSceneID);
}

/**
 * @brief Creates a memory manager using the specified settings
 *
 * @param pArg Effect memory settings
 * @return Effect work memory size
 */
u32 RPSysEffectMgr::createMemoryManager(EffectArg* pArg) {
    RP_ASSERT(pArg != NULL);

    u32 workSize = RPSysEffectMemoryManager::CalcMemorySize( //
        pArg->maxEffect,                                     //
        pArg->maxEmitter,                                    //
        pArg->maxParticleManager,                            //
        pArg->maxParticle,                                   //
        RPSysEffectDefine::cGroupIDMax);

    // @bug Member variable was hidden by accident, leaking the work buffer
#if defined(BUG_FIX)
    mpResourceHeap = EGG::Heap::alloc(workSize + 32, 32, pArg->pHeap);
#else
    void* mpResourceHeap = EGG::Heap::alloc(workSize + 32, 32, pArg->pHeap);
#endif

    RP_ASSERT(mpResourceHeap != NULL);
    mpResourceHeap = nw4r::ut::RoundUp(mpResourceHeap, 32);

    RPSysEffectMemoryManager* pMemoryManager =
        new (pArg->pHeap) RPSysEffectMemoryManager( //
            mpResourceHeap,                         //
            workSize,                               //
            pArg->maxEffect,                        //
            pArg->maxEmitter,                       //
            pArg->maxParticleManager,               //
            pArg->maxParticle);

    RP_ASSERT(pMemoryManager != NULL);

    nw4r::ef::EffectSystem::GetInstance()->SetMemoryManager(
        pMemoryManager, RPSysEffectDefine::cGroupIDMax);

    return workSize;
}

/**
 * @brief Loads the assets required by system effects
 */
void RPSysEffectMgr::LoadResource() {
    if (mpEffectCreators[cCreatorType_Cursor] != NULL &&
        !mpEffectCreators[cCreatorType_Cursor]->isActive()) {

        RPSysSceneCreator::EPackType pack =
            RP_GET_INSTANCE(RPSysProjectLocal)->getPackType();

        EGG::Archive* pCursorArchive = NULL;

        switch (pack) {
        case RPSysSceneCreator::cPackType_SportsPack:
        case RPSysSceneCreator::cPackType_PartyPack: {
            pCursorArchive =
                RP_GET_INSTANCE(RPSysResourceManager)->GetStaticCommonArchive();
            break;
        }

        /* cPackType_HealthPack, cPackType_MusicPack */
        default: {
            pCursorArchive =
                RP_GET_INSTANCE(RPSysResourceManager)->GetStaticLayoutArchive();
            break;
        }
        }

        RP_ASSERT(pCursorArchive != NULL);

        void* pCursorEffect = NULL;
        void* pCursorTexture = NULL;

        switch (pack) {
        case RPSysSceneCreator::cPackType_SportsPack: {
        case RPSysSceneCreator::cPackType_PartyPack: {
            pCursorEffect = RPSysResourceManager::GetFileFromArchive(
                pCursorArchive, "nw4r_defcursor_pack.breff");

            pCursorTexture = RPSysResourceManager::GetFileFromArchive(
                pCursorArchive, "nw4r_defcursor_pack.breft");
            break;
        }

        /* cPackType_HealthPack, cPackType_MusicPack */
        default: {
            pCursorEffect = RPSysResourceManager::GetFileFromArchive(
                pCursorArchive, "pack_cursor_fix.breff");

            pCursorTexture = RPSysResourceManager::GetFileFromArchive(
                pCursorArchive, "pack_cursor_fix.breft");
            break;
        }
        }
        }

        mpEffectCreators[cCreatorType_Cursor]->setEffectResource(
            pCursorEffect, pCursorTexture);
    }

    if (mpEffectCreators[cCreatorType_Shared] != NULL &&
        !mpEffectCreators[cCreatorType_Shared]->isActive()) {

        EGG::Archive* pStaticArchive = NULL;

        RPSysSceneCreator::EPackType pack =
            RP_GET_INSTANCE(RPSysProjectLocal)->getPackType();

        switch (pack) {
        case RPSysSceneCreator::cPackType_SportsPack: {
        case RPSysSceneCreator::cPackType_PartyPack: {
            pStaticArchive =
                RP_GET_INSTANCE(RPSysResourceManager)->GetStaticCommonArchive();
            break;
        }

        /* cPackType_HealthPack, cPackType_MusicPack */
        default: {
            pStaticArchive =
                RP_GET_INSTANCE(RPSysResourceManager)->GetStaticLayoutArchive();
            break;
        }
        }
        }

        RP_ASSERT(pStaticArchive != NULL);

        void* pStaticEffect;
        void* pStaticTexture;

        const char* pFileNames[][2] = {
            // cPackType_SportsPack
            "sports_common.breff",
            "sports_common.breft",

            // cPackType_PartyPack
            "basic_common.breff",
            "basic_common.breft",

            // cPackType_HealthPack
            NULL, // huh???
            NULL,

            // cPackType_MusicPack
            "effect_music.breff",
            "effect_music.breft",
        };

        if (pFileNames[pack][0] && pFileNames[pack][1] != NULL) {
            pStaticEffect = RPSysResourceManager::GetFileFromArchive(
                pStaticArchive, pFileNames[pack][0]);

            pStaticTexture = RPSysResourceManager::GetFileFromArchive(
                pStaticArchive, pFileNames[pack][1]);

            mpEffectCreators[cCreatorType_Shared]->setEffectResource(
                pStaticEffect, pStaticTexture);
        }
    }
}

/**
 * @brief Constructor
 *
 * @param pHeap Parent heap
 */
RPSysEffectMgr::RPSysEffectMgr(EGG::Heap* pHeap) : mpParentHeap(pHeap) {
    for (int i = 0; i < cCreatorType_Max; i++) {
        mpEffectCreators[i] = NULL;
    }

    mpResourceHeap = NULL;

    nw4r::ef::EffectSystem* pSystem = nw4r::ef::EffectSystem::GetInstance();
    RP_ASSERT(pSystem != NULL);
    pSystem->SetXFFlushSafe(true);
}

/**
 * @brief Destructor
 */
RPSysEffectMgr::~RPSysEffectMgr() {
    stopAllEffect();

    for (int i = 0; i < cCreatorType_Max; i++) {
        if (mpEffectCreators[i] != NULL) {
            delete mpEffectCreators[i];
        }
    }

    nw4r::ef::Resource* pResource = nw4r::ef::Resource::GetInstance();
    RP_ASSERT(pResource != NULL);
    pResource->Initialize();

    EGG::Heap::free(mpResourceHeap, NULL);
}
