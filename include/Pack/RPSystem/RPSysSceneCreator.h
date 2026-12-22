#ifndef RP_SYSTEM_SCENE_CREATOR_H
#define RP_SYSTEM_SCENE_CREATOR_H
#include <Pack/types_pack.h>

#include <Pack/RPSingleton.h>

#include <egg/core.h>

//! @addtogroup rp_system
//! @{

// Forward declarations
class RPSysScene;

/**
 * @brief Pack Project scene factory
 */
class RPSysSceneCreator : public EGG::SceneCreator {
    RP_SINGLETON_DECL_EX(RPSysSceneCreator);

public:
    /**
     * @brief Scene ID
     */
    enum ESceneID {
    // RPSystem
#if defined(PACK_SPORTS)
        cSceneID_RPSportsPackBootScene,     //!< Logo
        cSceneID_RPSportsPlayerSelectScene, //!< Player Select
        cSceneID_RPSportsNunchukCheckScene, //!< Nunchuk Check
#elif defined(PACK_PARTY)
        cSceneID_RPPartyPackBootScene,     //!< Logo
        cSceneID_RPPartyPlayerSelectScene, //!< Player Select
        cSceneID_RPPartyNunchukCheckScene, //!< Nunchuk Check
#endif

        // RPSports
        cSceneID_RPBsbScene,                   //!< Baseball
        cSceneID_RPBowScene,                   //!< Bowling
        cSceneID_RPGolScene,                   //!< Golf
        cSceneID_RPTnsScene,                   //!< Tennis
        cSceneID_RPBoxScene,                   //!< Boxing
        cSceneID_RPSportsPackTitleScene,       //!< Sports Pack
        cSceneID_RPSportsMainScene,            //!< Main Menu
        cSceneID_RPSportsTrainingMenuScene,    //!< Training Menu
        cSceneID_RPSportsPhysicalMenuScene,    //!< Physical Test (Menu)
        cSceneID_RPSportsPhysicalExplainScene, //!< Physical Test (Explanation)
        cSceneID_RPSportsPhysicalResultScene,  //!< Physical Test (Result)
        cSceneID_RPGolCourseSelectScene,       //!< Golf (Course Select)

#if defined(PACK_SPORTS)
        cSceneID_Max,
#endif

        // RPParty
        cSceneID_Unknown09h,
        cSceneID_RPFshScene,            //!< Fishing
        cSceneID_RPHkyScene,            //!< Laser Hockey
        cSceneID_RPDucScene,            //!< Shooting Range
        cSceneID_RPPnpScene,            //!< Table Tennis
        cSceneID_RPBilScene,            //!< Billiards
        cSceneID_RPCowScene,            //!< Charge!
        cSceneID_RPWlyScene,            //!< Find Mii
        cSceneID_RPTnkScene,            //!< Tanks!
        cSceneID_RPBomScene,            //!< Pose Mii
        cSceneID_RPPartyPackTitleScene, //!< Party Pack
        cSceneID_RPPartyRootScene,      //!< Mii/GameMgr Setup
        cSceneID_RPPartyMainScene,      //!< Main Menu

#if defined(PACK_PARTY)
        cSceneID_Max,
#endif

    // During the development of Wii Sports and Wii Play,
    // Wii Fit and Wii Music were very early in development.
#if defined(PACK_SPORTS) || defined(PACK_PARTY)
        // RPHealth
        cSceneID_RPHealthTitleScene,    //!< Health Pack
        cSceneID_RPHealthCounselScene,  //!< Counseling
        cSceneID_RPHealthYogaScene,     //!< Yoga
        cSceneID_RPHealthTrainingScene, //!< Training (Menu)
        cSceneID_RPHealthRadioGymScene, //!< Radio Calisthenics
        cSceneID_RPHealthGraphScene,    //!< Health Graph
        cSceneID_RPHealthBalanceScene,  //!< Balance Test
        cSceneID_RPHealthSkiScene,      //!< Balance Ski
        cSceneID_Unknown23h,
        cSceneID_Unknown24h,

        // RPMusic
        cSceneID_RPDrmScene,        //!< Drum
        cSceneID_RPOchScene,        //!< Orchestra
        cSceneID_RPMpeScene1,       //!< Music Experiment 1
        cSceneID_RPMpeScene2,       //!< Music Experiment 2
        cSceneID_RPMpeScene3,       //!< Music Experiment 3
        cSceneID_RPMpeScene4,       //!< Music Experiment 4
        cSceneID_RPMpeScene5,       //!< Music Experiment 5
        cSceneID_RPMusicTitleScene, //!< Music Pack

        // Pack Project
        cSceneID_RPAllPackScene,        //!< Pack Project
        cSceneID_RPBasicDebugScene,     //!< Basic
        cSceneID_RPGraphicsDebugScene,  //!< Graphics
        cSceneID_RPSystemDebugScene,    //!< System
        cSceneID_RPLayoutDebugScene,    //!< Layout
        cSceneID_RPCursorDebugScene,    //!< Cursor
        cSceneID_RPVibrationDebugScene, //!< Vibration
        cSceneID_RPResultDebugScene,    //!< Result
        cSceneID_RPUIDebugScene,        //!< UI Test
        cSceneID_RPSmkTrainingScene,    //!< New Recruit Training (Mr. Sumaki)
        cSceneID_RPMntTrainingScene,    //!< New Recruit Training (Mr. Minato)
        cSceneID_RPBsbDebugScene,       //!< Baseball Debug
        cSceneID_RPDrmDebugScene,       //!< Drum Debug
        cSceneID_RPOchDebugScene,       //!< Orchestra Debug
        cSceneID_RPOchSelectScene,      //!< Orchestra Music Select
#endif
    };

