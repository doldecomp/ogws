#ifndef RP_SPORTS_COMMON_BASE_SCENE_H
#define RP_SPORTS_COMMON_BASE_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Base class for Sports Pack scenes
 */
class RPSportsBaseScene : public RPSysScene {
public:
    virtual void Configure() override;
    virtual void LoadResource() override;
    virtual void Reset() override;
    virtual void Calculate() override;
    virtual void Exit() override;

    virtual void OnConfigure();
    virtual void OnLoadResource();
    virtual void OnReset();
    virtual void OnCalculate();
    virtual void OnUserDraw();
    virtual void OnDebugDraw();
    virtual void OnExit();

    virtual void UserDraw() override;
    virtual void DebugDraw() override;

    static RPSportsBaseScene* getCurrentScene() {
        return spCurrentScene;
    }

    s32 getUnk44() const {
        return unk44;
    }
    s32 getUnk48() const {
        return unk48;
    }
    UNKWORD getUnk60() const {
        return unk60;
    }

private:
    s32 unk44;     // at 0x44
    s32 unk48;     // at 0x48
    char unk4C[0x60 - 0x4C];
    UNKWORD unk60; // at 0x60
    char unk64[0x9C - 0x64];

    static RPSportsBaseScene* spCurrentScene;
};

//! @}

#endif
