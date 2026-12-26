#include <Pack/RPAssert.h>
#include <Pack/RPAudio.h>
#include <Pack/RPSystem.h>

#if defined(PACK_SPORTS)
#include <Pack/RPSports/RPBowScene.h>
#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPSports/RPBsbScene.h>
#include <Pack/RPSports/RPGolScene.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPTnsScene.h>
#elif defined(PACK_PARTY)
#include <Pack/RPParty/RPBilScene.h>
#include <Pack/RPParty/RPBomScene.h>
#include <Pack/RPParty/RPCowScene.h>
#include <Pack/RPParty/RPDucScene.h>
#include <Pack/RPParty/RPFshScene.h>
#include <Pack/RPParty/RPHkyScene.h>
#include <Pack/RPParty/RPPartyCommon.h>
#include <Pack/RPParty/RPPnpScene.h>
#include <Pack/RPParty/RPTnkScene.h>
#include <Pack/RPParty/RPWlyScene.h>
#endif

RP_SINGLETON_IMPL_EX(RPSysSceneCreator);

/**
 * @brief Information about every scene
 */
const RPSysSceneCreator::SceneEntry RPSysSceneCreator::cSceneEntrySet[] = {
// clang-format off
#if defined(PACK_SPORTS)
    {cSceneID_RPSportsPackBootScene,        cPackType_AllPack,    cCreateType_Standard, cLoadType_Blank, cAttribute_Title,   cAudioType_Common,  "RPCommon/",             /* Logo                         */ "ロゴ"},
    {cSceneID_RPSportsPlayerSelectScene,    cPackType_AllPack,    cCreateType_Standard, cLoadType_Blank, cAttribute_Menu,    cAudioType_Common,  "RPCommon/",             /* Player Select                */ "プレイヤーセレクト"},
    {cSceneID_RPSportsNunchukCheckScene,    cPackType_AllPack,    cCreateType_Sibling,  cLoadType_Blank, cAttribute_SubMenu, cAudioType_Scene,   "RPCommon/",             /* Nunchuk Check                */ "ヌンチャクチェック"},
    {cSceneID_RPBsbScene,                   cPackType_SportsPack, cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPBsbScene/",           /* Baseball                     */ "野球"},
    {cSceneID_RPBowScene,                   cPackType_SportsPack, cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPBowScene/",           /* Bowling                      */ "ボウリング"},
    {cSceneID_RPGolScene,                   cPackType_SportsPack, cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPGolScene/",           /* Golf                         */ "ゴルフ"},
    {cSceneID_RPTnsScene,                   cPackType_SportsPack, cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPTnsScene/",           /* Tennis                       */ "テニス"},
    {cSceneID_RPBoxScene,                   cPackType_SportsPack, cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPBoxScene/",           /* Boxing                       */ "ボクシング"},
    {cSceneID_RPSportsPackTitleScene,       cPackType_SportsPack, cCreateType_Standard, cLoadType_Blank, cAttribute_Title,    cAudioType_Common, "RPSportsTitle/",        /* Sports Pack                  */ "スポーツパック"},
    {cSceneID_RPSportsMainScene,            cPackType_SportsPack, cCreateType_Standard, cLoadType_Blank, cAttribute_Menu,     cAudioType_Common, "RPSportsCommon/",       /* Sports Menu Select           */ "スポーツメニューセレクト"},
    {cSceneID_RPSportsTrainingMenuScene,    cPackType_SportsPack, cCreateType_Sibling,  cLoadType_Blank, cAttribute_SubMenu,  cAudioType_Common, "RPSportsTrainingMenu/", /* Training Menu                */ "トレーニングメニュー"},
    {cSceneID_RPSportsPhysicalMenuScene,    cPackType_SportsPack, cCreateType_Sibling,  cLoadType_Blank, cAttribute_SubMenu,  cAudioType_Common, "RPSportsPhysical/",     /* Physical Measure Menu        */ "体力測定メニュー"},
    {cSceneID_RPSportsPhysicalExplainScene, cPackType_SportsPack, cCreateType_Sibling,  cLoadType_Blank, cAttribute_SubMenu,  cAudioType_Common, "RPSportsPhysical/",     /* Physical Measure Explanation */ "体力測定説明"},
    {cSceneID_RPSportsPhysicalResultScene,  cPackType_SportsPack, cCreateType_Sibling,  cLoadType_Blank, cAttribute_SubMenu,  cAudioType_Common, "RPSportsPhysical/",     /* Physical Measure Results     */ "体力測定結果"},
    {cSceneID_RPGolCourseSelectScene,       cPackType_SportsPack, cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPGolScene/",           /* Golf Course Select           */ "ゴルフコースセレクト"},
#endif
    
#if defined(PACK_PARTY)
    {cSceneID_RPSportsPackBootScene,        cPackType_AllPack,    cCreateType_Standard, cLoadType_Blank, cAttribute_Title,   cAudioType_Common,  "RPPartyCommon/",        /* Logo                         */ "ロゴ"},
    {cSceneID_RPSportsPlayerSelectScene,    cPackType_AllPack,    cCreateType_Standard, cLoadType_Blank, cAttribute_Menu,    cAudioType_Common,  "RPPartyCommon/",        /* Player Select                */ "プレイヤーセレクト"},
    {cSceneID_RPSportsNunchukCheckScene,    cPackType_AllPack,    cCreateType_Sibling,  cLoadType_Blank, cAttribute_SubMenu, cAudioType_Scene,   "RPPartyCommon/",        /* Nunchuk Check                */ "ヌンチャクチェック"},
    {cSceneID_RPFshScene,                   cPackType_PartyPack,  cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPFshScene/",           /* Fishing                      */ "釣り"},
    {cSceneID_RPHkyScene,                   cPackType_PartyPack,  cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPHkyScene/",           /* Hockey                       */ "ホッケー"},
    {cSceneID_RPDucScene,                   cPackType_PartyPack,  cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPDucScene/",           /* Shooting                     */ "射撃"},
    {cSceneID_RPPnpScene,                   cPackType_PartyPack,  cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPPnpScene/",           /* Table Tennis                 */ "卓球"},
    {cSceneID_RPBilScene,                   cPackType_PartyPack,  cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPBilScene/",           /* Billiards                    */ "ビリヤード"},
    {cSceneID_RPCowScene,                   cPackType_PartyPack,  cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPCowScene/",           /* Cow Race                     */ "牛レース"},
    {cSceneID_RPWlyScene,                   cPackType_PartyPack,  cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPWlyScene/",           /* Wally                        */ "ウォーリー"},
    {cSceneID_RPTnkScene,                   cPackType_PartyPack,  cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPTnkScene/",           /* Tank                         */ "タンク"},
    {cSceneID_RPBomScene,                   cPackType_PartyPack,  cCreateType_Sibling,  cLoadType_Blank, cAttribute_MiniGame, cAudioType_Scene,  "RPBomScene/",           /* Bomb                         */ "爆弾"},
    {cSceneID_RPPartyPackTitleScene,        cPackType_PartyPack,  cCreateType_Standard, cLoadType_Blank, cAttribute_Title,    cAudioType_Common, "RPPartyTitle/",         /* Party Pack                   */ "パーティパック"},
    {cSceneID_RPPartyRootScene,             cPackType_PartyPack,  cCreateType_Standard, cLoadType_Blank, cAttribute_Root,     cAudioType_Common, "RPPartyCommon/",        /* Tour Menu                    */ "ツアーメニュー"},
    {cSceneID_RPPartyMainScene,             cPackType_PartyPack,  cCreateType_Sibling,  cLoadType_Blank, cAttribute_SubMenu,  cAudioType_Common, "RPPartyCommon/",        /* Tour Menu                    */ "ツアーメニュー"},
#endif
    // clang-format on
};

/**
 * @brief Constructor
 *
 * @param pHeap Parent heap
 */
RPSysSceneCreator::RPSysSceneCreator(EGG::Heap* pHeap)
    : mpParentHeap(pHeap), mPrevSceneID(-1) {}

/**
 * @brief Requests a scene change behind the fader
 * @details A scene id of -1 will select the current scene.
 *
 * @param id New scene ID
 * @param reconfigure Whether to fully reconfigure the scene (only for -1!)
 * @return Success
 */
bool RPSysSceneCreator::changeSceneAfterFade(s32 sceneID, bool reconfigure) {
    bool success = false;

    if (RP_GET_INSTANCE(RPSysSceneMgr)->isTaskFinished()) {
        int current = RP_GET_INSTANCE(RPSysSceneMgr)->getCurrentSceneID();

        if (reconfigure) {
            RP_ASSERT(sceneID == -1);
            sceneID = current;
        }

        RP_ASSERT(sceneID >= 0 && sceneID < cSceneID_Max);

        success = RP_GET_INSTANCE(RPSysSceneMgr)
                      ->changeNextSceneAfterFade(sceneID, reconfigure);

        if (success && current >= 0) {
            // Fade out audio before switching sound archives
            if (getAudioType(current) != getAudioType(sceneID)) {
                u16 frames = RP_GET_INSTANCE(RPSysSceneMgr)->getFadeFrame();
                RP_GET_INSTANCE(RPSndAudioMgr)->fadeOutAllSound(frames);
            }

            if (getAttribute(sceneID) != cAttribute_Root) {
                mPrevSceneID = current;
            }
        }
    }

    return success;
}

/**
 * @brief Requests a change to the title screen scene
 *
 * @return Success
 */
bool RPSysSceneCreator::changeSoftReset() {
#if defined(PACK_SPORTS)
    return changeSceneAfterFade(cSceneID_RPSportsPackTitleScene);
#elif defined(PACK_PARTY)
    return changeSceneAfterFade(cSceneID_RPPartyPackTitleScene);
#endif
}

/**
 * @brief Creates the specified scene
 *
 * @param sceneID Scene ID
 */
EGG::Scene* RPSysSceneCreator::create(s32 sceneID) {
    RPSysScene* pScene = NULL;

    EPackType packType = getPackType(sceneID);

    switch (packType) {
    case cPackType_SportsPack: {
#if defined(PACK_SPORTS)
        pScene = createSportsScene(sceneID);
#else
        RP_PANIC("pack type error (%d)", sceneID);
        pScene = NULL;
#endif
        break;
    }

    case cPackType_PartyPack: {
#if defined(PACK_PARTY)
        pScene = createPartyScene(sceneID);
#else
        RP_PANIC("pack type error (%d)", sceneID);
        pScene = NULL;
#endif
        break;
    }

    case cPackType_HealthPack: {
        RP_PANIC("pack type error (%d)", sceneID);
        pScene = NULL;
        break;
    }

    case cPackType_MusicPack: {
        RP_PANIC("pack type error (%d)", sceneID);
        pScene = NULL;
        break;
    }

    case cPackType_AllPack: {
        pScene = createAllPackScene(sceneID);
        break;
    }

    default: {
        RP_PANIC("pack type error (%d:%d)", sceneID, packType);
        break;
    }
    }

    if (pScene != NULL) {
        if (getLoadType(sceneID) == cLoadType_Message) {
            pScene->enableLoadMessage();
        }

        if (getAttribute(sceneID) == cAttribute_Root) {
            pScene->setChildScene();
        }

        pScene->setCreatorSceneID(mPrevSceneID);
    }

    return pScene;
}

/**
 * @brief Destroys the specified scene
 *
 * @param sceneID Scene ID
 */
void RPSysSceneCreator::destroy(s32 /* sceneID */) {
    if (RP_GET_INSTANCE(RPSysSceneMgr)->isApplicationEndReserved()) {
        RP_GET_INSTANCE(RPSysSystem)->systemShutDown();
    }
}

/**
 * @brief Gets the index of the specified scene's entry in the table
 *
 * @param sceneID Scene ID
 * @return Entry index, or -1 if not found
 */
s32 RPSysSceneCreator::getEntryIndex(ESceneID sceneID) {
    for (s32 i = 0; i < ARRAY_SIZE(cSceneEntrySet); i++) {
        if (cSceneEntrySet[i].scene == sceneID) {
            return i;
        }
    }

    RP_PANIC("scene id error (%d)", sceneID);
    return -1;
}

/**
 * @brief Gets the specified scene's resource directory
 * @details A scene id of -1 will select the current scene.
 *
 * @param sceneID Scene ID
 */
const char* RPSysSceneCreator::getResDirName(s32 sceneID) {
    if (sceneID < 0) {
        sceneID = RP_GET_INSTANCE(RPSysSceneMgr)->getCurrentSceneID();
    }

    s32 index = getEntryIndex(static_cast<ESceneID>(sceneID));
    return cSceneEntrySet[index].pResDirName;
}

/**
 * @brief Gets the specified scene's game ID
 * @details A scene id of -1 will select the current scene.
 *
 * @param sceneID Scene ID
 * @return Game ID, or -1 if not found
 */
s32 RPSysSceneCreator::getGameID(s32 sceneID) {
    if (sceneID < 0) {
        sceneID = RP_GET_INSTANCE(RPSysSceneMgr)->getCurrentSceneID();
    }

    switch (sceneID) {
    case cSceneID_RPBsbScene: {
        return cGameID_Bsb;
    }

    case cSceneID_RPTnsScene: {
        return cGameID_Tns;
    }

    case cSceneID_RPGolScene: {
        return cGameID_Gol;
    }

    case cSceneID_RPBoxScene: {
        return cGameID_Box;
    }

    case cSceneID_RPBowScene: {
        return cGameID_Bow;
    }

    default: {
        RP_PANIC("scene id error");
        return -1;
    }
    }
}

/**
 * @brief Gets the specified game's scene ID
 *
 * @param gameID Game ID
 * @return Scene ID, or -1 if not found
 */
s32 RPSysSceneCreator::getSceneID(s32 gameID) {
    switch (gameID) {
    case cGameID_Bsb: {
        return cSceneID_RPBsbScene;
    }

    case cGameID_Tns: {
        return cSceneID_RPTnsScene;
    }

    case cGameID_Gol: {
        return cSceneID_RPGolScene;
    }

    case cGameID_Box: {
        return cSceneID_RPBoxScene;
    }

    case cGameID_Bow: {
        return cSceneID_RPBowScene;
    }

    default: {
        RP_PANIC("game id error");
        return -1;
    }
    }
}

/**
 * @brief Gets the specified scene's pack type
 *
 * @param sceneID Scene ID
 */
RPSysSceneCreator::EPackType RPSysSceneCreator::getPackType(s32 sceneID) {
    s32 index = getEntryIndex(static_cast<ESceneID>(sceneID));
    return cSceneEntrySet[index].packType;
}

/**
 * @brief Gets the specified scene's create type
 *
 * @param sceneID Scene ID
 */
RPSysSceneCreator::ECreateType RPSysSceneCreator::getCreateType(s32 sceneID) {
    s32 index = getEntryIndex(static_cast<ESceneID>(sceneID));
    return cSceneEntrySet[index].createType;
}

/**
 * @brief Gets the specified scene's load type
 *
 * @param sceneID Scene ID
 */
RPSysSceneCreator::ELoadType RPSysSceneCreator::getLoadType(s32 sceneID) {
    s32 index = getEntryIndex(static_cast<ESceneID>(sceneID));
    return cSceneEntrySet[index].loadType;
}

/**
 * @brief Gets the specified scene's attribute
 *
 * @param sceneID Scene ID
 */
RPSysSceneCreator::EAttribute RPSysSceneCreator::getAttribute(s32 sceneID) {
    s32 index = getEntryIndex(static_cast<ESceneID>(sceneID));
    return cSceneEntrySet[index].attribute;
}

/**
 * @brief Gets the specified scene's audio type
 *
 * @param sceneID Scene ID
 */
RPSysSceneCreator::EAudioType RPSysSceneCreator::getAudioType(s32 sceneID) {
    s32 index = getEntryIndex(static_cast<ESceneID>(sceneID));
    return cSceneEntrySet[index].audioType;
}

#if defined(PACK_SPORTS)
/**
 * @brief Creates the specified Sports Pack scene
 *
 * @param sceneID Scene ID
 */
RPSysScene* RPSysSceneCreator::createSportsScene(s32 sceneID) {
    switch (sceneID) {
    case cSceneID_RPBsbScene: {
        return new RPBsbScene();
    }

    case cSceneID_RPBowScene: {
        return new RPBowScene();
    }

    case cSceneID_RPGolScene: {
        return new RPGolScene();
    }

    case cSceneID_RPTnsScene: {
        return new RPTnsScene();
    }

    case cSceneID_RPBoxScene: {
        return new RPBoxScene();
    }

    case cSceneID_RPSportsPackTitleScene: {
        return new RPSportsPackTitleScene();
    }

    case cSceneID_RPSportsMainScene: {
        return new RPSportsMainScene();
    }

    case cSceneID_RPSportsTrainingMenuScene: {
        return new RPSportsTrainingMenuScene();
    }

    case cSceneID_RPSportsPhysicalMenuScene: {
        return new RPSportsPhysicalMenuScene();
    }

    case cSceneID_RPSportsPhysicalExplainScene: {
        return new RPSportsPhysicalExplainScene();
    }

    case cSceneID_RPSportsPhysicalResultScene: {
        return new RPSportsPhysicalResultScene();
    }

    case cSceneID_RPGolCourseSelectScene: {
        return new RPGolCourseSelectScene();
    }

    default: {
        RP_PANIC("next scene none (%d)", sceneID);
        RP_PANIC("pack type error (%d)", sceneID);
        return NULL;
    }
    }
}
#endif

#if defined(PACK_PARTY)
/**
 * @brief Creates the specified Party Pack scene
 *
 * @param sceneID Scene ID
 */
RPSysScene* RPSysSceneCreator::createPartyScene(s32 sceneID) {
    switch (sceneID) {
    case cSceneID_RPFshScene: {
        return new RPFshScene();
    }

    case cSceneID_RPHkyScene: {
        return new RPHkyScene();
    }

    case cSceneID_RPDucScene: {
        return new RPDucScene();
    }

    case cSceneID_RPPnpScene: {
        return new RPPnpScene();
    }

    case cSceneID_RPBilScene: {
        return new RPBilScene();
    }

    case cSceneID_RPCowScene: {
        return new RPCowScene();
    }

    case cSceneID_RPWlyScene: {
        return new RPWlyScene();
    }

    case cSceneID_RPTnkScene: {
        return new RPTnkScene();
    }

    case cSceneID_RPBomScene: {
        return new RPBomScene();
    }

    case cSceneID_RPPartyPackTitleScene: {
        return new RPPartyPackTitleScene();
    }

    case cSceneID_RPPartyRootScene: {
        return new RPPartyRootScene();
    }

    case cSceneID_RPPartyMainScene: {
        return new RPPartyMainScene();
    }

    default: {
        RP_PANIC("next scene none (%d)", sceneID);
        RP_PANIC("pack type error (%d)", sceneID);
        return NULL;
    }
    }
}
#endif

/**
 * @brief Creates the specified common scene
 *
 * @param sceneID Scene ID
 */
RPSysScene* RPSysSceneCreator::createAllPackScene(s32 sceneID) {
    switch (sceneID) {
    case cSceneID_RPSportsPackBootScene: {
        return new RPSportsPackBootScene();
    }

    case cSceneID_RPSportsPlayerSelectScene: {
        return new RPSportsPlayerSelectScene();
    }

    case cSceneID_RPSportsNunchukCheckScene: {
        return new RPSportsNunchukCheckScene();
    }

    default: {
        RP_PANIC("next scene none (%d)", sceneID);
        return NULL;
    }
    }
}

/**
 * @brief Destructor
 */
RPSysSceneCreator::~RPSysSceneCreator() {}
