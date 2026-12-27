#ifndef RP_SPORTS_COMMON_TRAINING_MENU_SCENE_H
#define RP_SPORTS_COMMON_TRAINING_MENU_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem.h>

class RPSportsLytMenuFrame;
class RPSportsLytTrainingExplain;
class RPSportsLytTrainingMenu;
class RPSportsMenuBgModel;
class RPSportsLogoModel;
class RPGrpScreen;
class RPSysLytResAccessor;
class RPSysLayout;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Sports Pack training menu scene
 */
class RPSportsTrainingMenuScene : public RPSysScene {
public:
    static RPSportsTrainingMenuScene* GetInstance() { return spInstance; }
    virtual ~RPSportsTrainingMenuScene() override; // at 0x8

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54
    virtual void UserDraw() override;     // at 0x5C

private:
    static RPSportsTrainingMenuScene* spInstance;
    static void UpdateOpenEvents(int) DECOMP_DONT_INLINE;
    void UpdateMenu();
    void SlideToMenu(int timer);
    void SlideToExplanation(int timer);

    int mUnk44;
    int mUnk48;
    int mState;
    int mWidth;
    int mTimer;
    RPGrpScreen* mpScreen;
    RPSysLytResAccessor* mpAccessor;
    RPSportsLytMenuFrame* mpFrame;
    RPSportsMenuBgModel* mpBackground;
    RPSportsLytTrainingExplain* mpExplain;
    RPSportsLytTrainingMenu* mpMenu;
    RPSportsLogoModel* mpLogo;
    RPSysLayout* mpLayout;
};

//! @}

#endif
