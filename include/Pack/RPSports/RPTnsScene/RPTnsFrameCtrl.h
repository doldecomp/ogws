#ifndef RP_SPORTS_TNS_FRAME_CTRL_H
#define RP_SPORTS_TNS_FRAME_CTRL_H
#include <Pack/types_pack.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Animation frame controller for Tennis actors
 */
class RPTnsFrameCtrl {
public:
    enum EPlayMode {
        EPlayMode_Once = 0,
        EPlayMode_Loop = 1,
    };

public:
    void Reset();
    void Set(f32 frame, f32 endFrame, f32 rate, s32 mode);
    void Update();
    bool IsEnd();

private:
    f32 mFrame;    // at 0x0
    f32 mEndFrame; // at 0x4
    f32 mRate;     // at 0x8
    s32 mMode;     // at 0xC
};

//! @}

#endif
