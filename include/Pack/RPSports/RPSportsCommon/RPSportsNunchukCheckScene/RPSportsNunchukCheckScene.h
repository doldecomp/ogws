#ifndef RP_SPORTS_COMMON_NUNCHUK_CHECK_SCENE_H
#define RP_SPORTS_COMMON_NUNCHUK_CHECK_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem/RPSysScene.h>

class RPSportsLytBackButton;
class RPSysKokeshiIcon;
class RPSysLayout;
class RPSysMessage;
class RPGrpScreen;
class NunchukPanel;
namespace nw4r { namespace lyt { class Pane; } }
//! @addtogroup rp_sports
//! @{

/**
 * @brief Sports Pack Nunchuk check scene
 */
class RPSportsNunchukCheckScene : public RPSysScene, public IRPSysHostIOSocket {
public:
    virtual ~RPSportsNunchukCheckScene() override; // at 0x8

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54

    virtual void UserDraw() override; // at 0x70

private:
    void Initialize();
    void Advance();
    void AllReady() DECOMP_DONT_INLINE;
    void CheckControllers();
    void GoBack();
    void UpdateBackButton();
    bool IsBoxing() const;
    int GetSport(int scene) const;

    RPGrpScreen* screen;
    RPSysMessage* message;
    int state;
    u8 current;
    u8 stableFrames[4];
    s16 playerCount;
    u32 timer;
    bool boxing;
    bool hidden;
    RPSportsLytBackButton* back;
    bool focused;
    RPSysLayout* layout;
    NunchukPanel* panels[4];
    nw4r::lyt::Pane* groups[2];
    RPSysKokeshiIcon* icons[4];
};

//! @}

#endif