    /**
     * @brief Game pack
     */
    enum EPackType {
        cPackType_SportsPack, //!< Wii Sports
        cPackType_PartyPack,  //!< Wii Play
        cPackType_HealthPack, //!< Wii Fit
        cPackType_MusicPack,  //!< Wii Music

        cPackType_Max,
        cPackType_AllPack = cPackType_Max, //!< Pack Project
    };

    /**
     * @brief Scene create type
     */
    enum ECreateType {
        cCreateType_Standard, //!< Overwrite outgoing scene
        cCreateType_Sibling,  //!< Become sibling of outgoing scene
        cCreateType_Child,    //!< Become child of outgoing scene
    };

    /**
     * @brief Scene load type
     */
    enum ELoadType {
        cLoadType_Blank,   //!< No additional display
        cLoadType_Message, //!< Display "Now Loading" message
    };

    /**
     * @brief Scene attribute/category
     */
    enum EAttribute {
        cAttribute_MiniGame, //!< Game or sport scene
        cAttribute_Title,    //!< Boot/title scene
        cAttribute_Menu,     //!< Menu scene
        cAttribute_SubMenu,  //!< Sub-menu scene
        cAttribute_Root,     //!< Root scene
    };

    /**
     * @brief Scene audio type
     */
    enum EAudioType {
        cAudioType_Scene,  //!< Use the scene's sound archive
        cAudioType_Common, //!< Use the common sound archive
    };

    /**
     * @brief Minigame ID
     */
    enum EGameID {
        cGameID_Bsb, //!< Baseball
        cGameID_Tns, //!< Tennis
        cGameID_Gol, //!< Golf
        cGameID_Box, //!< Boxing
        cGameID_Bow, //!< Bowling

        cGameID_Max,
    };

    /**
     * @brief Scene attributes
     */
    struct SceneEntry {
        //! Scene ID
        ESceneID scene; // at 0x0

        //! Pack type
        EPackType packType; // at 0x4
        //! How to create this scene
        ECreateType createType; // at 0x8
        //! How to load resources
        ELoadType loadType; // at 0xC
        //! Attribute/category
        EAttribute attribute; // at 0x10
        //! How to configure the audio
        EAudioType audioType; // at 0x14

        //! Root resource directory
        const char* pResDirName; // at 0x18
        //! Readable name
        const char* pSceneName; // at 0x1C
    };

public:
    /**
     * @brief Creates the specified scene
     *
     * @param sceneID Scene ID
     */
    virtual EGG::Scene* create(s32 sceneID); // at 0x8

    /**
     * @brief Destroys the specified scene
     *
     * @param sceneID Scene ID
     */
    virtual void destroy(s32 sceneID); // at 0xC

    /**
     * @brief Requests a scene change behind the fader
     * @details A scene id of -1 will select the current scene.
     *
     * @param id New scene ID
     * @param reconfigure Whether to fully reconfigure the scene (only for -1!)
     * @return Success
     */
    bool changeSceneAfterFade(s32 sceneID, bool reconfigure = false);

    /**
     * @brief Requests a change to the title screen scene
     *
     * @return Success
     */
    bool changeSoftReset();

    /**
     * @brief Gets the specified scene's resource directory
     * @details A scene id of -1 will select the current scene.
     *
     * @param sceneID Scene ID
     */
    const char* getResDirName(s32 sceneID = -1);

    /**
     * @brief Gets the specified scene's game ID
     * @details A scene id of -1 will select the current scene.
     *
     * @param sceneID Scene ID
     * @return Game ID, or -1 if not found
     */
    s32 getGameID(s32 sceneID = -1);

    /**
     * @brief Gets the specified game's scene ID
     *
     * @param gameID Game ID
     * @return Scene ID, or -1 if not found
     */
    s32 getSceneID(s32 gameID);

    /**
     * @brief Gets the specified scene's pack type
     *
     * @param sceneID Scene ID
     */
    EPackType getPackType(s32 sceneID);

    /**
     * @brief Gets the specified scene's create type
     *
     * @param sceneID Scene ID
     */
    ECreateType getCreateType(s32 sceneID);

    /**
     * @brief Gets the specified scene's load type
     *
     * @param sceneID Scene ID
     */
    ELoadType getLoadType(s32 sceneID);

    /**
     * @brief Gets the specified scene's attribute
     *
     * @param sceneID Scene ID
     */
    EAttribute getAttribute(s32 sceneID);

    /**
     * @brief Gets the specified scene's audio type
     *
     * @param sceneID Scene ID
     */
    EAudioType getAudioType(s32 sceneID);

private:
    /**
     * @brief Gets the index of the specified scene's entry
     *
     * @param sceneID Scene ID
     * @return Entry index, or -1 if not found
     */
    s32 getEntryIndex(ESceneID id);

#if defined(PACK_SPORTS)
    /**
     * @brief Creates the specified Sports Pack scene
     *
     * @param sceneID Scene ID
     */
    RPSysScene* createSportsScene(s32 sceneID);
#endif

#if defined(PACK_PARTY)
    /**
     * @brief Creates the specified Party Pack scene
     *
     * @param sceneID Scene ID
     */
    RPSysScene* createPartyScene(s32 sceneID);
#endif

    /**
     * @brief Creates the specified common scene
     *
     * @param sceneID Scene ID
     */
    RPSysScene* createAllPackScene(s32 sceneID);

private:
    //! Information about every scene
    static const SceneEntry cSceneEntrySet[];

    //! ID of the previous scene
    s32 mPrevSceneID; // at 0x8
};

//! @}

#endif
