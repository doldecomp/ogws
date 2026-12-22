#ifndef RP_UTILITY_LOAD_SAVE_DATA_SCENE_H
#define RP_UTILITY_LOAD_SAVE_DATA_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem/RPSysScene.h>

/**
 * @brief Base class for scenes which need to load the save file
 */
class RPUtlLoadSaveDataScene : public RPSysScene {
public:
    virtual ~RPUtlLoadSaveDataScene() override {} // at 0x8

    virtual void UserDraw() override;     // at 0x5C

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54

    virtual void SetStateCheckKokeshi();
    virtual void SetStateExistFile();
    virtual void SetStateLoad();
    virtual void SetStateLoadCheck();
    virtual void SetStateLoadFinish();
    virtual void SetStateExistNandMemory();
    virtual void SetStateCreateStart();
    virtual void SetStateCreate();
    virtual void SetStateCreateFinish();
    virtual void SetStateErrorKokeshi();
    virtual void SetStateCheckContinue();
    virtual void SetStateErrorStorageFull();
    virtual void SetStateErrorFileFull();
    virtual void SetStateContinueConfirm();
    virtual void SetStateDataError();
    virtual void SetStateErrorBusy();
    virtual void SetStateGotoIPL();

    virtual void StateCheckKokeshi();
    virtual void StateExistFile();
    virtual void StateLoad();
    virtual void StateLoadCheck();
    virtual void StateLoadFinish() = 0;
    virtual void StateExistNandMemory();
    virtual void StateCreateStart();
    virtual void StateCreate();
    virtual void StateCreateFinish();
    virtual void StateErrorKokeshi();
    virtual void StateCheckContinue();
    virtual void StateErrorStorageFull();
    virtual void StateErrorFileFull();
    virtual void StateContinueConfirm();
    virtual void StateDataError();
    virtual void StateErrorBusy();
    virtual void StateGotoIPL();
};

#endif
